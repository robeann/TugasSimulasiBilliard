#ifndef AIMGUIDE_H
#define AIMGUIDE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"

class AimGuide
{
public:
    AimGuide();
    explicit AimGuide(const sf::FloatRect& bounds);

    // Menentukan bola pertama yang terkena, posisi sentuh (ghost ball), dan arah
    // bola target. angle = Cue::getAngle() (radian).
    void calculate(const Ball& cueBall, const std::vector<Ball>& balls, float angle);
    void setTargetValid(bool valid) { targetValid_ = valid; }
    void draw(sf::RenderTarget& window) const;

    sf::Vector2f getGhostPosition() const   { return ghostPosition_; }
    sf::Vector2f getTargetDirection() const { return targetDirection_; }
    int getTargetBallNumber() const { return targetBallNumber_; }
    bool hasTarget() const { return hasTarget_; }

private:
    sf::FloatRect bounds_;
    sf::Vector2f  ghostPosition_;      // posisi pusat bola putih saat menyentuh
    sf::Vector2f  targetDirection_;    // arah gerak bola target (vektor satuan)
    sf::Vector2f  cueReboundDirection_;
    sf::Vector2f  cuePos_, targetPos_;
    float         radius_;
    int           targetBallNumber_;
    bool          hasTarget_;
    bool          targetValid_;
};

#endif
