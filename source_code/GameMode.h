#ifndef GAME_MODE_H
#define GAME_MODE_H

#include <vector>
#include "Ball.h"

// Antarmuka abstrak untuk aturan tiap mode; Game menyimpan mode aktif lewat pointer ini.
class GameMode {
public:
    virtual ~GameMode() {}

    virtual void onBallPocketed(const Ball& ball) = 0;
    virtual void onTurnEnd(const std::vector<Ball>& balls) = 0;
    virtual bool isGameOver() const { return gameOver_; }
    bool hasBallInHand() const { return ballInHand_; }
    void confirmBallInHand() { ballInHand_ = false; }

protected:
    bool gameOver_;
    bool ballInHand_;

    GameMode() : gameOver_(false), ballInHand_(false) {}

    void requestBallInHand()
    {
        if (!gameOver_) ballInHand_ = true;
    }

    void clearBallInHand() { ballInHand_ = false; }
};

#endif
