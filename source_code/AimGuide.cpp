#include "AimGuide.h"
#include "PhysicsEngine.h"
#include <cmath>
#include <algorithm>

namespace {
    const float AIM_LINE_THICKNESS = 4.f;
    const float AIM_TARGET_THICKNESS = 3.f;
    const float AIM_LINE_SHORTENING = 8.f;
    const float AIM_TARGET_LENGTH = 55.f;
    const float AIM_REBOUND_LENGTH = 48.f;

    void drawSolidLine(sf::RenderTarget& window, const sf::Vector2f& start,
                       const sf::Vector2f& end, float thickness, sf::Color color)
    {
        const sf::Vector2f delta = end - start;
        const float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
        if (length < 1.f) return;

        sf::RectangleShape line(sf::Vector2f(length, thickness));
        line.setOrigin(0.f, thickness / 2.f);
        line.setPosition(start);
        line.setRotation(std::atan2(delta.y, delta.x) * 180.f / 3.14159265f);
        line.setFillColor(color);
        window.draw(line);
    }
}

AimGuide::AimGuide()
    : bounds_(0, 0, 0, 0), radius_(12.f), hasTarget_(false) {}
AimGuide::AimGuide(const sf::FloatRect& bounds)
    : bounds_(bounds), radius_(12.f), hasTarget_(false) {}

void AimGuide::calculate(const Ball& cueBall, const std::vector<Ball>& balls, float angle)
{
    cuePos_ = cueBall.getPosition();
    radius_ = cueBall.getRadius();
    const sf::Vector2f d(std::cos(angle), std::sin(angle));
    const float r = radius_;

    // 1) jarak ke dinding terdekat (pusat bola dibatasi r dari tepi kain)
    float best = 1e9f;
    if (d.x > 1e-6f)  best = std::min(best, (bounds_.left + bounds_.width  - r - cuePos_.x) / d.x);
    if (d.x < -1e-6f) best = std::min(best, (bounds_.left + r - cuePos_.x) / d.x);
    if (d.y > 1e-6f)  best = std::min(best, (bounds_.top + bounds_.height - r - cuePos_.y) / d.y);
    if (d.y < -1e-6f) best = std::min(best, (bounds_.top + r - cuePos_.y) / d.y);
    if (best < 0.f) best = 0.f;

    // 2) bola pertama yang terkena: selesaikan |c + d*t - p| = r + rp
    int hit = -1;
    for (size_t i = 0; i < balls.size(); ++i)
    {
        const Ball& b = balls[i];
        if (b.getNumber() == cueBall.getNumber() || b.isPocketed()) continue;
        sf::Vector2f f = cuePos_ - b.getPosition();
        float rr = r + b.getRadius();
        float bb = f.x * d.x + f.y * d.y;
        float cc = f.x * f.x + f.y * f.y - rr * rr;
        float disc = bb * bb - cc;
        if (disc < 0.f) continue;
        float t = -bb - std::sqrt(disc);
        if (t >= 0.f && t < best) { best = t; hit = (int)i; }
    }

    ghostPosition_ = cuePos_ + d * best;
    hasTarget_ = (hit >= 0);
    if (hasTarget_)
    {
        targetPos_ = balls[hit].getPosition();
        sf::Vector2f n = targetPos_ - ghostPosition_;
        float len = std::sqrt(n.x * n.x + n.y * n.y);
        if (len > 0.f) { n.x /= len; n.y /= len; }
        targetDirection_ = n;

        const float incomingAlongNormal = d.x * n.x + d.y * n.y;
        const float collisionImpulseFactor =
            (1.f + PhysicsConfig::DEFAULT_RESTITUTION) * 0.5f;
        cueReboundDirection_ = d - n * (incomingAlongNormal * collisionImpulseFactor);
        const float reboundLength = std::sqrt(
            cueReboundDirection_.x * cueReboundDirection_.x +
            cueReboundDirection_.y * cueReboundDirection_.y);
        if (reboundLength > 0.0001f)
        {
            cueReboundDirection_.x /= reboundLength;
            cueReboundDirection_.y /= reboundLength;
        }
        else
            cueReboundDirection_ = d;
    }
    else
    {
        targetDirection_ = sf::Vector2f(0.f, 0.f);
        cueReboundDirection_ = sf::Vector2f(0.f, 0.f);
    }
}

void AimGuide::draw(sf::RenderTarget& window) const
{
    sf::Vector2f v = ghostPosition_ - cuePos_;
    float len = std::sqrt(v.x * v.x + v.y * v.y);
    const float availableLineLength = len - 2.f * radius_;
    float shortening = 0.f;
    if (availableLineLength > 1.f)
    {
        sf::Vector2f u(v.x / len, v.y / len);
        shortening = std::min(AIM_LINE_SHORTENING, availableLineLength * 0.25f);
        drawSolidLine(window, cuePos_ + u * radius_,
                      ghostPosition_ - u * (radius_ + shortening),
                      AIM_LINE_THICKNESS, sf::Color(255, 255, 255, 255));
    }
    const float mainGuideLength = std::max(0.f, availableLineLength - shortening);

    // ghost ball (lingkaran transparan dengan garis tepi)
    sf::CircleShape ghost(radius_, 40);
    ghost.setOrigin(radius_, radius_);
    ghost.setPosition(ghostPosition_);
    ghost.setFillColor(sf::Color(255, 255, 255, 35));
    ghost.setOutlineThickness(2.f);
    ghost.setOutlineColor(sf::Color(255, 255, 255, 190));
    window.draw(ghost);

    // arah bola target setelah terkena
    if (hasTarget_)
    {
        drawSolidLine(window, targetPos_ + targetDirection_ * radius_,
                      targetPos_ + targetDirection_ * (radius_ + AIM_TARGET_LENGTH),
                      AIM_TARGET_THICKNESS, sf::Color(255, 255, 255, 255));
    }

    if (hasTarget_ && mainGuideLength > 1.f)
    {
        const float reboundLength = std::min(AIM_REBOUND_LENGTH, mainGuideLength * 0.5f);
        drawSolidLine(window, ghostPosition_ + cueReboundDirection_ * radius_,
                      ghostPosition_ + cueReboundDirection_ * (radius_ + reboundLength),
                      AIM_TARGET_THICKNESS, sf::Color(255, 255, 255, 255));
    }
}
