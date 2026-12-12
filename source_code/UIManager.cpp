#include "UIManager.h"
#include "Layout.h"
#include "TwoPlayerMode.h"
#include <iostream>

namespace {
    const float PLAYER_PANEL_WIDTH = 400.f;
    const float PLAYER_PANEL_X_MARGIN = 140.f;
    const float PLAYER_PANEL_Y = 26.f;
    const float PLAYER_PANEL_HEIGHT = 70.f;
    const float CENTER_PANEL_WIDTH = 160.f;
    const float PLAYER_PANEL_TEXT_PADDING = 14.f;
    const float PLAYER_PANEL_NAME_Y_OFFSET = 12.f;
    const float PLAYER_PANEL_CONTENT_Y_OFFSET = 37.f;
    const float PLAYER_BADGE_WIDTH = 76.f;
    const float PLAYER_BADGE_HEIGHT = 17.f;
    const float PLAYER_BADGE_Y_OFFSET = 4.f;
    const float PLAYER_SLOT_RADIUS = 9.f;
    const float PLAYER_SLOT_SPACING = 26.f;
    const float PLAYER_SLOT_FIRST_CENTER_OFFSET = 70.f;
    const float PLAYER_SLOT_OUTLINE_THICKNESS = 1.5f;
    const float PLAYER_PANEL_ACTIVE_OUTLINE_THICKNESS = 1.5f;
    const float PLAYER_PANEL_INACTIVE_OUTLINE_THICKNESS = 1.f;
    const float EIGHT_BALL_RING_RADIUS = PLAYER_SLOT_RADIUS + 1.5f;
    const float EIGHT_BALL_RING_OUTLINE_THICKNESS = 2.f;
    const int PLAYER_GROUP_SLOT_COUNT = 7;
    const unsigned int PLAYER_SLOT_POINT_COUNT = 32;
    const sf::Uint8 INACTIVE_BALL_ALPHA = 155;

    const sf::Color CENTER_PANEL_FILL(8, 30, 29, 230);
    const sf::Color CENTER_PANEL_OUTLINE(87, 111, 101);
    const sf::Color CENTER_PANEL_LABEL_COLOR(190, 211, 205);
    const sf::Color ACTIVE_PANEL_FILL(21, 53, 45, 245);
    const sf::Color INACTIVE_PANEL_FILL(8, 30, 29, 170);
    const sf::Color ACTIVE_PANEL_OUTLINE(205, 170, 91);
    const sf::Color INACTIVE_PANEL_OUTLINE(87, 111, 101, 145);
    const sf::Color ACTIVE_NAME_COLOR(235, 205, 122);
    const sf::Color INACTIVE_NAME_COLOR(205, 218, 210, 180);
    const sf::Color ACTIVE_SECONDARY_TEXT(190, 211, 205);
    const sf::Color INACTIVE_SECONDARY_TEXT(190, 211, 205, 165);
    const sf::Color ACTIVE_SLOT_OUTLINE(130, 150, 142, 210);
    const sf::Color INACTIVE_SLOT_OUTLINE(130, 150, 142, 115);
    const sf::Color ACTIVE_EIGHT_SLOT_OUTLINE(65, 80, 74, 230);
    const sf::Color INACTIVE_EIGHT_SLOT_OUTLINE(65, 80, 74, 145);
    const sf::Color ACTIVE_EIGHT_BALL_RING(235, 205, 122, 240);
    const sf::Color INACTIVE_EIGHT_BALL_RING(235, 205, 122, 150);
    const sf::Color EMPTY_SLOT_FILL(0, 0, 0, 0);
    const sf::Color ACTIVE_BADGE_FILL(205, 170, 91, 55);
    const sf::Color ACTIVE_BADGE_OUTLINE(205, 170, 91, 180);
    const sf::Color TIMER_NORMAL_COLOR(235, 205, 122);
    const sf::Color TIMER_WARNING_COLOR(245, 220, 55);
    const sf::Color TIMER_CRITICAL_COLOR(225, 55, 50);
    const float TIMER_WARNING_SECONDS = 15.f;
    const float TIMER_CRITICAL_SECONDS = 5.f;
    const unsigned int CENTER_MODE_FONT_SIZE = 12;
    const float CENTER_MODE_Y_OFFSET = 13.f;
    const unsigned int CENTER_TIMER_FONT_SIZE = 16;
    const float CENTER_TIMER_Y_OFFSET = 37.f;
    const float CENTER_STATUS_Y_OFFSET = 58.f;
    const unsigned int CENTER_STATUS_FONT_SIZE = 9;
    const sf::Color CENTER_MODE_COLOR(235, 205, 122);
    const float NOTICE_FADE_IN_SECONDS = 0.2f;
    const float NOTICE_FADE_OUT_SECONDS = 0.3f;
    const float NOTICE_BOX_WIDTH = 600.f;
    const float NOTICE_BOX_HEIGHT = 174.f;
    const float NOTICE_BORDER_THICKNESS = 2.f;
    const float NOTICE_TITLE_Y_OFFSET = -48.f;
    const float NOTICE_DETAIL_Y_OFFSET = 0.f;
    const float NOTICE_RECIPIENT_Y_OFFSET = 42.f;
    const unsigned int NOTICE_TITLE_FONT_SIZE = 34;
    const unsigned int NOTICE_DETAIL_FONT_SIZE = 20;
    const unsigned int NOTICE_RECIPIENT_FONT_SIZE = 18;
    const sf::Color NOTICE_BACKGROUND_COLOR(8, 30, 29, 175);
    const sf::Color NOTICE_BORDER_COLOR(205, 170, 91);
    const sf::Color NOTICE_TITLE_COLOR(235, 75, 65);
    const sf::Color NOTICE_DETAIL_COLOR(240, 240, 230);
    const sf::Color NOTICE_RECIPIENT_COLOR(235, 205, 122);

