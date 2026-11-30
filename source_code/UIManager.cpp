#include "UIManager.h"
#include "Layout.h"
#include "TwoPlayerMode.h"
#include <iostream>

namespace {
    sf::Color powerColor(float value)
    {
        const sf::Color green(55, 205, 105);
        const sf::Color yellow(245, 220, 55);
        const sf::Color red(225, 55, 50);
        const sf::Color& start = (value < 0.5f) ? green : yellow;
        const sf::Color& end = (value < 0.5f) ? yellow : red;
        const float rangeStart = (value < 0.5f) ? 0.f : 0.5f;
        const float local = (value - rangeStart) * 2.f;
        return sf::Color(
            static_cast<sf::Uint8>(start.r + (end.r - start.r) * local),
            static_cast<sf::Uint8>(start.g + (end.g - start.g) * local),
            static_cast<sf::Uint8>(start.b + (end.b - start.b) * local));
    }
}

bool UIManager::load() {
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Font Arial Windows tidak ditemukan.\n";
        return false;
    }

    const float uiCenterShift = GameLayout::WINDOW_CENTER_X - 550.f;
    btnVersus.setup(font, "1 VS 1", 400.f + uiCenterShift, 275.f, 300.f, 64.f);
    btnPractice.setup(font, "PRACTICE", 400.f + uiCenterShift, 355.f, 300.f, 64.f);
    btnExit.setup(font, "EXIT", 400.f + uiCenterShift, 435.f, 300.f, 64.f);
    btnPlayAgain.setup(font, "MAIN LAGI", 490.f, 375.f, 300.f, 64.f);
    btnPracticeAgain.setup(font, "LATIHAN LAGI", 490.f, 375.f, 300.f, 64.f);
    btnResultMenu.setup(font, "MENU UTAMA", 490.f, 455.f, 300.f, 64.f);

    background.setSize(sf::Vector2f(GameLayout::WINDOW_WIDTH, GameLayout::WINDOW_HEIGHT));
    background.setFillColor(sf::Color(12, 38, 42));

    topLine.setSize(sf::Vector2f(920.f, 4.f));
    topLine.setPosition(GameLayout::WINDOW_CENTER_X - 460.f, 195.f);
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
    drawText(window, "SIMULASI BILLIARD", 54, GameLayout::WINDOW_CENTER_X, 120.f, sf::Color(235, 205, 122));
    drawText(window, "GAME BILLIARD 2D", 21, GameLayout::WINDOW_CENTER_X, 165.f, sf::Color(190, 211, 205));
}

void UIManager::drawMenu(sf::RenderWindow& window, sf::Vector2f mousePos) {
    drawBackground(window);
    drawText(window, "MENU UTAMA", 28, GameLayout::WINDOW_CENTER_X, 237.f, sf::Color::White);
    btnVersus.draw(window, mousePos);
    btnPractice.draw(window, mousePos);
    btnExit.draw(window, mousePos);
    drawText(window, "Pilih mode permainan dengan mouse", 18,
             GameLayout::WINDOW_CENTER_X, 555.f, sf::Color(170, 193, 185));
}

void UIManager::drawPlayBackground(sf::RenderWindow& window, bool versus) {
    window.draw(background);
    drawText(window, versus ? "MODE 1 VS 1" : "MODE PRACTICE", 20,
             GameLayout::WINDOW_CENTER_X, versus ? 22.f : 56.5f,
             sf::Color(235, 205, 122));
    drawText(window,
             "Mouse: bidik | Tahan+seret: tarik | Lepas: pukul | Klik kanan/Esc: batal | F1: kantong | R: reset",
             14, GameLayout::WINDOW_CENTER_X, versus ? 615.f : 632.f,
             sf::Color(190, 211, 205));
}

void UIManager::drawPracticeStats(sf::RenderTarget& window, int pocketedCount,
                                  int shotCount) const {
    // Statistik datang dari PracticeMode; UIManager hanya menyusunnya untuk ditampilkan.
    sf::Text statsText("BOLA MASUK: " + std::to_string(pocketedCount) + "/15  |  PUKULAN: " +
                       std::to_string(shotCount), font, 13);
    statsText.setFillColor(sf::Color(235, 205, 122));
    const sf::FloatRect statsBounds = statsText.getLocalBounds();
    statsText.setOrigin(statsBounds.left + statsBounds.width / 2.f,
                        statsBounds.top + statsBounds.height / 2.f);
    statsText.setPosition(GameLayout::WINDOW_CENTER_X, 83.5f);
    window.draw(statsText);
}

