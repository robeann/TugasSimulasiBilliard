#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>

// Class pendukung UIManager: satu tombol yang bisa digambar dan dicek posisi mouse-nya.
class Button {
public:
    void setup(const sf::Font& font, const std::string& label,
               float x, float y, float width, float height);
    bool contains(sf::Vector2f mousePos) const;
    void draw(sf::RenderWindow& window, sf::Vector2f mousePos);

private:
    sf::RectangleShape box;
    sf::Text text;
};

#endif