    sf::Color noticeColorWithOpacity(sf::Color color, float opacity)
    {
        color.a = static_cast<sf::Uint8>(color.a * opacity);
        return color;
    }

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

const float UIManager::NOTICE_DURATION_SECONDS = 2.5f;

UIManager::UIManager()
    : noticeActive(false), noticeElapsed(0.f), noticeDuration(0.f)
{
}

void UIManager::showNotice(const std::string& title, const std::string& detail,
                           float duration)
{
    if (duration <= 0.f) {
        clearNotice();
        return;
    }

    noticeTitle = title;
    noticeDetail = detail;
    noticeDuration = duration;
    noticeElapsed = 0.f;
    noticeActive = true;
}

void UIManager::update(float dt)
{
    if (!noticeActive || dt <= 0.f) return;
    noticeElapsed += dt;
    if (noticeElapsed >= noticeDuration) clearNotice();
}

void UIManager::clearNotice()
{
    noticeActive = false;
    noticeElapsed = 0.f;
    noticeDuration = 0.f;
    noticeTitle.clear();
    noticeDetail.clear();
}

void UIManager::drawNotice(sf::RenderWindow& window) const
{
    if (!noticeActive) return;

    float opacity = 1.f;
    if (noticeElapsed < NOTICE_FADE_IN_SECONDS)
        opacity = noticeElapsed / NOTICE_FADE_IN_SECONDS;
    else if (noticeDuration - noticeElapsed < NOTICE_FADE_OUT_SECONDS)
        opacity = (noticeDuration - noticeElapsed) / NOTICE_FADE_OUT_SECONDS;
    if (opacity < 0.f) opacity = 0.f;
    if (opacity > 1.f) opacity = 1.f;

    const sf::Vector2u windowSize = window.getSize();
    const float centerX = windowSize.x / 2.f;
    const float centerY = windowSize.y / 2.f;
    sf::RectangleShape panel(sf::Vector2f(NOTICE_BOX_WIDTH, NOTICE_BOX_HEIGHT));
    panel.setOrigin(NOTICE_BOX_WIDTH / 2.f, NOTICE_BOX_HEIGHT / 2.f);
    panel.setPosition(centerX, centerY);
    panel.setFillColor(noticeColorWithOpacity(NOTICE_BACKGROUND_COLOR, opacity));
    panel.setOutlineThickness(NOTICE_BORDER_THICKNESS);
    panel.setOutlineColor(noticeColorWithOpacity(NOTICE_BORDER_COLOR, opacity));
    window.draw(panel);

    const size_t separator = noticeDetail.find('\n');
    const std::string detailLine = separator == std::string::npos
        ? noticeDetail : noticeDetail.substr(0, separator);
    const std::string recipientLine = separator == std::string::npos
        ? std::string() : noticeDetail.substr(separator + 1);
    const auto drawCenteredText = [this, &window, centerX, centerY, opacity](
        const std::string& content, unsigned int fontSize, float yOffset,
        sf::Color color) {
        sf::Text text(content, font, fontSize);
        text.setFillColor(noticeColorWithOpacity(color, opacity));
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f,
                       bounds.top + bounds.height / 2.f);
        text.setPosition(centerX, centerY + yOffset);
        window.draw(text);
    };

