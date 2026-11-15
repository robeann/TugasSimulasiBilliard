// AimGuide.h - Class AimGuide (Bab 5: ghostPosition, targetDirection | calculate, draw)
#ifndef AIMGUIDE_H
#define AIMGUIDE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"

class AimGuide
{
public:
    // bounds = Table::getBounds() (dipakai bila garis bidik mengenai dinding)
    AimGuide();
    explicit AimGuide(const sf::FloatRect& bounds);

    // Menentukan bola pertama yang terkena, posisi sentuh (ghost ball), dan arah
    // bola target. angle = Cue::getAngle() (radian).
    void calculate(const Ball& cueBall, const std::vector<Ball>& balls, float angle);
    void draw(sf::RenderTarget& window) const;

    sf::Vector2f getGhostPosition() const   { return ghostPosition_; }
    sf::Vector2f getTargetDirection() const { return targetDirection_; }
    bool hasTarget() const { return hasTarget_; }

private:
    sf::FloatRect bounds_;
    sf::Vector2f  ghostPosition_;      // posisi pusat bola putih saat menyentuh
    sf::Vector2f  targetDirection_;    // arah gerak bola target (vektor satuan)
    sf::Vector2f  cueReboundDirection_;
    sf::Vector2f  cuePos_, targetPos_;
    float         radius_;
    bool          hasTarget_;
};

#endif
