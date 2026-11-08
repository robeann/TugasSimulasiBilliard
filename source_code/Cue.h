// Cue.h - Class Cue (Bab 5: angle, power | setAngle, setPower, shoot)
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
    void setAngleRad(float radian) { angle_ = radian; }
    void setPower(float value);          // 0 (lemah) .. 100 (kuat), mengikuti bar kekuatan
    void shoot(Ball& cueBall);           // beri kecepatan awal ke bola putih, lalu power = 0
    void draw(sf::RenderTarget& window, const Ball& cueBall) const;

    float getAngle() const { return angle_; }   // radian, arah bidikan
    float getPower() const { return power_; }
    static float maxSpeed() { return 1400.f; }  // kecepatan bola (px/detik) pada power 100

private:
    float widthAt(float x) const;
    void  addPart(float x0, float x1, const sf::Color& warna);

    float angle_;                        // radian: arah dari bola putih ke target
    float power_;                        // 0..100
    float length_;
    std::vector<sf::ConvexShape> parts_;
    sf::ConvexShape shadow_;
};

#endif
