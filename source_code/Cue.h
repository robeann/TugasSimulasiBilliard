// Cue.h - Class Cue (Bab 5: angle, pull, power | setAngle, shoot)
#ifndef CUE_H
#define CUE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"

class Cue
{
public:
    Cue();

    // Mengatur sudut stik dari posisi mouse. Karena stik berputar di sekitar
    // bola putih, posisi bola putih ikut dikirim.
    void setAngle(const sf::Vector2f& mousePos, const sf::Vector2f& cueBallPos);
    void setAngleRad(float radian) { if (!isPulling_) angle_ = radian; }
    void beginPull(const sf::Vector2f& mousePos);
    void updatePull(const sf::Vector2f& mousePos);
    void cancelPull();
    void shoot(Ball& cueBall);           // beri kecepatan awal sesuai power, lalu reset tarikan
    void draw(sf::RenderTarget& window, const Ball& cueBall) const;

    float getAngle() const { return angle_; }   // radian, arah bidikan
    float getPower() const { return power_; }
    float getPull() const { return pull_; }
    bool isPulling() const { return isPulling_; }
    static float maxPull() { return 150.f; }
    static float minShotPower() { return 0.03f; }
    static float maxSpeed() { return 1400.f; }  // kecepatan bola (px/detik) pada power 1

private:
    float widthAt(float x) const;
    void  addPart(float x0, float x1, const sf::Color& warna);

    float angle_;                        // radian: arah dari bola putih ke target
    float power_;                        // 0..1
    float pull_;                         // jarak tarikan dalam piksel
    sf::Vector2f pressPos_;
    sf::Vector2f stickDir_;
    bool isPulling_;
    float length_;
    std::vector<sf::ConvexShape> parts_;
    sf::ConvexShape shadow_;
};

#endif