void UIManager::drawBallInHandHint(sf::RenderTarget& window) const {
    sf::Text text("BALL IN HAND: klik posisi valid", font, 9);
    text.setFillColor(sf::Color(235, 205, 122));
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(GameLayout::WINDOW_CENTER_X, 83.f);
    window.draw(text);
}

void UIManager::drawVersusHud(sf::RenderWindow& window, const TwoPlayerMode& mode) {
    // Data giliran, kelompok, bola masuk, foul, dan ball in hand dibaca dari mode dan Player.
    const int secondsLeft = static_cast<int>(mode.getTimeLeft() + 0.999f);

    // Kartu tengah menjaga VS, timer, dan status foul pisah dari panel pemain.
    const float centerPanelWidth = 160.f;
    const float panelY = 42.f;
    const float panelHeight = 48.f;
    sf::RectangleShape centerPanel(sf::Vector2f(centerPanelWidth, panelHeight));
    centerPanel.setOrigin(centerPanelWidth / 2.f, 0.f);
    centerPanel.setPosition(GameLayout::WINDOW_CENTER_X, panelY);
    centerPanel.setFillColor(sf::Color(8, 30, 29, 230));
    centerPanel.setOutlineThickness(1.f);
    centerPanel.setOutlineColor(sf::Color(87, 111, 101));
    window.draw(centerPanel);
    drawText(window, "VS", 12, GameLayout::WINDOW_CENTER_X, panelY + 9.f,
             sf::Color(190, 211, 205));
    drawText(window, "WAKTU: " + std::to_string(secondsLeft), 14,
             GameLayout::WINDOW_CENTER_X, panelY + 24.f, sf::Color(235, 205, 122));
    if (mode.hasBallInHand()) {
        drawBallInHandHint(window);
    } else if (mode.wasLastShotFoul()) {
        drawText(window, "FOUL", 9, GameLayout::WINDOW_CENTER_X, panelY + 41.f,
                 sf::Color(235, 178, 115));
    }

    drawPlayerPanel(window, mode.getPlayer(0), 0, mode.getCurrentPlayerIndex() == 0);
    drawPlayerPanel(window, mode.getPlayer(1), 1, mode.getCurrentPlayerIndex() == 1);
    drawBreakPocketedBalls(window, mode.getPocketedTargetNumbers(),
                           mode.getBreakPocketedCount());
}

