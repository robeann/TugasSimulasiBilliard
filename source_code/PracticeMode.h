#ifndef PRACTICE_MODE_H
#define PRACTICE_MODE_H

#include <vector>
#include "GameMode.h"

// PracticeMode memakai antarmuka GameMode, tetapi tidak menerapkan aturan pertandingan.
class PracticeMode : public GameMode {
public:
    PracticeMode() : pocketedCount_(0), shotCount_(0) {}

    void onBallPocketed(const Ball& ball);
    void onTurnEnd(const std::vector<Ball>& balls);
    bool isGameOver() const;
    void resetRack();
    int getPocketedCount() const { return pocketedCount_; }
    // Dipanggil Game hanya ketika stik benar-benar menghasilkan pukulan.
    void recordShot() { ++shotCount_; }
    int getShotCount() const { return shotCount_; }

private:
    int pocketedCount_;
    int shotCount_;
    std::vector<int> pocketedTargets_;
};

#endif
