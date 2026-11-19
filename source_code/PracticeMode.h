#ifndef PRACTICE_MODE_H
#define PRACTICE_MODE_H

#include "GameMode.h"

class PracticeMode : public GameMode {
public:
    PracticeMode() : pocketedCount_(0), shotCount_(0) {}

    void onBallPocketed(const Ball& ball);
    void onTurnEnd(const std::vector<Ball>& balls);
    bool isGameOver() const;
    void resetRack();
    int getPocketedCount() const { return pocketedCount_; }
    void recordShot() { ++shotCount_; }
    int getShotCount() const { return shotCount_; }

private:
    int pocketedCount_;
    int shotCount_;
};

#endif