    drawCenteredText(noticeTitle, NOTICE_TITLE_FONT_SIZE, NOTICE_TITLE_Y_OFFSET,
                     NOTICE_TITLE_COLOR);
    drawCenteredText(detailLine, NOTICE_DETAIL_FONT_SIZE, NOTICE_DETAIL_Y_OFFSET,
                     NOTICE_DETAIL_COLOR);
    if (!recipientLine.empty())
        drawCenteredText(recipientLine, NOTICE_RECIPIENT_FONT_SIZE,
                         NOTICE_RECIPIENT_Y_OFFSET, NOTICE_RECIPIENT_COLOR);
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

void UIManager::drawPlayBackground(sf::RenderWindow& window, bool versus,
                                   bool ballInHand) {
    window.draw(background);
    if (!versus)
        drawText(window, "MODE PRACTICE", 20, GameLayout::WINDOW_CENTER_X,
                 56.5f, sf::Color(235, 205, 122));
    drawText(window, std::string(
                 "Mouse: bidik | Tahan+seret: tarik | Lepas: pukul | Klik kanan/Esc: batal | F1: kantong | R: reset | M: mute") +
                 (ballInHand ? " | Seret bola putih untuk menempatkan" : ""),
             14, GameLayout::WINDOW_CENTER_X, versus ? 615.f : 632.f,
             sf::Color(190, 211, 205));
}

void UIManager::drawPracticeStats(sf::RenderTarget& window, int pocketedCount,
                                  int shotCount) const {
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
    sf::Text text("BALL IN HAND: seret, bidik, lalu pukul untuk mengunci", font, 9);
    text.setFillColor(sf::Color(235, 205, 122));
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.f,
                   bounds.top + bounds.height / 2.f);
    text.setPosition(GameLayout::WINDOW_CENTER_X, 104.f);
    window.draw(text);
}

void UIManager::drawVersusHud(sf::RenderWindow& window, const TwoPlayerMode& mode) {
    const float timeLeft = mode.getTimeLeft();
    const int secondsLeft = static_cast<int>(timeLeft + 0.999f);
    const sf::Color timerColor = timeLeft <= TIMER_CRITICAL_SECONDS
        ? TIMER_CRITICAL_COLOR
        : timeLeft <= TIMER_WARNING_SECONDS
            ? TIMER_WARNING_COLOR : TIMER_NORMAL_COLOR;

    sf::RectangleShape centerPanel(sf::Vector2f(CENTER_PANEL_WIDTH, PLAYER_PANEL_HEIGHT));
    centerPanel.setOrigin(CENTER_PANEL_WIDTH / 2.f, 0.f);
    centerPanel.setPosition(GameLayout::WINDOW_CENTER_X, PLAYER_PANEL_Y);
    centerPanel.setFillColor(CENTER_PANEL_FILL);
    centerPanel.setOutlineThickness(1.f);
    centerPanel.setOutlineColor(CENTER_PANEL_OUTLINE);
    window.draw(centerPanel);
    drawText(window, "MODE 1 VS 1", CENTER_MODE_FONT_SIZE,
             GameLayout::WINDOW_CENTER_X, PLAYER_PANEL_Y + CENTER_MODE_Y_OFFSET,
             CENTER_MODE_COLOR);
    drawText(window, "WAKTU: " + std::to_string(secondsLeft),
             CENTER_TIMER_FONT_SIZE, GameLayout::WINDOW_CENTER_X,
             PLAYER_PANEL_Y + CENTER_TIMER_Y_OFFSET, timerColor);
    if (mode.hasBallInHand()) {
        drawText(window, "BIH: SERET / BIDIK / PUKUL",
                 CENTER_STATUS_FONT_SIZE, GameLayout::WINDOW_CENTER_X,
                 PLAYER_PANEL_Y + CENTER_STATUS_Y_OFFSET,
                 CENTER_MODE_COLOR);
    } else if (mode.wasLastShotFoul()) {
        drawText(window, "FOUL", CENTER_STATUS_FONT_SIZE,
                 GameLayout::WINDOW_CENTER_X,
                 PLAYER_PANEL_Y + CENTER_STATUS_Y_OFFSET,
                 sf::Color(235, 178, 115));
    }

    drawPlayerPanel(window, mode.getPlayer(0), 0, mode.getCurrentPlayerIndex() == 0);
    drawPlayerPanel(window, mode.getPlayer(1), 1, mode.getCurrentPlayerIndex() == 1);
    drawBreakPocketedBalls(window, mode.getPocketedTargetNumbers(),
                           mode.getBreakPocketedCount());
}

