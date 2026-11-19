#ifndef GAME_MODE_H
#define GAME_MODE_H

#include <vector>
#include "Ball.h"

class GameMode {
public:
    virtual ~GameMode() {}

    virtual void onBallPocketed(const Ball& ball) = 0;
    virtual void onTurnEnd(const std::vector<Ball>& balls) = 0;
    virtual bool isGameOver() const { return gameOver_; }

protected:
    bool gameOver_;

    GameMode() : gameOver_(false) {}
};

#endif
