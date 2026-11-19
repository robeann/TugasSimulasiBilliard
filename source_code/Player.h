#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>
#include "Ball.h"

enum class BallGroup {
    Unassigned,
    Solid,
    Stripe
};

// Menyimpan identitas, kelompok bola, dan nomor bola yang sudah masuk untuk satu pemain.
class Player {
public:
    explicit Player(const std::string& name = std::string());

    void setGroup(BallGroup group) { group_ = group; }
    BallGroup getGroup() const { return group_; }
    const std::string& getName() const { return name_; }
    void addPocketed(const Ball& ball);
    bool hasClearedGroup() const { return pocketedBalls_.size() >= 7; }
    const std::vector<int>& getPocketedBalls() const { return pocketedBalls_; }

private:
    std::string name_;
    BallGroup group_;
    std::vector<int> pocketedBalls_;
};

#endif
