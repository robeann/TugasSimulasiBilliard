#include "AimGuide.h"
#include "PhysicsEngine.h"
#include <cmath>
#include <algorithm>

namespace {
    const float AIM_LINE_THICKNESS = 4.f;
    const float AIM_INVALID_LINE_THICKNESS = 4.5f;
    const float AIM_INVALID_LINE_LENGTH_SCALE = 1.18f;
    const float AIM_INVALID_TARGET_GAP = 3.f;
    const float AIM_INVALID_MARKER_THICKNESS = 3.5f;
    const float AIM_INVALID_MARKER_OUTLINE_THICKNESS = 5.5f;
    const float AIM_INVALID_MARKER_CIRCLE_RADIUS_SCALE = 0.8f;
    const float AIM_INVALID_MARKER_CIRCLE_THICKNESS = 2.2f;
    const float AIM_INVALID_MARKER_CIRCLE_OUTLINE_THICKNESS = 3.2f;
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

    void drawOutlinedLine(sf::RenderTarget& window, const sf::Vector2f& start,
                          const sf::Vector2f& end, float thickness,
                          float outlineThickness, sf::Color color)
    {
        drawSolidLine(window, start, end, outlineThickness, sf::Color(10, 10, 10));
        drawSolidLine(window, start, end, thickness, color);
    }
}

AimGuide::AimGuide()
    : bounds_(0, 0, 0, 0), radius_(12.f), targetBallNumber_(-1),
      hasTarget_(false), targetValid_(true) {}
AimGuide::AimGuide(const sf::FloatRect& bounds)
    : bounds_(bounds), radius_(12.f), targetBallNumber_(-1),
      hasTarget_(false), targetValid_(true) {}

void AimGuide::calculate(const Ball& cueBall, const std::vector<Ball>& balls, float angle)
{
    targetBallNumber_ = -1;
    targetValid_ = true;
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
        targetBallNumber_ = balls[hit].getNumber();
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
    sf::Vector2f guideStart;
    sf::Vector2f guideEnd;
    if (availableLineLength > 1.f)
    {
        sf::Vector2f u(v.x / len, v.y / len);
        shortening = std::min(AIM_LINE_SHORTENING, availableLineLength * 0.25f);
        guideStart = cuePos_ + u * radius_;
        guideEnd = ghostPosition_ - u * (radius_ + shortening);
        if (hasTarget_ && !targetValid_)
        {
            const sf::Vector2f targetOffset = targetPos_ - guideStart;
            const float targetAlong = targetOffset.x * u.x + targetOffset.y * u.y;
            const float targetDistanceSquared =
                targetOffset.x * targetOffset.x + targetOffset.y * targetOffset.y;
            float targetPerpendicularSquared =
                targetDistanceSquared - targetAlong * targetAlong;
            if (targetPerpendicularSquared < 0.f) targetPerpendicularSquared = 0.f;

            float distanceBeforeTarget = targetAlong;
            const float safeTargetRadius =
                radius_ + AIM_INVALID_LINE_THICKNESS * 0.5f;
            const float targetRadiusSquared = safeTargetRadius * safeTargetRadius;
            if (targetPerpendicularSquared < targetRadiusSquared)
                distanceBeforeTarget -=
                    std::sqrt(targetRadiusSquared - targetPerpendicularSquared);
            distanceBeforeTarget -= AIM_INVALID_TARGET_GAP;
            if (distanceBeforeTarget < 0.f) distanceBeforeTarget = 0.f;

            const float extendedLength =
                (availableLineLength - shortening) * AIM_INVALID_LINE_LENGTH_SCALE;
            guideEnd = guideStart + u * std::min(extendedLength, distanceBeforeTarget);
            drawSolidLine(window, guideStart, guideEnd, AIM_INVALID_LINE_THICKNESS,
                          sf::Color::White);
        }
        else
            drawSolidLine(window, guideStart, guideEnd, AIM_LINE_THICKNESS, sf::Color::White);
    }

    if (hasTarget_ && !targetValid_)
    {
        const float crossHalfSize = radius_ * 0.56f;
        const sf::Color invalidColor(245, 45, 45);
        const sf::Vector2f markerPos = ghostPosition_;
        const float markerCircleRadius = radius_ * AIM_INVALID_MARKER_CIRCLE_RADIUS_SCALE;
        sf::CircleShape markerCircle(markerCircleRadius, 40);
        markerCircle.setOrigin(markerCircleRadius, markerCircleRadius);
        markerCircle.setPosition(markerPos);
        markerCircle.setFillColor(sf::Color::Transparent);
        markerCircle.setOutlineThickness(AIM_INVALID_MARKER_CIRCLE_OUTLINE_THICKNESS);
        markerCircle.setOutlineColor(sf::Color(10, 10, 10));
        window.draw(markerCircle);
        markerCircle.setOutlineThickness(AIM_INVALID_MARKER_CIRCLE_THICKNESS);
        markerCircle.setOutlineColor(invalidColor);
        window.draw(markerCircle);

        drawOutlinedLine(window,
                         markerPos + sf::Vector2f(-crossHalfSize, -crossHalfSize),
                         markerPos + sf::Vector2f(crossHalfSize, crossHalfSize),
                         AIM_INVALID_MARKER_THICKNESS,
                         AIM_INVALID_MARKER_OUTLINE_THICKNESS, invalidColor);
        drawOutlinedLine(window,
                         markerPos + sf::Vector2f(-crossHalfSize, crossHalfSize),
                         markerPos + sf::Vector2f(crossHalfSize, -crossHalfSize),
                         AIM_INVALID_MARKER_THICKNESS,
                         AIM_INVALID_MARKER_OUTLINE_THICKNESS, invalidColor);
        return;
    }

    const float mainGuideLength = std::max(0.f, availableLineLength - shortening);

    sf::CircleShape ghost(radius_, 40);
    ghost.setOrigin(radius_, radius_);
    ghost.setPosition(ghostPosition_);
    ghost.setFillColor(sf::Color(255, 255, 255, 35));
    ghost.setOutlineThickness(2.f);
    ghost.setOutlineColor(sf::Color(255, 255, 255, 190));
    window.draw(ghost);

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
