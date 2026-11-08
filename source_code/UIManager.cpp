#include "UIManager.h"
#include <iostream>

bool UIManager::load() {
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Font Arial Windows tidak ditemukan.\n";
        return false;
    }

    btnVersus.setup(font, "1 VS 1", 400.f, 275.f, 300.f, 64.f);
    btnPractice.setup(font, "PRACTICE", 400.f, 355.f, 300.f, 64.f);
    btnExit.setup(font, "EXIT", 400.f, 435.f, 300.f, 64.f);

    background.setSize(sf::Vector2f(1100.f, 650.f));
    background.setFillColor(sf::Color(12, 38, 42));

    topLine.setSize(sf::Vector2f(920.f, 4.f));
    topLine.setPosition(90.f, 195.f);
    topLine.setFillColor(sf::Color(205, 170, 91));
    return true;
}

void UIManager::drawText(sf::RenderWindow& window, const std::string& content,
                         unsigned int size, float x, float y, sf::Color color) {
    sf::Text text(content, font, size);
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(x, y);
    window.draw(text);
}

void UIManager::drawBackground(sf::RenderWindow& window) {
    window.draw(background);
    window.draw(topLine);
    drawText(window, "SIMULASI BILLIARD", 54, 550.f, 120.f, sf::Color(235, 205, 122));
    drawText(window, "GAME BILLIARD 2D", 21, 550.f, 165.f, sf::Color(190, 211, 205));
}

void UIManager::drawMenu(sf::RenderWindow& window, sf::Vector2f mousePos) {
    drawBackground(window);
    drawText(window, "MENU UTAMA", 28, 550.f, 237.f, sf::Color::White);
    btnVersus.draw(window, mousePos);
    btnPractice.draw(window, mousePos);
    btnExit.draw(window, mousePos);
    drawText(window, "Pilih mode permainan dengan mouse", 18,
             550.f, 555.f, sf::Color(170, 193, 185));
}

void UIManager::drawPlayBackground(sf::RenderWindow& window, bool versus) {
    window.draw(background);
    drawText(window, versus ? "MODE 1 VS 1" : "MODE PRACTICE", 20,
             550.f, 22.f, sf::Color(235, 205, 122));
    drawText(window,
             "Mouse: bidik  |  Scroll: kekuatan  |  Klik kiri: pukul  |  R: susun ulang  |  Esc: menu",
             15, 550.f, 615.f, sf::Color(190, 211, 205));
}

MenuAction UIManager::menuClick(sf::Vector2f mousePos) const {
    if (btnVersus.contains(mousePos)) return MenuAction::StartVersus;
    if (btnPractice.contains(mousePos)) return MenuAction::StartPractice;
    if (btnExit.contains(mousePos)) return MenuAction::Exit;
    return MenuAction::None;
}
