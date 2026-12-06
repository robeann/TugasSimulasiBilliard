#include "Table.h"
#include <cmath>

Table::Table() : bounds_(0, 0, 0, 0), cushion_(20.f), frame_(34.f) {}

Table::Table(float x, float y, float w, float h)
    : bounds_(x, y, w, h), cushion_(20.f), frame_(34.f)
{
    build();
}

void Table::build()
{
    const float x = bounds_.left, y = bounds_.top, w = bounds_.width, h = bounds_.height;
    const float c = cushion_, f = frame_;
    const float pr = 21.f, spr = 21.f;      // radius tangkap: 1.75 kali radius bola (12 px)

    // 1) bingkai kayu: luar gelap + bevel dalam lebih terang
    sf::RectangleShape outer(sf::Vector2f(w + 2 * (c + f), h + 2 * (c + f)));
    outer.setPosition(x - c - f, y - c - f);
    outer.setFillColor(sf::Color(88, 54, 28));
    outer.setOutlineThickness(3.f);
    outer.setOutlineColor(sf::Color(40, 24, 12));
    rects_.push_back(outer);

    sf::RectangleShape bevel(sf::Vector2f(w + 2 * (c + f) - 12.f, h + 2 * (c + f) - 12.f));
    bevel.setPosition(x - c - f + 6.f, y - c - f + 6.f);
    bevel.setFillColor(sf::Color(112, 72, 38));
    rects_.push_back(bevel);

    // 2) kain (felt)
    sf::RectangleShape felt(sf::Vector2f(w + 2 * c, h + 2 * c));
    felt.setPosition(x - c, y - c);
    felt.setFillColor(sf::Color(24, 61, 116));
    felt.setOutlineThickness(2.f);
    felt.setOutlineColor(sf::Color(12, 43, 86));
    rects_.push_back(felt);

    // 3) enam kantong: 4 sudut + 2 tengah sisi panjang
    pockets_[0] = Pocket(sf::Vector2f(x - 5.f,     y - 5.f),     pr);
    pockets_[1] = Pocket(sf::Vector2f(x + w + 5.f, y - 5.f),     pr);
    pockets_[2] = Pocket(sf::Vector2f(x - 5.f,     y + h + 5.f), pr);
    pockets_[3] = Pocket(sf::Vector2f(x + w + 5.f, y + h + 5.f), pr);
    pockets_[4] = Pocket(sf::Vector2f(x + w / 2.f, y - 9.f),     spr);
    pockets_[5] = Pocket(sf::Vector2f(x + w / 2.f, y + h + 9.f), spr);

    // 4) enam bantalan (trapesium), disisakan celah dekat kantong
    const float gc = pr * 1.35f, gs = spr * 1.25f;
    addCushion(sf::Vector2f(x + gc, y),             sf::Vector2f(x + w / 2 - gs, y),     sf::Vector2f(0, -1));
    addCushion(sf::Vector2f(x + w / 2 + gs, y),     sf::Vector2f(x + w - gc, y),         sf::Vector2f(0, -1));
    addCushion(sf::Vector2f(x + gc, y + h),         sf::Vector2f(x + w / 2 - gs, y + h), sf::Vector2f(0, 1));
    addCushion(sf::Vector2f(x + w / 2 + gs, y + h), sf::Vector2f(x + w - gc, y + h),     sf::Vector2f(0, 1));
    addCushion(sf::Vector2f(x, y + gc),             sf::Vector2f(x, y + h - gc),         sf::Vector2f(-1, 0));
    addCushion(sf::Vector2f(x + w, y + gc),         sf::Vector2f(x + w, y + h - gc),     sf::Vector2f(1, 0));

    // 5) diamond pada bingkai kayu
    const float dOff = c + f / 2.f;
    for (int i = 1; i <= 7; ++i)
    {
        if (i == 4) continue;
        addDiamond(x + w * i / 8.f, y - dOff);
        addDiamond(x + w * i / 8.f, y + h + dOff);
    }
    for (int i = 1; i <= 3; ++i)
    {
        addDiamond(x - dOff,     y + h * i / 4.f);
        addDiamond(x + w + dOff, y + h * i / 4.f);
    }

    // 6) garis kepala + dua spot
    headString_.setSize(sf::Vector2f(1.5f, h));
    headString_.setPosition(x + w * 0.25f, y);
    headString_.setFillColor(sf::Color(255, 255, 255, 45));
    addSpot(getHeadSpot());
    addSpot(getFootSpot());
}

void Table::addCushion(sf::Vector2f a, sf::Vector2f b, sf::Vector2f n)
{
    sf::Vector2f d = b - a;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    d.x /= len; d.y /= len;
    const float c = cushion_;
    sf::ConvexShape s(4);
    s.setPoint(0, a);
    s.setPoint(1, b);
    s.setPoint(2, b + n * c + d * c);
    s.setPoint(3, a + n * c - d * c);
    s.setFillColor(sf::Color(18, 68, 130));
    s.setOutlineThickness(1.f);
    s.setOutlineColor(sf::Color(9, 43, 88));
    cushions_.push_back(s);
}

void Table::addDiamond(float cx, float cy)
{
    sf::CircleShape d(4.5f, 4);          // 4 titik = belah ketupat
    d.setOrigin(4.5f, 4.5f);
    d.setPosition(cx, cy);
    d.setFillColor(sf::Color(236, 226, 190));
    d.setOutlineThickness(1.f);
    d.setOutlineColor(sf::Color(60, 40, 20));
    diamonds_.push_back(d);
}

void Table::addSpot(sf::Vector2f p)
{
    sf::CircleShape s(2.5f, 12);
    s.setOrigin(2.5f, 2.5f);
    s.setPosition(p);
    s.setFillColor(sf::Color(255, 255, 255, 80));
    spots_.push_back(s);
}

sf::Vector2f Table::getHeadSpot() const
{
    return sf::Vector2f(bounds_.left + bounds_.width * 0.25f, bounds_.top + bounds_.height / 2.f);
}
sf::Vector2f Table::getFootSpot() const
{
    return sf::Vector2f(bounds_.left + bounds_.width * 0.75f, bounds_.top + bounds_.height / 2.f);
}

void Table::draw(sf::RenderTarget& window) const
{
    for (size_t i = 0; i < rects_.size(); ++i)    window.draw(rects_[i]);
    for (size_t i = 0; i < cushions_.size(); ++i) window.draw(cushions_[i]);
    for (size_t i = 0; i < diamonds_.size(); ++i) window.draw(diamonds_[i]);
    window.draw(headString_);
    for (size_t i = 0; i < spots_.size(); ++i)    window.draw(spots_[i]);
    for (int i = 0; i < 6; ++i)                   pockets_[i].draw(window);
}

void Table::rackBalls(std::vector<Ball>& balls, float radius) const
{
    balls.clear();
    for (int n = 0; n <= 15; ++n) balls.push_back(Ball(n, radius));
    balls[0].setPosition(getHeadSpot());

    static const int urutan[15] = { 1,
                                    9, 2,
                                    10, 8, 3,
                                    4, 11, 5, 12,
                                    6, 13, 14, 7, 15 };
    const float dx = std::sqrt(3.f) * radius + 0.6f;   // jarak antar baris
    const float dy = 2.f * radius + 0.6f;              // jarak antar bola
    sf::Vector2f apex = getFootSpot();
    int idx = 0;
    for (int baris = 0; baris < 5; ++baris)
        for (int k = 0; k <= baris; ++k)
            balls[urutan[idx++]].setPosition(apex.x + baris * dx,
                                             apex.y + (k - baris / 2.f) * dy);
}