void UIManager::drawPlayerPanel(sf::RenderWindow& window, const Player& player,
                                int playerIndex, bool active) {
    // Pemain aktif diberi penanda visual; informasi waktunya ditampilkan di HUD bagian atas.
    const float panelWidth = 400.f;
    const float panelX = playerIndex == 0 ? 140.f : GameLayout::WINDOW_WIDTH - 140.f - panelWidth;
    const float panelY = 42.f;
    const float panelHeight = 48.f;
    const bool alignRight = playerIndex == 1;
    sf::RectangleShape panel(sf::Vector2f(panelWidth, panelHeight));
    panel.setPosition(panelX, panelY);
    panel.setFillColor(active ? sf::Color(21, 53, 45, 245) : sf::Color(8, 30, 29, 230));
    panel.setOutlineThickness(active ? 1.5f : 1.f);
    panel.setOutlineColor(active ? sf::Color(205, 170, 91) : sf::Color(87, 111, 101));
    window.draw(panel);

    const std::string playerLabel = "PEMAIN " + std::to_string(playerIndex + 1) +
                                    ": " + player.getName();
    sf::Text nameText(playerLabel, font, 13);
    nameText.setFillColor(active ? sf::Color(235, 205, 122) : sf::Color(205, 218, 210));
    const sf::FloatRect nameBounds = nameText.getLocalBounds();
    nameText.setOrigin(alignRight ? nameBounds.left + nameBounds.width : nameBounds.left,
                       nameBounds.top + nameBounds.height / 2.f);
    nameText.setPosition(alignRight ? panelX + panelWidth - 14.f : panelX + 14.f,
                         panelY + 12.f);
    window.draw(nameText);

    if (active) {
        const float badgeWidth = 76.f;
        sf::RectangleShape badge(sf::Vector2f(badgeWidth, 17.f));
        badge.setPosition(alignRight ? panelX + 14.f : panelX + panelWidth - badgeWidth - 14.f,
                          panelY + 4.f);
        badge.setFillColor(sf::Color(205, 170, 91, 55));
        badge.setOutlineThickness(1.f);
        badge.setOutlineColor(sf::Color(205, 170, 91, 180));
        window.draw(badge);
        drawText(window, "GILIRAN", 9, badge.getPosition().x + badgeWidth / 2.f,
                 panelY + 12.f, sf::Color(235, 205, 122));
    }

    std::string groupLabel = " OPEN ";
    if (player.getGroup() == BallGroup::Solid) groupLabel = "SOLID";
    else if (player.getGroup() == BallGroup::Stripe) groupLabel = "STRIPE";
    sf::Text groupText(groupLabel, font, 11);
    groupText.setFillColor(sf::Color(190, 211, 205));
    const sf::FloatRect groupBounds = groupText.getLocalBounds();
    groupText.setOrigin(alignRight ? groupBounds.left + groupBounds.width : groupBounds.left,
                        groupBounds.top + groupBounds.height / 2.f);
    groupText.setPosition(alignRight ? panelX + panelWidth - 14.f : panelX + 14.f,
                          panelY + 32.f);
    window.draw(groupText);

    // Panel menampilkan daftar milik Player, tanpa menentukan kepemilikan atau aturan foul.
    const std::vector<int>& pocketedBalls = player.getPocketedBalls();
    sf::Text scoreText("BOLA MASUK: " + std::to_string(pocketedBalls.size()) + "/7", font, 11);
    scoreText.setFillColor(sf::Color(235, 205, 122));
    const sf::FloatRect scoreBounds = scoreText.getLocalBounds();
    scoreText.setOrigin(alignRight ? scoreBounds.left + scoreBounds.width : scoreBounds.left,
                        scoreBounds.top + scoreBounds.height / 2.f);
    scoreText.setPosition(alignRight ? panelX + panelWidth - 120.f : panelX + 120.f,
                          panelY + 32.f);
    window.draw(scoreText);

    const float iconRadius = 8.f;
    const float iconSpacing = 14.f;
    const float firstIconCenterX = alignRight ? panelX + panelWidth - 255.f
                                               : panelX + 255.f;
    for (size_t i = 0; i < pocketedBalls.size(); ++i) {
        Ball icon(pocketedBalls[i], iconRadius);
        const float direction = alignRight ? -1.f : 1.f;
        icon.setPosition(firstIconCenterX + direction * i * iconSpacing, panelY + 32.f);
        icon.draw(window);
    }
}

void UIManager::drawBreakPocketedBalls(sf::RenderWindow& window,
                                       const std::vector<int>& ballNumbers,
                                       size_t breakPocketedCount) {
    // Bola break ditampilkan netral karena kelompok pemain belum ditentukan.
    if (breakPocketedCount == 0) return;
    if (breakPocketedCount > ballNumbers.size())
        breakPocketedCount = ballNumbers.size();

    const float iconRadius = 7.f;
    const float iconSpacing = 18.f;
    sf::Text label("BOLA BREAK (BELUM DIBAGI):", font, 10);
    label.setFillColor(sf::Color(190, 211, 205));
    const sf::FloatRect labelBounds = label.getLocalBounds();
    const float iconsWidth = breakPocketedCount * iconSpacing;
    const float totalWidth = labelBounds.width + 10.f + iconsWidth;
    const float left = GameLayout::WINDOW_CENTER_X - totalWidth / 2.f;
    label.setOrigin(labelBounds.left, labelBounds.top + labelBounds.height / 2.f);
    label.setPosition(left, 635.f);
    window.draw(label);

    const float firstCenterX = left + labelBounds.width + 10.f + iconRadius;
    for (size_t i = 0; i < breakPocketedCount; ++i) {
        Ball icon(ballNumbers[i], iconRadius);
        icon.setPosition(firstCenterX + i * iconSpacing, 635.f);
        icon.draw(window);
    }
}

