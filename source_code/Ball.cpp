#include "Ball.h"
#include <cmath>

static const float PI_F = 3.14159265f;
const sf::Font* Ball::font_ = 0;

namespace {
    void applyAlpha(sf::CircleShape& shape, sf::Uint8 alpha)
    {
        sf::Color fill = shape.getFillColor();
        sf::Color outline = shape.getOutlineColor();
        fill.a = static_cast<sf::Uint8>(fill.a * alpha / 255);
        outline.a = static_cast<sf::Uint8>(outline.a * alpha / 255);
        shape.setFillColor(fill);
        shape.setOutlineColor(outline);
    }

    void applyAlpha(sf::ConvexShape& shape, sf::Uint8 alpha)
    {
        sf::Color fill = shape.getFillColor();
        sf::Color outline = shape.getOutlineColor();
        fill.a = static_cast<sf::Uint8>(fill.a * alpha / 255);
        outline.a = static_cast<sf::Uint8>(outline.a * alpha / 255);
        shape.setFillColor(fill);
        shape.setOutlineColor(outline);
    }

    void applyAlpha(sf::Text& text, sf::Uint8 alpha)
    {
        sf::Color fill = text.getFillColor();
        sf::Color outline = text.getOutlineColor();
        fill.a = static_cast<sf::Uint8>(fill.a * alpha / 255);
        outline.a = static_cast<sf::Uint8>(outline.a * alpha / 255);
        text.setFillColor(fill);
        text.setOutlineColor(outline);
    }
}

void Ball::setFont(const sf::Font* f) { font_ = f; }

Ball::Ball(int number, float radius)
    : position_(0.f, 0.f), velocity_(0.f, 0.f),
      number_(number), radius_(radius), pocketed_(false)
{
    if (number == 0)      type_ = CUE_BALL;
    else if (number == 8) type_ = EIGHT_BALL;
    else if (number < 8)  type_ = SOLID;
    else                  type_ = STRIPE;
    buildShapes();
}

void Ball::update(float dt)
{
    if (pocketed_) return;
    position_ += velocity_ * dt;
}

void Ball::setVelocity(const sf::Vector2f& v) { velocity_ = v; }

bool Ball::isMoving() const
{
    return velocity_.x != 0.f || velocity_.y != 0.f;
}

sf::Color Ball::colorOf(int number)
{
    int n = (number > 8) ? number - 8 : number;   // stripe memakai warna solid pasangannya
    switch (n)
    {
        case 1:  return sf::Color(247, 200, 20);   // kuning
        case 2:  return sf::Color(20, 70, 190);    // biru
        case 3:  return sf::Color(215, 35, 35);    // merah
        case 4:  return sf::Color(95, 40, 150);    // ungu
        case 5:  return sf::Color(240, 120, 20);   // oranye
        case 6:  return sf::Color(20, 120, 55);    // hijau
        case 7:  return sf::Color(125, 25, 25);    // marun
        case 8:  return sf::Color(20, 20, 20);     // hitam
        default: return sf::Color(245, 245, 240);  // putih
    }
}

