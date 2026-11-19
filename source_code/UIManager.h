#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Button.h"
#include "Types.h"

// Tanggung jawab: menampilkan menu utama dan layar lain, serta menerima klik tombol.
// Collaborator: Game.
class UIManager {
public:
    bool load();   // memuat font dan menyiapkan tombol; false jika gagal

    void drawMenu(sf::RenderWindow& window, sf::Vector2f mousePos);
    // Latar layar bermain + label mode + petunjuk kontrol (meja, bola, stik digambar oleh Game).
    void drawPlayBackground(sf::RenderWindow& window, bool versus);
    void drawPracticeStats(sf::RenderTarget& window, int pocketedCount,
                           int shotCount) const;
    void drawVersusStatus(sf::RenderTarget& window, const std::string& playerName,
                          float timeLeft) const;
    void drawBallInHandHint(sf::RenderTarget& window) const;
    static sf::FloatRect getPowerBarRect(int playerIndex);
    void drawPowerBar(sf::RenderTarget& window, float power,
                      int playerIndex = 0, bool showPercentage = false) const;

    MenuAction menuClick(sf::Vector2f mousePos) const;
    const sf::Font& getFont() const { return font; }

private:
    void drawBackground(sf::RenderWindow& window);
    void drawText(sf::RenderWindow& window, const std::string& content,
                  unsigned int size, float x, float y, sf::Color color);

    sf::Font font;
    sf::RectangleShape background;
    sf::RectangleShape topLine;
    Button btnVersus;
    Button btnPractice;
    Button btnExit;
};

#endif