void UIManager::drawResult(sf::RenderWindow& window, const TwoPlayerMode& mode,
                           sf::Vector2f mousePos) {
    // Layar hasil membaca pemenang dan alasan yang sudah ditetapkan TwoPlayerMode.
    drawBackground(window);
    drawText(window, "PERTANDINGAN SELESAI", 32, GameLayout::WINDOW_CENTER_X,
             245.f, sf::Color(235, 205, 122));

    const Player* winner = mode.getWinner();
    const std::string winnerText = winner
        ? winner->getName() + " MENANG!" : "PEMENANG TIDAK TERSEDIA";
    drawText(window, winnerText, 27, GameLayout::WINDOW_CENTER_X, 305.f,
             sf::Color::White);

    std::string reasonText;
    switch (mode.getWinReason()) {
        case WinReason::EightBallLegal:
            reasonText = "Bola 8 dimasukkan secara sah";
            break;
        case WinReason::EightBallTooEarly:
            reasonText = "Bola 8 dimasukkan terlalu awal";
            break;
        case WinReason::EightBallWithFoul:
            reasonText = "Bola 8 masuk bersamaan dengan foul";
            break;
        default:
            reasonText.clear();
            break;
    }
    if (!reasonText.empty())
        drawText(window, reasonText, 17, GameLayout::WINDOW_CENTER_X, 345.f,
                 sf::Color(190, 211, 205));

    btnPlayAgain.draw(window, mousePos);
    btnResultMenu.draw(window, mousePos);
}

void UIManager::drawPracticeResult(sf::RenderWindow& window, int pocketedCount,
                                   int shotCount, sf::Vector2f mousePos) {
    drawBackground(window);
    drawText(window, "LATIHAN SELESAI", 32, GameLayout::WINDOW_CENTER_X,
             235.f, sf::Color(235, 205, 122));
    drawText(window, "Seluruh bola berhasil dimasukkan!", 19,
             GameLayout::WINDOW_CENTER_X, 280.f, sf::Color::White);
    drawText(window, "BOLA MASUK: " + std::to_string(pocketedCount) + "/15", 21,
             GameLayout::WINDOW_CENTER_X, 320.f, sf::Color(235, 205, 122));
    drawText(window, "JUMLAH PUKULAN: " + std::to_string(shotCount), 18,
             GameLayout::WINDOW_CENTER_X, 350.f, sf::Color(190, 211, 205));

    btnPracticeAgain.draw(window, mousePos);
    btnResultMenu.draw(window, mousePos);
}

ResultAction UIManager::resultClick(sf::Vector2f mousePos) const {
    // UI hanya mengembalikan aksi; Game yang menjalankan reset atau kembali ke menu.
    if (btnPlayAgain.contains(mousePos)) return ResultAction::PlayAgain;
    if (btnResultMenu.contains(mousePos)) return ResultAction::MainMenu;
    return ResultAction::None;
}

ResultAction UIManager::practiceResultClick(sf::Vector2f mousePos) const {
    if (btnPracticeAgain.contains(mousePos)) return ResultAction::PlayAgain;
    if (btnResultMenu.contains(mousePos)) return ResultAction::MainMenu;
    return ResultAction::None;
}

sf::FloatRect UIManager::getPowerBarRect(int playerIndex)
{
    const float x = playerIndex == 1
        ? GameLayout::WINDOW_WIDTH - GameLayout::POWER_BAR_SIDE_MARGIN -
          GameLayout::POWER_BAR_WIDTH
        : GameLayout::POWER_BAR_SIDE_MARGIN;
    return sf::FloatRect(x, GameLayout::POWER_BAR_CENTER_Y -
                         GameLayout::POWER_BAR_HEIGHT / 2.f,
                         GameLayout::POWER_BAR_WIDTH, GameLayout::POWER_BAR_HEIGHT);
}

