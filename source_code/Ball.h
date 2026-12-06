#ifndef BALL_H
#define BALL_H

#include <SFML/Graphics.hpp>

enum BallType { CUE_BALL, SOLID, STRIPE, EIGHT_BALL };

class Ball
{
public:
    // number: 0 = bola putih, 1-7 solid, 8 = bola 8, 9-15 stripe
    Ball(int number = 0, float radius = 12.f);

    void update(float dt);
    void setVelocity(const sf::Vector2f& v);
    void draw(sf::RenderTarget& window) const;
    void drawAnimated(sf::RenderTarget& window, const sf::Vector2f& position,
                      float scale, sf::Uint8 alpha) const;

    int          getNumber() const   { return number_; }
    BallType     getType() const     { return type_; }
    float        getRadius() const   { return radius_; }
    sf::Vector2f getPosition() const { return position_; }
    sf::Vector2f getVelocity() const { return velocity_; }
    void setPosition(const sf::Vector2f& p) { position_ = p; }
    void setPosition(float x, float y)      { position_ = sf::Vector2f(x, y); }
    bool isPocketed() const          { return pocketed_; }
    void setPocketed(bool p)         { pocketed_ = p; }
    bool isMoving() const;

    // Font untuk nomor bola. Panggil sekali sebelum membuat Ball. Jika tidak
    // diset, bola tetap tampil tanpa angka.
    static void setFont(const sf::Font* f);

private:
    void buildShapes();
    static sf::Color colorOf(int number);

    sf::Vector2f position_;
    sf::Vector2f velocity_;
    BallType     type_;

    int   number_;
    float radius_;
    bool  pocketed_;

    // bentuk grafis (mutable agar draw() bisa const)
    mutable sf::CircleShape shadow_, body_, badge_, shineBig_, shineSmall_;
    mutable sf::ConvexShape band_;
    mutable sf::Text        label_;
    static const sf::Font*  font_;
};

#endif
