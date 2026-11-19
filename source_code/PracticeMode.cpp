#include "PracticeMode.h"

void PracticeMode::onBallPocketed(const Ball& ball)
{
    // Hanya bola bernomor yang dihitung; bola putih bernomor 0 tidak menambah progres.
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
    // Reset statistik latihan saat susunan bola baru dimulai.
    pocketedCount_ = 0;
    shotCount_ = 0;
    gameOver_ = false;
}