void UIManager::drawPlayerPanel(sf::RenderWindow& window, const Player& player,
                                int playerIndex, bool active) {
    const float panelX = playerIndex == 0
        ? PLAYER_PANEL_X_MARGIN
        : GameLayout::WINDOW_WIDTH - PLAYER_PANEL_X_MARGIN - PLAYER_PANEL_WIDTH;
    const bool alignRight = playerIndex == 1;
    sf::RectangleShape panel(sf::Vector2f(PLAYER_PANEL_WIDTH, PLAYER_PANEL_HEIGHT));
    panel.setPosition(panelX, PLAYER_PANEL_Y);
    panel.setFillColor(active ? ACTIVE_PANEL_FILL : INACTIVE_PANEL_FILL);
    panel.setOutlineThickness(active
        ? PLAYER_PANEL_ACTIVE_OUTLINE_THICKNESS
        : PLAYER_PANEL_INACTIVE_OUTLINE_THICKNESS);
    panel.setOutlineColor(active ? ACTIVE_PANEL_OUTLINE : INACTIVE_PANEL_OUTLINE);
    window.draw(panel);

    const std::string playerLabel = "PEMAIN " + std::to_string(playerIndex + 1) +
                                    ": " + player.getName();
    sf::Text nameText(playerLabel, font, 13);
    nameText.setFillColor(active ? ACTIVE_NAME_COLOR : INACTIVE_NAME_COLOR);
    const sf::FloatRect nameBounds = nameText.getLocalBounds();
    nameText.setOrigin(alignRight ? nameBounds.left + nameBounds.width : nameBounds.left,
                       nameBounds.top + nameBounds.height / 2.f);
    nameText.setPosition(alignRight
                             ? panelX + PLAYER_PANEL_WIDTH - PLAYER_PANEL_TEXT_PADDING
                             : panelX + PLAYER_PANEL_TEXT_PADDING,
                         PLAYER_PANEL_Y + PLAYER_PANEL_NAME_Y_OFFSET);
    window.draw(nameText);

    if (active) {
        sf::RectangleShape badge(sf::Vector2f(PLAYER_BADGE_WIDTH, PLAYER_BADGE_HEIGHT));
        badge.setPosition(alignRight
                              ? panelX + PLAYER_PANEL_TEXT_PADDING
                              : panelX + PLAYER_PANEL_WIDTH - PLAYER_BADGE_WIDTH -
                                    PLAYER_PANEL_TEXT_PADDING,
                          PLAYER_PANEL_Y + PLAYER_BADGE_Y_OFFSET);
        badge.setFillColor(ACTIVE_BADGE_FILL);
        badge.setOutlineThickness(1.f);
        badge.setOutlineColor(ACTIVE_BADGE_OUTLINE);
        window.draw(badge);
        drawText(window, "GILIRAN", 9,
                 badge.getPosition().x + PLAYER_BADGE_WIDTH / 2.f,
                 PLAYER_PANEL_Y + PLAYER_PANEL_NAME_Y_OFFSET,
                 ACTIVE_NAME_COLOR);
    }

    std::string groupLabel = " OPEN ";
    if (player.getGroup() == BallGroup::Solid) groupLabel = "SOLID";
    else if (player.getGroup() == BallGroup::Stripe) groupLabel = "STRIPE";
    sf::Text groupText(groupLabel, font, 11);
    groupText.setFillColor(active ? ACTIVE_SECONDARY_TEXT : INACTIVE_SECONDARY_TEXT);
    const sf::FloatRect groupBounds = groupText.getLocalBounds();
    groupText.setOrigin(alignRight ? groupBounds.left + groupBounds.width : groupBounds.left,
                        groupBounds.top + groupBounds.height / 2.f);
    groupText.setPosition(alignRight
                              ? panelX + PLAYER_PANEL_WIDTH - PLAYER_PANEL_TEXT_PADDING
                              : panelX + PLAYER_PANEL_TEXT_PADDING,
                          PLAYER_PANEL_Y + PLAYER_PANEL_CONTENT_Y_OFFSET);
    window.draw(groupText);

    const std::vector<int>& pocketedBalls = player.getPocketedBalls();
    const float firstSlotCenterX = alignRight
        ? panelX + PLAYER_PANEL_WIDTH - PLAYER_SLOT_FIRST_CENTER_OFFSET
        : panelX + PLAYER_SLOT_FIRST_CENTER_OFFSET;
    const float direction = alignRight ? -1.f : 1.f;
    const float slotY = PLAYER_PANEL_Y + PLAYER_PANEL_CONTENT_Y_OFFSET;
    const sf::Color emptySlotOutline = active
        ? ACTIVE_SLOT_OUTLINE : INACTIVE_SLOT_OUTLINE;

    const auto drawEmptySlot = [&window](float centerX, float centerY,
                                         float radius,
                                         const sf::Color& outlineColor) {
        sf::CircleShape slot(radius, PLAYER_SLOT_POINT_COUNT);
        slot.setOrigin(radius, radius);
        slot.setPosition(centerX, centerY);
        slot.setFillColor(EMPTY_SLOT_FILL);
        slot.setOutlineThickness(PLAYER_SLOT_OUTLINE_THICKNESS);
        slot.setOutlineColor(outlineColor);
        window.draw(slot);
    };

    for (int slotIndex = 0; slotIndex < PLAYER_GROUP_SLOT_COUNT; ++slotIndex) {
        const float centerX = firstSlotCenterX +
            direction * slotIndex * PLAYER_SLOT_SPACING;
        if (static_cast<size_t>(slotIndex) < pocketedBalls.size()) {
            Ball icon(pocketedBalls[slotIndex], PLAYER_SLOT_RADIUS);
            icon.setPosition(centerX, slotY);
            if (active)
                icon.draw(window);
            else
                icon.drawAnimated(window, icon.getPosition(), 1.f, INACTIVE_BALL_ALPHA);
        } else {
            drawEmptySlot(centerX, slotY, PLAYER_SLOT_RADIUS, emptySlotOutline);
        }
    }

    const float eightBallCenterX = firstSlotCenterX +
        direction * PLAYER_GROUP_SLOT_COUNT * PLAYER_SLOT_SPACING;
    if (player.hasClearedGroup()) {
        sf::CircleShape readyRing(EIGHT_BALL_RING_RADIUS, PLAYER_SLOT_POINT_COUNT);
        readyRing.setOrigin(EIGHT_BALL_RING_RADIUS, EIGHT_BALL_RING_RADIUS);
        readyRing.setPosition(eightBallCenterX, slotY);
        readyRing.setFillColor(EMPTY_SLOT_FILL);
        readyRing.setOutlineThickness(EIGHT_BALL_RING_OUTLINE_THICKNESS);
        readyRing.setOutlineColor(active
            ? ACTIVE_EIGHT_BALL_RING : INACTIVE_EIGHT_BALL_RING);
        window.draw(readyRing);

        Ball eightBall(8, PLAYER_SLOT_RADIUS);
        eightBall.setPosition(eightBallCenterX, slotY);
        if (active)
            eightBall.draw(window);
        else
            eightBall.drawAnimated(window, eightBall.getPosition(), 1.f,
                                   INACTIVE_BALL_ALPHA);
    } else {
        const sf::Color eightSlotOutline = active
            ? ACTIVE_EIGHT_SLOT_OUTLINE : INACTIVE_EIGHT_SLOT_OUTLINE;
        drawEmptySlot(eightBallCenterX, slotY, PLAYER_SLOT_RADIUS,
                      eightSlotOutline);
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
