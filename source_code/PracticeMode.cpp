#include "PracticeMode.h"
#include <algorithm>

void PracticeMode::onBallPocketed(const Ball& ball)
{
    const int number = ball.getNumber();
    if (gameOver_) return;
    if (number == 0) {
        requestBallInHand();
        return;
    }
    if (number < 1 || number > 15 ||
        std::find(pocketedTargets_.begin(), pocketedTargets_.end(), number) !=
            pocketedTargets_.end())
        return;

    pocketedTargets_.push_back(number);
    pocketedCount_ = static_cast<int>(pocketedTargets_.size());
    if (pocketedCount_ == 15) {
        gameOver_ = true;
        clearBallInHand();
    }
}

void PracticeMode::onTurnEnd(const std::vector<Ball>&)
{
}

bool PracticeMode::isGameOver() const
{
    return gameOver_;
}

void PracticeMode::resetRack()
{
    pocketedCount_ = 0;
    shotCount_ = 0;
    pocketedTargets_.clear();
    gameOver_ = false;
    clearBallInHand();
    requestBallInHand();
}
