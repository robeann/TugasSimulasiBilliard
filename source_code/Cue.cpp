#include "Cue.h"
#include <cmath>

static const float PI_F = 3.14159265f;

Cue::Cue()
    : angle_(0.f), power_(0.f), pull_(0.f), pressPos_(0.f, 0.f),
      stickDir_(0.f, 0.f), isPulling_(false), length_(520.f)
{
    // bagian stik dari ujung (x = 0) ke pangkal (x = length_)
    addPart(0.f,   5.f,   sf::Color(70, 140, 190));    // kulit tip (biru)
    addPart(5.f,   22.f,  sf::Color(245, 245, 235));   // ferrule (putih)
    addPart(22.f,  270.f, sf::Color(232, 205, 150));   // shaft (kayu maple)
    addPart(270.f, 275.f, sf::Color(205, 165, 60));    // cincin sambungan emas
    addPart(275.f, 500.f, sf::Color(78, 44, 24));      // butt (kayu gelap)
    addPart(300.f, 304.f, sf::Color(235, 220, 170));   // cincin hias
    addPart(330.f, 420.f, sf::Color(35, 22, 16));      // wrap (pegangan)
    addPart(420.f, 424.f, sf::Color(235, 220, 170));   // cincin hias
    addPart(500.f, length_, sf::Color(18, 18, 18));    // karet pangkal

    shadow_.setPointCount(4);
    shadow_.setPoint(0, sf::Vector2f(0.f,     -widthAt(0.f) / 2.f));
    shadow_.setPoint(1, sf::Vector2f(length_, -widthAt(length_) / 2.f));
    shadow_.setPoint(2, sf::Vector2f(length_,  widthAt(length_) / 2.f));
    shadow_.setPoint(3, sf::Vector2f(0.f,      widthAt(0.f) / 2.f));
    shadow_.setFillColor(sf::Color(0, 0, 0, 60));
}

float Cue::widthAt(float x) const
{
    if (x < 22.f)  return 5.2f;
    if (x < 275.f) return 5.4f + (8.8f - 5.4f) * (x - 22.f) / 253.f;
    return 8.8f + (15.f - 8.8f) * (x - 275.f) / (length_ - 275.f);
}

void Cue::addPart(float x0, float x1, const sf::Color& warna)
{
    float w0 = widthAt(x0), w1 = widthAt(x1);
    sf::ConvexShape s(4);
    s.setPoint(0, sf::Vector2f(x0, -w0 / 2.f));
    s.setPoint(1, sf::Vector2f(x1, -w1 / 2.f));
    s.setPoint(2, sf::Vector2f(x1,  w1 / 2.f));
    s.setPoint(3, sf::Vector2f(x0,  w0 / 2.f));
    s.setFillColor(warna);
    parts_.push_back(s);
}

void Cue::setAngle(const sf::Vector2f& mousePos, const sf::Vector2f& cueBallPos)
{
    if (!isPulling_)
        angle_ = std::atan2(mousePos.y - cueBallPos.y, mousePos.x - cueBallPos.x);
}

void Cue::beginPull(const sf::Vector2f& mousePos)
{
    pressPos_ = mousePos;
    stickDir_ = sf::Vector2f(-std::cos(angle_), -std::sin(angle_));
    pull_ = 0.f;
    power_ = 0.f;
    isPulling_ = true;
}

void Cue::updatePull(const sf::Vector2f& mousePos)
{
    if (!isPulling_) return;

    const sf::Vector2f displacement = mousePos - pressPos_;
    pull_ = displacement.x * stickDir_.x + displacement.y * stickDir_.y;
    if (pull_ < 0.f) pull_ = 0.f;
    if (pull_ > maxPull()) pull_ = maxPull();
    power_ = pull_ / maxPull();
}

void Cue::cancelPull()
{
    pull_ = 0.f;
    power_ = 0.f;
    isPulling_ = false;
}

void Cue::shoot(Ball& cueBall)
{
    float speed = power_ * maxSpeed();
    cueBall.setVelocity(sf::Vector2f(std::cos(angle_) * speed, std::sin(angle_) * speed));
    cancelPull();
}

void Cue::draw(sf::RenderTarget& window, const Ball& cueBall) const
{
    // stik berada di belakang bola putih; makin besar power, makin ditarik ke belakang
    sf::Vector2f dir(std::cos(angle_), std::sin(angle_));
    sf::Vector2f tip = cueBall.getPosition() - dir * (cueBall.getRadius() + 3.f + pull_);
    float derajat = angle_ * 180.f / PI_F + 180.f;

    sf::Transform bayangan;
    bayangan.translate(tip + sf::Vector2f(5.f, 7.f));
    bayangan.rotate(derajat);
    window.draw(shadow_, sf::RenderStates(bayangan));

    sf::Transform t;
    t.translate(tip);
    t.rotate(derajat);
    sf::RenderStates st(t);
    for (size_t i = 0; i < parts_.size(); ++i) window.draw(parts_[i], st);
}
