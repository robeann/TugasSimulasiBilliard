#include "AimGuide.h"
#include <cmath>
#include <algorithm>

AimGuide::AimGuide() : bounds_(0, 0, 0, 0), radius_(12.f), hasTarget_(false) {}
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
    }
    else
        targetDirection_ = sf::Vector2f(0.f, 0.f);
}

void AimGuide::draw(sf::RenderTarget& window) const
{
    // garis putus-putus dari bola putih ke posisi sentuh
    sf::Vector2f v = ghostPosition_ - cuePos_;
    float len = std::sqrt(v.x * v.x + v.y * v.y);
    if (len < 1.f) return;
    sf::Vector2f u(v.x / len, v.y / len);

    sf::VertexArray garis(sf::Lines);
    for (float s = radius_ + 4.f; s < len - radius_; s += 12.f)
    {
        float e = std::min(s + 6.f, len - radius_);
        garis.append(sf::Vertex(cuePos_ + u * s, sf::Color(255, 255, 255, 150)));
        garis.append(sf::Vertex(cuePos_ + u * e, sf::Color(255, 255, 255, 150)));
    }
    window.draw(garis);

    // ghost ball (lingkaran transparan dengan garis tepi)
    sf::CircleShape ghost(radius_, 40);
    ghost.setOrigin(radius_, radius_);
    ghost.setPosition(ghostPosition_);
    ghost.setFillColor(sf::Color(255, 255, 255, 35));
    ghost.setOutlineThickness(1.5f);
    ghost.setOutlineColor(sf::Color(255, 255, 255, 190));
    window.draw(ghost);

    // arah bola target setelah terkena
    if (hasTarget_)
    {
        sf::VertexArray arah(sf::Lines);
        for (float s = 0.f; s < 70.f; s += 10.f)
        {
            arah.append(sf::Vertex(targetPos_ + targetDirection_ * (radius_ + s),       sf::Color(255, 230, 90, 220)));
            arah.append(sf::Vertex(targetPos_ + targetDirection_ * (radius_ + s + 5.f), sf::Color(255, 230, 90, 220)));
        }
        window.draw(arah);
    }
}
