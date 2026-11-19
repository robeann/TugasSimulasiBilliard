#include "PracticeMode.h"

void PracticeMode::onBallPocketed(const Ball& ball)
{
    if (ball.getNumber() > 0 && ball.getNumber() <= 15)
        ++pocketedCount_;
}

void PracticeMode::onTurnEnd(const std::vector<Ball>&)
{
    // Practice tidak memiliki pergiliran atau aturan akhir giliran.
}

bool PracticeMode::isGameOver() const
{
    return false;
}

void PracticeMode::resetRack()
{
    pocketedCount_ = 0;
    shotCount_ = 0;
    gameOver_ = false;
}
