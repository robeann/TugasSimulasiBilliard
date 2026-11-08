#include "Pocket.h"

Pocket::Pocket() : position_(0.f, 0.f), radius_(20.f) {}
Pocket::Pocket(const sf::Vector2f& position, float radius)
    : position_(position), radius_(radius) {}

bool Pocket::isBallInside(const Ball& ball) const
{
    sf::Vector2f d = ball.getPosition() - position_;
    return d.x * d.x + d.y * d.y <= radius_ * radius_;
}

void Pocket::draw(sf::RenderTarget& window) const
{
    const float r = radius_;

    sf::CircleShape ring(r + 5.f, 40);              // cincin kayu gelap
    ring.setOrigin(r + 5.f, r + 5.f);
    ring.setPosition(position_);
    ring.setFillColor(sf::Color(36, 22, 12));
    window.draw(ring);

    sf::CircleShape hole(r, 40);                    // lubang
    hole.setOrigin(r, r);
    hole.setPosition(position_);
    hole.setFillColor(sf::Color(8, 8, 8));
    window.draw(hole);

    sf::CircleShape inner(r * 0.62f, 32);           // kesan kedalaman
    inner.setOrigin(r * 0.62f, r * 0.62f);
    inner.setPosition(position_.x + r * 0.08f, position_.y + r * 0.08f);
    inner.setFillColor(sf::Color(0, 0, 0));
    window.draw(inner);
}
