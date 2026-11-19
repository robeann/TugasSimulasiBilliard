#include "TwoPlayerMode.h"
#include <algorithm>

TwoPlayerMode::TwoPlayerMode()
    : breakShot_(true), shotInProgress_(false), foul_(false), cueBallPocketed_(false),
      ballInHand_(false), lastShotWasFoul_(false), firstContactBallNumber_(-1),
      winnerIndex_(-1)
{
    players_[0] = Player("Pemain 1");
    players_[1] = Player("Pemain 2");
    resetMatch();
}

void TwoPlayerMode::resetMatch()
{
    players_[0] = Player("Pemain 1");
    players_[1] = Player("Pemain 2");
    turnManager_.reset();
    breakShot_ = true;
    shotInProgress_ = false;
    foul_ = false;
    cueBallPocketed_ = false;
    ballInHand_ = false;
    lastShotWasFoul_ = false;
    firstContactBallNumber_ = -1;
    winnerIndex_ = -1;
    pocketedThisShot_.clear();
    pocketedTargets_.clear();
    gameOver_ = false;
}

void TwoPlayerMode::beginShot()
{
    if (gameOver_ || ballInHand_ || shotInProgress_) return;
    shotInProgress_ = true;
    foul_ = false;
    cueBallPocketed_ = false;
    lastShotWasFoul_ = false;
    firstContactBallNumber_ = -1;
    pocketedThisShot_.clear();
}

void TwoPlayerMode::recordFirstCueBallContact(int ballNumber)
{
    if (shotInProgress_ && firstContactBallNumber_ < 0 && ballNumber > 0)
        firstContactBallNumber_ = ballNumber;
}

void TwoPlayerMode::onBallPocketed(const Ball& ball)
{
    if (!shotInProgress_) return;
    const int number = ball.getNumber();
    if (std::find(pocketedThisShot_.begin(), pocketedThisShot_.end(), number) !=
        pocketedThisShot_.end()) return;
    pocketedThisShot_.push_back(number);
    if (number == 0) cueBallPocketed_ = true;
    else if (isGroupBall(number) &&
             std::find(pocketedTargets_.begin(), pocketedTargets_.end(), number) ==
                 pocketedTargets_.end())
        pocketedTargets_.push_back(number);
}

bool TwoPlayerMode::isGroupBall(int ballNumber) const
{
    return (ballNumber >= 1 && ballNumber <= 7) ||
           (ballNumber >= 9 && ballNumber <= 15);
}

bool TwoPlayerMode::isBallInGroup(int ballNumber, BallGroup group) const
{
    if (group == BallGroup::Solid) return ballNumber >= 1 && ballNumber <= 7;
    if (group == BallGroup::Stripe) return ballNumber >= 9 && ballNumber <= 15;
    return false;
}

bool TwoPlayerMode::isGroupCleared(BallGroup group) const
{
    int pocketedCount = 0;
    for (size_t i = 0; i < pocketedTargets_.size(); ++i)
        if (isBallInGroup(pocketedTargets_[i], group)) ++pocketedCount;
    return pocketedCount >= 7;
}

bool TwoPlayerMode::isGroupClearedBeforeShot(BallGroup group) const
{
    int pocketedCount = 0;
    for (size_t i = 0; i < pocketedTargets_.size(); ++i)
        if (isBallInGroup(pocketedTargets_[i], group) &&
            !hasPocketed(pocketedTargets_[i]))
            ++pocketedCount;
    return pocketedCount >= 7;
}

bool TwoPlayerMode::hasPocketed(int ballNumber) const
{
    return std::find(pocketedThisShot_.begin(), pocketedThisShot_.end(), ballNumber) !=
           pocketedThisShot_.end();
}