void Ball::buildShapes()
{
    const float r = radius_;
    sf::Color warna = colorOf(number_);

    shadow_.setRadius(r);  shadow_.setOrigin(r, r);  shadow_.setPointCount(48);
    shadow_.setFillColor(sf::Color(0, 0, 0, 70));

    body_.setRadius(r);  body_.setOrigin(r, r);  body_.setPointCount(48);
    body_.setFillColor((type_ == CUE_BALL || type_ == STRIPE) ? sf::Color(245, 245, 240) : warna);
    body_.setOutlineThickness(-1.f);
    body_.setOutlineColor(sf::Color(0, 0, 0, 90));

    if (type_ == STRIPE)    // pita berwarna = irisan lingkaran di bagian tengah
    {
        const float a = std::asin(0.60f);
        const int n = 14;
        band_.setPointCount(2 * (n + 1));
        for (int i = 0; i <= n; ++i)
        {
            float ang = -a + 2.f * a * i / n;
            band_.setPoint(i, sf::Vector2f(r * std::cos(ang), r * std::sin(ang)));
        }
        for (int i = 0; i <= n; ++i)
        {
            float ang = (PI_F - a) + 2.f * a * i / n;
            band_.setPoint(n + 1 + i, sf::Vector2f(r * std::cos(ang), r * std::sin(ang)));
        }
        band_.setFillColor(warna);
    }

    badge_.setRadius(r * 0.46f);  badge_.setOrigin(r * 0.46f, r * 0.46f);
    badge_.setFillColor(sf::Color(250, 250, 250));

    shineBig_.setRadius(r * 0.34f);  shineBig_.setOrigin(r * 0.34f, r * 0.34f);
    shineBig_.setFillColor(sf::Color(255, 255, 255, 55));
    shineSmall_.setRadius(r * 0.16f); shineSmall_.setOrigin(r * 0.16f, r * 0.16f);
    shineSmall_.setFillColor(sf::Color(255, 255, 255, 170));

    if (font_ && number_ > 0)
    {
        std::string s;
        if (number_ >= 10) s += (char)('0' + number_ / 10);
        s += (char)('0' + number_ % 10);
        label_.setFont(*font_);
        label_.setString(s);
        label_.setCharacterSize((unsigned int)(r * (number_ < 10 ? 0.85f : 0.70f)));
        label_.setStyle(sf::Text::Bold);
        label_.setFillColor(sf::Color::Black);
        sf::FloatRect b = label_.getLocalBounds();
        label_.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    }
}

void Ball::draw(sf::RenderTarget& window) const
{
    if (pocketed_) return;
    const float r = radius_;

    shadow_.setPosition(position_.x + r * 0.22f, position_.y + r * 0.30f);
    window.draw(shadow_);

    body_.setPosition(position_);
    window.draw(body_);

    if (type_ == STRIPE) { band_.setPosition(position_); window.draw(band_); }

    if (number_ > 0)
    {
        badge_.setPosition(position_);
        window.draw(badge_);
        if (font_) { label_.setPosition(position_); window.draw(label_); }
    }

    shineBig_.setPosition(position_.x - r * 0.38f, position_.y - r * 0.42f);
    shineSmall_.setPosition(position_.x - r * 0.42f, position_.y - r * 0.46f);
    window.draw(shineBig_);
    window.draw(shineSmall_);
}

void Ball::drawAnimated(sf::RenderTarget& window, const sf::Vector2f& position,
                        float scale, sf::Uint8 alpha) const
{
    if (scale <= 0.f || alpha == 0) return;

    const float r = radius_;
    sf::Transform transform;
    transform.translate(position);
    transform.scale(scale, scale);
    const sf::RenderStates states(transform);

    sf::CircleShape shadow(shadow_);
    shadow.setPosition(r * 0.22f, r * 0.30f);
    applyAlpha(shadow, alpha);
    window.draw(shadow, states);

    sf::CircleShape body(body_);
    body.setPosition(0.f, 0.f);
    applyAlpha(body, alpha);
    window.draw(body, states);

    if (type_ == STRIPE)
    {
        sf::ConvexShape band(band_);
        band.setPosition(0.f, 0.f);
        applyAlpha(band, alpha);
        window.draw(band, states);
    }

    if (number_ > 0)
    {
        sf::CircleShape badge(badge_);
        badge.setPosition(0.f, 0.f);
        applyAlpha(badge, alpha);
        window.draw(badge, states);
        if (font_)
        {
            sf::Text label(label_);
            label.setPosition(0.f, 0.f);
            applyAlpha(label, alpha);
            window.draw(label, states);
        }
    }

    sf::CircleShape shineBig(shineBig_);
    shineBig.setPosition(-r * 0.38f, -r * 0.42f);
    applyAlpha(shineBig, alpha);
    window.draw(shineBig, states);

    sf::CircleShape shineSmall(shineSmall_);
    shineSmall.setPosition(-r * 0.42f, -r * 0.46f);
    applyAlpha(shineSmall, alpha);
    window.draw(shineSmall, states);
}
