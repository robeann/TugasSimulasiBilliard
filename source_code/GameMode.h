#ifndef GAME_MODE_H
#define GAME_MODE_H

#include <vector>
#include "Ball.h"

// Antarmuka abstrak untuk aturan tiap mode; Game menyimpan mode aktif lewat pointer ini.
class GameMode {
public:
    virtual ~GameMode() {}

    // Implementasi turunan menentukan dampak bola yang masuk dan akhir suatu giliran.
    virtual void onBallPocketed(const Ball& ball) = 0;
    virtual void onTurnEnd(const std::vector<Ball>& balls) = 0;
    virtual bool isGameOver() const { return gameOver_; }

protected:
    bool gameOver_;

    GameMode() : gameOver_(false) {}
};

#endif
