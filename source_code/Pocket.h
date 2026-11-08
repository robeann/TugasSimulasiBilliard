// Pocket.h - Class Pocket (Bab 5: position, radius | isBallInside)
#ifndef POCKET_H
#define POCKET_H

#include <SFML/Graphics.hpp>
#include "Ball.h"

class Pocket
{
public:
    Pocket();
    Pocket(const sf::Vector2f& position, float radius);

    bool isBallInside(const Ball& ball) const;   // pusat bola berada di area kantong?
    void draw(sf::RenderTarget& window) const;

    sf::Vector2f getPosition() const { return position_; }
    float        getRadius() const   { return radius_; }

private:
    sf::Vector2f position_;
    float        radius_;
};

#endif