void UIManager::drawPowerBar(sf::RenderTarget& window, float power,
                             int playerIndex, bool showPercentage) const
{
    if (power < 0.f) power = 0.f;
    if (power > 1.f) power = 1.f;

    const sf::FloatRect bar = getPowerBarRect(playerIndex);
    const float x = bar.left;
    const float y = bar.top;
    const float width = bar.width;
    const float height = bar.height;
    const float inset = GameLayout::POWER_BAR_INSET;
    const float innerHeight = height - inset * 2.f;
    const float levelLabelX = playerIndex == 1
        ? x + width + GameLayout::POWER_LEVEL_LABEL_GAP
        : x - GameLayout::POWER_LEVEL_LABEL_GAP - GameLayout::POWER_LEVEL_LABEL_WIDTH;

    sf::Text label("POWER", font, 16);
    label.setStyle(sf::Text::Bold);
    label.setFillColor(sf::Color(235, 205, 122));
    sf::FloatRect labelBounds = label.getLocalBounds();
    label.setOrigin(labelBounds.left + labelBounds.width / 2.f,
                    labelBounds.top + labelBounds.height / 2.f);
    label.setPosition(x + width / 2.f, y - 22.f);
    window.draw(label);

    sf::RectangleShape background(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(sf::Color(18, 30, 28));
    window.draw(background);

    sf::RectangleShape empty(sf::Vector2f(width - inset * 2.f, innerHeight));
    empty.setPosition(x + inset, y + inset);
    empty.setFillColor(sf::Color(5, 12, 10));
    window.draw(empty);

    const float segmentHeight = innerHeight / GameLayout::POWER_BAR_SEGMENTS;
    for (int i = 0; i < GameLayout::POWER_BAR_SEGMENTS; ++i)
    {
        float amount = power * GameLayout::POWER_BAR_SEGMENTS - i;
        if (amount <= 0.f) break;
        if (amount > 1.f) amount = 1.f;
        const float filledHeight = segmentHeight * amount;
        const float segmentBottom = y + height - inset - i * segmentHeight;
        sf::RectangleShape segment(
            sf::Vector2f(width - inset * 2.f, filledHeight));
        segment.setPosition(x + inset, segmentBottom - filledHeight);
        segment.setFillColor(powerColor((i + 0.5f) / GameLayout::POWER_BAR_SEGMENTS));
        window.draw(segment);
    }

    for (int level = 20; level <= 80; level += 20)
    {
        const float lineY = y + height * (1.f - level / 100.f);
        sf::RectangleShape divider(sf::Vector2f(width + 8.f, 1.5f));
        divider.setPosition(x - 4.f, lineY - 0.75f);
        divider.setFillColor(sf::Color(235, 235, 220, 220));
        window.draw(divider);
    }

    for (int level = 20; level <= 100; level += 20)
    {
        const float textY = y + height * (1.f - level / 100.f)
                          - GameLayout::POWER_LEVEL_LABEL_HEIGHT / 2.f;
        sf::Text levelLabel;
        levelLabel.setFont(font);
        levelLabel.setString(std::to_string(level));
        levelLabel.setCharacterSize(12);
        levelLabel.setFillColor(sf::Color(220, 225, 210));
        sf::FloatRect bounds = levelLabel.getLocalBounds();
        if (playerIndex == 1)
            levelLabel.setPosition(levelLabelX, textY - bounds.top);
        else
            levelLabel.setPosition(levelLabelX + GameLayout::POWER_LEVEL_LABEL_WIDTH - bounds.width,
                                   textY - bounds.top);
        window.draw(levelLabel);
    }

    if (showPercentage)
    {
        sf::Text percent;
        percent.setFont(font);
        percent.setString(std::to_string(static_cast<int>(power * 100.f + 0.5f)) + "%");
        percent.setCharacterSize(14);
        percent.setFillColor(sf::Color(235, 205, 122));
        sf::FloatRect bounds = percent.getLocalBounds();
        percent.setOrigin(bounds.left + bounds.width / 2.f,
                          bounds.top + bounds.height / 2.f);
        percent.setPosition(x + width / 2.f, y + height + 21.f);
        window.draw(percent);
    }

    sf::RectangleShape outline(sf::Vector2f(width, height));
    outline.setPosition(x, y);
    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineThickness(2.f);
    outline.setOutlineColor(sf::Color(205, 170, 91));
    window.draw(outline);
}

MenuAction UIManager::menuClick(sf::Vector2f mousePos) const {
    if (btnVersus.contains(mousePos)) return MenuAction::StartVersus;
    if (btnPractice.contains(mousePos)) return MenuAction::StartPractice;
    if (btnExit.contains(mousePos)) return MenuAction::Exit;
    return MenuAction::None;
}
