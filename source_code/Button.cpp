#include "Button.h"

void Button::setup(const sf::Font& font, const std::string& label,
                   float x, float y, float width, float height) {
    box.setSize(sf::Vector2f(width, height));
    box.setPosition(x, y);
    box.setFillColor(sf::Color(29, 94, 77));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(112, 191, 152));

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(25);
    text.setStyle(sf::Text::Bold);
    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(x + width / 2.f, y + height / 2.f);
}

bool Button::contains(sf::Vector2f mousePos) const {
    return box.getGlobalBounds().contains(mousePos);
}

void Button::draw(sf::RenderWindow& window, sf::Vector2f mousePos) {
    bool hover = contains(mousePos);
    box.setFillColor(hover ? sf::Color(42, 143, 111)
                           : sf::Color(29, 94, 77));
    window.draw(box);
    window.draw(text);
}
