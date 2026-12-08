#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Button.h"
#include "Types.h"

class Player;
class TwoPlayerMode;

// Tanggung jawab: menampilkan menu utama dan layar lain, serta menerima klik tombol.
class UIManager {
public:
    static const float NOTICE_DURATION_SECONDS;

    UIManager();
    bool load();   // memuat font dan menyiapkan tombol; false jika gagal

    void showNotice(const std::string& title, const std::string& detail,
                    float duration);
    void update(float dt);
    void clearNotice();
    bool isNoticeActive() const { return noticeActive; }
    void drawNotice(sf::RenderWindow& window) const;

    void drawMenu(sf::RenderWindow& window, sf::Vector2f mousePos);
    // Latar layar bermain + label mode + petunjuk kontrol (meja, bola, stik digambar oleh Game).
    void drawPlayBackground(sf::RenderWindow& window, bool versus, bool breakBallInHand);
    void drawPracticeStats(sf::RenderTarget& window, int pocketedCount,
                           int shotCount) const;
    // HUD menerima state mode sebagai data; aturan dan progres tidak dihitung ulang di UI.
    void drawVersusHud(sf::RenderWindow& window, const TwoPlayerMode& mode);
    void drawBallInHandHint(sf::RenderTarget& window) const;
    void drawResult(sf::RenderWindow& window, const TwoPlayerMode& mode,
                    sf::Vector2f mousePos);
    void drawPracticeResult(sf::RenderWindow& window, int pocketedCount,
                            int shotCount, sf::Vector2f mousePos);
    static sf::FloatRect getPowerBarRect(int playerIndex);
    void drawPowerBar(sf::RenderTarget& window, float power,
                      int playerIndex = 0, bool showPercentage = false) const;

    MenuAction menuClick(sf::Vector2f mousePos) const;
    ResultAction resultClick(sf::Vector2f mousePos) const;
    ResultAction practiceResultClick(sf::Vector2f mousePos) const;
    const sf::Font& getFont() const { return font; }

private:
    void drawBackground(sf::RenderWindow& window);
    void drawText(sf::RenderWindow& window, const std::string& content,
                  unsigned int size, float x, float y, sf::Color color);
    void drawPlayerPanel(sf::RenderWindow& window, const Player& player,
                         int playerIndex, bool active);
    void drawBreakPocketedBalls(sf::RenderWindow& window,
                                const std::vector<int>& ballNumbers,
                                size_t breakPocketedCount);

    sf::Font font;
    sf::RectangleShape background;
    sf::RectangleShape topLine;
    Button btnVersus;
    Button btnPractice;
    Button btnExit;
    Button btnPlayAgain;
    Button btnPracticeAgain;
    Button btnResultMenu;
    bool noticeActive;
    float noticeElapsed;
    float noticeDuration;
    std::string noticeTitle;
    std::string noticeDetail;
};

#endif
