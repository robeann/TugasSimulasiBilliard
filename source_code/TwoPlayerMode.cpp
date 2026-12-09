#include "TwoPlayerMode.h"
#include <algorithm>

TwoPlayerMode::TwoPlayerMode()
    : breakShot_(true), shotInProgress_(false), foul_(false), cueBallPocketed_(false),
      lastShotWasFoul_(false), firstContactBallNumber_(-1), winnerIndex_(-1),
      winReason_(WinReason::None), breakPocketedCount_(0)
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
    clearBallInHand();
    lastShotWasFoul_ = false;
    firstContactBallNumber_ = -1;
    winnerIndex_ = -1;
    winReason_ = WinReason::None;
    pocketedThisShot_.clear();
    pocketedTargets_.clear();
    breakPocketedCount_ = 0;
    gameOver_ = false;
    requestBallInHand();
}

void TwoPlayerMode::beginShot()
{
    if (gameOver_ || hasBallInHand() || shotInProgress_) return;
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
    // Event tiap nomor cukup dicatat sekali per pukulan agar skor dan aturan tetap konsisten.
    if (std::find(pocketedThisShot_.begin(), pocketedThisShot_.end(), number) !=
        pocketedThisShot_.end()) return;
    pocketedThisShot_.push_back(number);
    if (number == 0) {
        cueBallPocketed_ = true;
    } else {
        if (isGroupBall(number) &&
            std::find(pocketedTargets_.begin(), pocketedTargets_.end(), number) ==
                pocketedTargets_.end()) {
            pocketedTargets_.push_back(number);
            if (breakShot_) ++breakPocketedCount_;
        }
    }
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
    return determineFoulType() != FoulType::None;
}

FoulType TwoPlayerMode::determineFoulType() const
{
    // Scratch atau tidak menyentuh bola lebih dulu selalu dianggap foul.
    if (cueBallPocketed_) return FoulType::CueBallPocketed;
    if (firstContactBallNumber_ < 0) return FoulType::NoBallHit;

    return isValidFirstContact(firstContactBallNumber_)
        ? FoulType::None : FoulType::WrongBallHit;
}

bool TwoPlayerMode::isValidTargetBall(int ballNumber) const
{
    return isValidFirstContact(ballNumber);
}

bool TwoPlayerMode::isValidFirstContact(int ballNumber) const
{
    if (ballNumber != 8 && !isGroupBall(ballNumber)) return false;

    const Player& activePlayer = players_[turnManager_.getCurrentPlayer()];
    const BallGroup group = activePlayer.getGroup();
    if (group == BallGroup::Unassigned)
    {
        return ballNumber == 8 ? breakShot_ : isGroupBall(ballNumber);
    }

    if (isGroupClearedBeforeShot(group))
        return ballNumber == 8;
    return isBallInGroup(ballNumber, group);
}

void TwoPlayerMode::assignGroups(BallGroup activePlayerGroup)
{
    // Kelompok ditetapkan dari bola pertama yang masuk secara sah setelah break.
    players_[turnManager_.getCurrentPlayer()].setGroup(activePlayerGroup);
    const int otherPlayer = (turnManager_.getCurrentPlayer() + 1) % 2;
    players_[otherPlayer].setGroup(activePlayerGroup == BallGroup::Solid
        ? BallGroup::Stripe : BallGroup::Solid);
}

void TwoPlayerMode::onTurnEnd(const std::vector<Ball>& balls)
{
    onTurnEndWithResult(balls);
}