bool TwoPlayerMode::checkFoul() const
{
    if (cueBallPocketed_ || firstContactBallNumber_ < 0) return true;

    const Player& activePlayer = players_[turnManager_.getCurrentPlayer()];
    const BallGroup group = activePlayer.getGroup();
    if (group == BallGroup::Unassigned)
    {
        if (firstContactBallNumber_ == 8) return !breakShot_;
        return !isGroupBall(firstContactBallNumber_);
    }

    if (isGroupClearedBeforeShot(group))
        return firstContactBallNumber_ != 8;
    return !isBallInGroup(firstContactBallNumber_, group);
}

void TwoPlayerMode::assignGroups(BallGroup activePlayerGroup)
{
    players_[turnManager_.getCurrentPlayer()].setGroup(activePlayerGroup);
    const int otherPlayer = (turnManager_.getCurrentPlayer() + 1) % 2;
    players_[otherPlayer].setGroup(activePlayerGroup == BallGroup::Solid
        ? BallGroup::Stripe : BallGroup::Solid);
}

void TwoPlayerMode::onTurnEnd(const std::vector<Ball>& balls)
{
    if (!shotInProgress_ || gameOver_) return;

    foul_ = checkFoul();
    lastShotWasFoul_ = foul_;
    const int active = turnManager_.getCurrentPlayer();
    const int opponent = (active + 1) % 2;
    const bool eightBallPocketed = hasPocketed(8);

    if (eightBallPocketed)
    {
        gameOver_ = true;
        winnerIndex_ = (!foul_ && isGroupClearedBeforeShot(players_[active].getGroup()) &&
                        firstContactBallNumber_ == 8)
            ? active : opponent;
        finishShot();
        return;
    }

    if (!foul_ && !breakShot_ && players_[active].getGroup() == BallGroup::Unassigned)
    {
        // Event order from PhysicsEngine decides a simultaneous solid/stripe pot.
        for (size_t i = 0; i < pocketedThisShot_.size(); ++i)
        {
            const int number = pocketedThisShot_[i];
            if (number >= 1 && number <= 7) { assignGroups(BallGroup::Solid); break; }
            if (number >= 9 && number <= 15) { assignGroups(BallGroup::Stripe); break; }
        }
    }

    bool activeGroupBallPocketed = false;
    if (!foul_)
    {
        Player& activePlayer = players_[active];
        for (size_t i = 0; i < pocketedThisShot_.size(); ++i)
        {
            const int number = pocketedThisShot_[i];
            if (isBallInGroup(number, activePlayer.getGroup()))
            {
                if (static_cast<size_t>(number) < balls.size())
                    activePlayer.addPocketed(balls[number]);
                activeGroupBallPocketed = true;
            }
        }
    }

    if (foul_)
    {
        ballInHand_ = true;
        turnManager_.switchTurn();
    }
    else if ((breakShot_ && std::any_of(pocketedThisShot_.begin(), pocketedThisShot_.end(),
                                        [this](int n) { return isGroupBall(n); })) ||
             activeGroupBallPocketed)
    {
        turnManager_.resetTimer();
    }
    else
    {
        turnManager_.switchTurn();
    }

    breakShot_ = false;
    finishShot();
}

void TwoPlayerMode::finishShot()
{
    shotInProgress_ = false;
    foul_ = false;
    cueBallPocketed_ = false;
    firstContactBallNumber_ = -1;
    pocketedThisShot_.clear();
}

bool TwoPlayerMode::updateTurnTimer(float dt)
{
    if (!gameOver_ && !shotInProgress_) turnManager_.update(dt);
    return turnManager_.isTimeUp();
}

void TwoPlayerMode::onTimeUp()
{
    if (gameOver_ || shotInProgress_) return;
    foul_ = true;
    lastShotWasFoul_ = true;
    ballInHand_ = true;
    turnManager_.switchTurn();
    foul_ = false;
}

const Player* TwoPlayerMode::getWinner() const
{
    return winnerIndex_ >= 0 ? &players_[winnerIndex_] : 0;
}
