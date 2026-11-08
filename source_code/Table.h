// Table.h - Class Table (Bab 5: bounds, pockets[6] | getBounds, draw)
#ifndef TABLE_H
#define TABLE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"
#include "Pocket.h"

class Table
{
public:
    Table();
    // (x, y) = pojok kiri-atas area kain tempat bola bergulir, ukuran w x h.
    // Bantalan dan bingkai kayu digambar di sekeliling area kain.
    Table(float x, float y, float w, float h);

    sf::FloatRect getBounds() const { return bounds_; }   // area kain (batas pantulan)
    void draw(sf::RenderTarget& window) const;

    // ---- pendukung ----
    int           getPocketCount() const { return 6; }
    const Pocket& getPocket(int i) const { return pockets_[i]; }
    sf::Vector2f  getHeadSpot() const;   // posisi awal bola putih
    sf::Vector2f  getFootSpot() const;   // ujung depan segitiga bola
    // F-01: menyusun 15 bola (rack) + bola putih. Hasil: balls[0] = putih,
    // balls[n] = bola bernomor n. Bola 8 di tengah, pojok belakang solid & stripe.
    void rackBalls(std::vector<Ball>& balls, float ballRadius) const;

private:
    void build();
    void addCushion(sf::Vector2f a, sf::Vector2f b, sf::Vector2f outward);
    void addDiamond(float cx, float cy);
    void addSpot(sf::Vector2f p);

    sf::FloatRect bounds_;
    Pocket        pockets_[6];

    float cushion_, frame_;
    std::vector<sf::RectangleShape> rects_;
    std::vector<sf::ConvexShape>    cushions_;
    std::vector<sf::CircleShape>    diamonds_, spots_;
    sf::RectangleShape              headString_;
};

#endif