TurnResult TwoPlayerMode::onTurnEndWithResult(const std::vector<Ball>& balls)
{
    if (!shotInProgress_ || gameOver_)
        return TurnResult{FoulType::None, turnManager_.getCurrentPlayer(),
                          hasBallInHand(), gameOver_};

    // Aturan pukulan baru diputuskan setelah seluruh bola berhenti dan event kantong terkumpul.
    const FoulType foulType = determineFoulType();
    foul_ = foulType != FoulType::None;
    lastShotWasFoul_ = foul_;
    const int active = turnManager_.getCurrentPlayer();
    const int opponent = (active + 1) % 2;
    const bool eightBallPocketed = hasPocketed(8);

    if (!eightBallPocketed && !foul_ && !breakShot_ &&
        players_[active].getGroup() == BallGroup::Unassigned)
    {
        bool groupsAssigned = false;
        // Event order from PhysicsEngine decides a simultaneous solid/stripe pot.
        for (size_t i = 0; i < pocketedThisShot_.size(); ++i)
        {
            const int number = pocketedThisShot_[i];
            if (number >= 1 && number <= 7) {
                assignGroups(BallGroup::Solid);
                groupsAssigned = true;
                break;
            }
            if (number >= 9 && number <= 15) {
                assignGroups(BallGroup::Stripe);
                groupsAssigned = true;
                break;
            }
        }

        if (groupsAssigned) {
            // Setelah kelompok ditetapkan, alokasikan bola break yang tersimpan sementara.
            for (size_t i = 0; i < breakPocketedCount_ && i < pocketedTargets_.size(); ++i) {
                const int number = pocketedTargets_[i];
                if (!isGroupBall(number) || static_cast<size_t>(number) >= balls.size()) continue;

                for (int playerIndex = 0; playerIndex < 2; ++playerIndex) {
                    Player& owner = players_[playerIndex];
                    if (isBallInGroup(number, owner.getGroup()))
                        owner.addPocketed(balls[number]);
                }
            }
            breakPocketedCount_ = 0;
        }
    }

    // Catat setiap bola pada Player pemiliknya, termasuk bola lawan yang masuk saat foul.
    bool activeGroupBallPocketed = false;
    for (size_t i = 0; i < pocketedThisShot_.size(); ++i)
    {
        const int number = pocketedThisShot_[i];
        if (!isGroupBall(number) || static_cast<size_t>(number) >= balls.size()) continue;

        for (int playerIndex = 0; playerIndex < 2; ++playerIndex)
        {
            Player& owner = players_[playerIndex];
            if (!isBallInGroup(number, owner.getGroup())) continue;

            owner.addPocketed(balls[number]);
            if (!foul_ && playerIndex == active)
                activeGroupBallPocketed = true;
        }
    }

    // Bola 8 mengakhiri pertandingan; hasilnya bergantung pada foul dan sisa kelompok pemain.
    if (eightBallPocketed)
    {
        gameOver_ = true;
        clearBallInHand();
        const bool groupWasCleared = isGroupClearedBeforeShot(players_[active].getGroup());
        const bool legalEightBall = !foul_ && groupWasCleared && firstContactBallNumber_ == 8;
        winnerIndex_ = legalEightBall ? active : opponent;
        if (foul_)
            winReason_ = WinReason::EightBallWithFoul;
        else if (!groupWasCleared)
            winReason_ = WinReason::EightBallTooEarly;
        else if (firstContactBallNumber_ != 8)
            winReason_ = WinReason::EightBallWithFoul;
        else
            winReason_ = WinReason::EightBallLegal;
        finishShot();
        return TurnResult{foulType, winnerIndex_, hasBallInHand(), gameOver_};
    }

    if (foul_)
    {
        // Foul memberi lawan giliran berikutnya dan hak menempatkan bola putih.
        requestBallInHand();
        turnManager_.switchTurn();
    }
    // Pukulan sah yang memasukkan bola kelompok sendiri mempertahankan giliran.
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
    const bool awardedBallInHand = hasBallInHand();
    finishShot();
    return TurnResult{foulType, turnManager_.getCurrentPlayer(),
                      awardedBallInHand, gameOver_};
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

TurnResult TwoPlayerMode::onTimeUp()
{
    if (gameOver_ || shotInProgress_)
        return TurnResult{FoulType::None, turnManager_.getCurrentPlayer(),
                          hasBallInHand(), gameOver_};
    // Waktu habis diperlakukan sebagai foul, lalu hak menempatkan cue diberikan ke lawan.
    foul_ = true;
    lastShotWasFoul_ = true;
    requestBallInHand();
    turnManager_.switchTurn();
    foul_ = false;
    return TurnResult{FoulType::TimeUp, turnManager_.getCurrentPlayer(),
                      hasBallInHand(), gameOver_};
}

const Player* TwoPlayerMode::getWinner() const
{
    return winnerIndex_ >= 0 ? &players_[winnerIndex_] : 0;
}
