#include "Game.h"
#include "Layout.h"
#include "PracticeMode.h"
#include "TwoPlayerMode.h"
#include <algorithm>
#include <limits>

namespace {
    const float BALL_RADIUS = 12.f;
    const float POCKET_ANIM_DURATION = 0.35f;
}

Game::Game()
    : state(GameState::Menu),
      table(GameLayout::TABLE_BOUNDS_LEFT, GameLayout::TABLE_BOUNDS_TOP,
            GameLayout::TABLE_WIDTH, GameLayout::TABLE_HEIGHT),
      aim(table.getBounds()),
      showPocketDebug(false),
      cueBallRespawnPending(false),
      cueBallPlacementState(CueBallPlacementState::Idle),
      lastValidCueBallPosition(0.f, 0.f),
      cueBallDragOffset(0.f, 0.f),
      ballInHandPositionInitialized(false),
      notifiedPocketedCount(0) {
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;
    window.create(sf::VideoMode(GameLayout::WINDOW_WIDTH, GameLayout::WINDOW_HEIGHT),
                  "SimulasiBilliard",
                  sf::Style::Titlebar | sf::Style::Close, settings);
    window.setFramerateLimit(60);

    if (!ui.load()) {
        window.close();
        return;
    }
    sound.load();
    physics.setSoundManager(&sound);
    Ball::setFont(&ui.getFont());
    startMatch();
}

void Game::startMatch() {
    ui.clearNotice();
    table.rackBalls(balls, BALL_RADIUS);
    cue.cancelPull();
    resetBallInHandPlacement();
    physics.resetPocketedBalls();
    pocketAnimationStarted.assign(balls.size(), false);
    pocketAnimations.clear();
    cueBallRespawnPending = false;
    notifiedPocketedCount = 0;
    PracticeMode* practice = dynamic_cast<PracticeMode*>(mode.get());
    if (practice) practice->resetRack();
    TwoPlayerMode* versus = dynamic_cast<TwoPlayerMode*>(mode.get());
    if (versus) versus->resetMatch();
}

void Game::showFoulNotice(const TwoPlayerMode& versus, const TurnResult& result)
{
    if (result.foul == FoulType::None) return;
    cue.cancelPull();

    std::string reason;
    switch (result.foul)
    {
        case FoulType::CueBallPocketed:
            reason = "Bola putih masuk ke kantong.";
            break;
        case FoulType::NoBallHit:
            reason = "Bola putih tidak mengenai bola mana pun.";
            break;
        case FoulType::WrongBallHit:
            reason = "Bola pertama yang dikenai bukan bola kelompok pemain.";
            break;
        case FoulType::TimeUp:
            reason = "Waktu giliran habis.";
            break;
        default:
            return;
    }

    const std::string& nextPlayerName =
        versus.getPlayer(result.nextPlayer).getName();
    std::string recipient;
    if (result.ballInHand)
        recipient = nextPlayerName + " mendapat Ball in Hand.";
    else if (result.gameOver)
        recipient = nextPlayerName + " memenangkan pertandingan.";
    else
        recipient = nextPlayerName + " mendapat giliran berikutnya.";

    ui.showNotice("FOUL!", reason + "\n" + recipient,
                  UIManager::NOTICE_DURATION_SECONDS);
}

bool Game::cueBallMoving() const {
    return balls[0].isMoving();
}

bool Game::isBallInHandReady() const
{
    return mode && mode->hasBallInHand() && !mode->isGameOver() &&
           state != GameState::Menu && state != GameState::Result &&
           state != GameState::PracticeResult &&
           !cueBallRespawnPending && !balls.empty() &&
           !balls[0].isPocketed() && physics.allBallsStopped(balls) &&
           pocketAnimations.empty();
}

bool Game::isCueBallHit(const sf::Vector2f& position) const
{
    if (balls.empty() || balls[0].isPocketed()) return false;
    const sf::Vector2f delta = position - balls[0].getPosition();
    const float hitRadius = balls[0].getRadius() + 2.f;
    return delta.x * delta.x + delta.y * delta.y <= hitRadius * hitRadius;
}

void Game::beginCueBallDrag(const sf::Vector2f& mousePosition)
{
    if (!isBallInHandReady() || cue.isPulling() || cue.getPower() > 0.f) return;

    cue.cancelPull();
    cueBallDragOffset = balls[0].getPosition() - mousePosition;
    cueBallPlacementState = CueBallPlacementState::Dragging;
    balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
}

void Game::updateCueBallDrag(const sf::Vector2f& mousePosition)
{
    if (cueBallPlacementState != CueBallPlacementState::Dragging) return;

    balls[0].setPosition(mousePosition + cueBallDragOffset);
    balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
    balls[0].setPocketed(false);
}

void Game::endCueBallDrag(const sf::Vector2f& mousePosition)
{
    updateCueBallDrag(mousePosition);
    if (isValidCuePosition(balls[0].getPosition())) {
        lastValidCueBallPosition = balls[0].getPosition();
    } else {
        balls[0].setPosition(lastValidCueBallPosition);
    }
    cueBallPlacementState = CueBallPlacementState::Idle;
    cueBallDragOffset = sf::Vector2f(0.f, 0.f);
}

void Game::cancelCueBallDrag()
{
    if (cueBallPlacementState != CueBallPlacementState::Dragging) return;

    balls[0].setPosition(lastValidCueBallPosition);
    balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
    cueBallPlacementState = CueBallPlacementState::Idle;
    cueBallDragOffset = sf::Vector2f(0.f, 0.f);
}

void Game::prepareBallInHand()
{
    if (!mode || !mode->hasBallInHand() || mode->isGameOver()) {
        resetBallInHandPlacement();
        return;
    }
    if (!isBallInHandReady() || ballInHandPositionInitialized) return;

    const sf::Vector2f origin = balls[0].getPosition();
    if (!isValidCuePosition(origin))
        balls[0].setPosition(findOpenCueBallPosition(origin));
    balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
    balls[0].setPocketed(false);
    lastValidCueBallPosition = balls[0].getPosition();
    ballInHandPositionInitialized = true;
    cue.cancelPull();
}

void Game::resetBallInHandPlacement()
{
    cueBallPlacementState = CueBallPlacementState::Idle;
    cueBallDragOffset = sf::Vector2f(0.f, 0.f);
    ballInHandPositionInitialized = false;
}

sf::Vector2f Game::findOpenCueBallPosition(const sf::Vector2f& origin) const
{
    const sf::FloatRect bounds = table.getBounds();
    const float radius = balls[0].getRadius();
    const float spacing = radius / 2.f;
    sf::Vector2f bestPosition = origin;
    float bestDistanceSquared = std::numeric_limits<float>::max();

    // Kandidat harus berada di kain meja, jauh dari kantong dan bola lain.
    const auto isPositionAvailable = [this, &bounds, radius](const sf::Vector2f& candidate) {
        if (candidate.x < bounds.left + radius ||
            candidate.x > bounds.left + bounds.width - radius ||
            candidate.y < bounds.top + radius ||
            candidate.y > bounds.top + bounds.height - radius)
            return false;

        for (int i = 0; i < table.getPocketCount(); ++i)
        {
            const sf::Vector2f delta = candidate - table.getPocket(i).getPosition();
            const float minimum = table.getPocket(i).getRadius() + 1.f;
            if (delta.x * delta.x + delta.y * delta.y <= minimum * minimum)
                return false;
        }

        for (size_t i = 1; i < balls.size(); ++i)
        {
            if (balls[i].isPocketed()) continue;
            const sf::Vector2f delta = candidate - balls[i].getPosition();
            const float minimum = radius + balls[i].getRadius() + 2.f;
            if (delta.x * delta.x + delta.y * delta.y < minimum * minimum)
                return false;
        }
        return true;
    };

    const auto considerPosition = [this, &isPositionAvailable, &bestPosition,
                                   &bestDistanceSquared, &origin](
                                      const sf::Vector2f& candidate) {
        if (!isPositionAvailable(candidate)) return;
        const sf::Vector2f delta = candidate - origin;
        const float distanceSquared = delta.x * delta.x + delta.y * delta.y;
        if (distanceSquared < bestDistanceSquared)
        {
            bestDistanceSquared = distanceSquared;
            bestPosition = candidate;
        }
    };

    // Periksa seluruh area lalu pilih titik valid dengan jarak terkecil dari titik awal.
    considerPosition(origin);
    for (float y = bounds.top + radius; y <= bounds.top + bounds.height - radius; y += spacing)
        for (float x = bounds.left + radius; x <= bounds.left + bounds.width - radius; x += spacing)
            considerPosition(sf::Vector2f(x, y));

    return bestPosition;
}

bool Game::isValidCuePosition(const sf::Vector2f& position) const
{
    // Dipakai saat menaruh cue ball dengan ball in hand agar tidak keluar meja atau menimpa bola/kantong.
    if (balls.empty()) return false;
    const TwoPlayerMode* versus = dynamic_cast<const TwoPlayerMode*>(mode.get());
    const bool restrictedBallInHand = mode && mode->hasBallInHand() &&
        (state == GameState::Practice ||
         (versus && versus->isBreakShot()));
    if (restrictedBallInHand &&
        position.x > table.getHeadSpot().x)
        return false;

    const sf::FloatRect bounds = table.getBounds();
    const float radius = balls[0].getRadius();
    if (position.x < bounds.left + radius ||
        position.x > bounds.left + bounds.width - radius ||
        position.y < bounds.top + radius ||
        position.y > bounds.top + bounds.height - radius)
        return false;

    for (int i = 0; i < table.getPocketCount(); ++i)
    {
        const sf::Vector2f delta = position - table.getPocket(i).getPosition();
        const float pocketRadius = table.getPocket(i).getRadius();
        if (delta.x * delta.x + delta.y * delta.y <= pocketRadius * pocketRadius)
            return false;
    }

    for (size_t i = 1; i < balls.size(); ++i)
    {
        if (balls[i].isPocketed()) continue;
        const sf::Vector2f delta = position - balls[i].getPosition();
        const float minimum = radius + balls[i].getRadius() + 1.f;
        if (delta.x * delta.x + delta.y * delta.y < minimum * minimum)
            return false;
    }
    return true;
}

void Game::startPocketAnimations()
{
    if (pocketAnimationStarted.size() != balls.size())
        pocketAnimationStarted.assign(balls.size(), false);

    for (size_t i = 0; i < balls.size(); ++i)
    {
        if (!balls[i].isPocketed() || pocketAnimationStarted[i]) continue;

        int nearestPocket = 0;
        sf::Vector2f delta = balls[i].getPosition() - table.getPocket(0).getPosition();
        float nearestDistance = delta.x * delta.x + delta.y * delta.y;
        for (int pocketIndex = 1; pocketIndex < table.getPocketCount(); ++pocketIndex)
        {
            delta = balls[i].getPosition() - table.getPocket(pocketIndex).getPosition();
            const float distance = delta.x * delta.x + delta.y * delta.y;
            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                nearestPocket = pocketIndex;
            }
        }

        pocketAnimations.push_back(PocketAnimation(
            balls[i], table.getPocket(nearestPocket).getPosition(), POCKET_ANIM_DURATION));
        pocketAnimationStarted[i] = true;
        if (balls[i].getNumber() == 0) cueBallRespawnPending = true;
    }
}

void Game::updatePocketAnimations(float dt)
{
    for (size_t i = 0; i < pocketAnimations.size();)
    {
        pocketAnimations[i].elapsed += dt;
        if (pocketAnimations[i].elapsed >= pocketAnimations[i].duration)
            pocketAnimations.erase(pocketAnimations.begin() + i);
        else
            ++i;
    }
}

bool Game::hasPocketAnimation(int ballNumber) const
{
    for (size_t i = 0; i < pocketAnimations.size(); ++i)
        if (pocketAnimations[i].ball.getNumber() == ballNumber) return true;
    return false;
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        const float dt = clock.restart().asSeconds();
        handleEvents();
        update(dt);
        render();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            continue;
        }

        if (event.type == sf::Event::LostFocus ||
            event.type == sf::Event::MouseLeft) {
            cancelCueBallDrag();
            continue;
        }

        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape) {
            if (cue.isPulling() ||
                cueBallPlacementState == CueBallPlacementState::Dragging) {
                cancelCueBallDrag();
                cue.cancelPull();
                ui.clearNotice();
                continue;
            } else if (state == GameState::Menu) {
                window.close();
            } else if (state == GameState::Practice) {
                cue.cancelPull();
                state = GameState::Menu;
                resetBallInHandPlacement();
                mode.reset();
            } else {
                state = GameState::Menu;
                resetBallInHandPlacement();
                mode.reset();
            }
            ui.clearNotice();
            continue;
        }

        if (ui.isNoticeActive()) continue;

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::R &&
                (state == GameState::Versus || state == GameState::Practice)) {
                // Rack dan statistik mode direset melalui jalur awal pertandingan yang sama.
                startMatch();
            }
            if (event.key.code == sf::Keyboard::M) sound.toggleMute();
            if (event.key.code == sf::Keyboard::F1 &&
                (state == GameState::Versus || state == GameState::Practice)) {
                showPocketDebug = !showPocketDebug;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mouse = window.mapPixelToCoords(
                sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (state == GameState::Result) {
                const ResultAction action = ui.resultClick(mouse);
                if (action == ResultAction::PlayAgain) {
                    startMatch();
                    state = GameState::Versus;
                } else if (action == ResultAction::MainMenu) {
                    resetBallInHandPlacement();
                    mode.reset();
                    state = GameState::Menu;
                }
            } else if (state == GameState::PracticeResult) {
                const ResultAction action = ui.practiceResultClick(mouse);
                if (action == ResultAction::PlayAgain) {
                    startMatch();
                    state = GameState::Practice;
                } else if (action == ResultAction::MainMenu) {
                    cue.cancelPull();
                    resetBallInHandPlacement();
                    mode.reset();
                    state = GameState::Menu;
                }
            } else if (state == GameState::Menu) {
                MenuAction action = ui.menuClick(mouse);
                if (action == MenuAction::StartVersus) {
                    mode.reset(new TwoPlayerMode());
                    startMatch();
                    state = GameState::Versus;
                }
                else if (action == MenuAction::StartPractice) {
                    mode.reset(new PracticeMode());
                    startMatch();
                    state = GameState::Practice;
                }
                else if (action == MenuAction::Exit) window.close();
            } else {
                if (cue.isPulling() || cue.getPower() > 0.f) continue;
                prepareBallInHand();
                if (isBallInHandReady() && !cue.isPulling() &&
                    cue.getPower() == 0.f && isCueBallHit(mouse)) {
                    beginCueBallDrag(mouse);
                } else if ((!mode || !mode->isGameOver()) &&
                           physics.allBallsStopped(balls) && !cueBallMoving() &&
                           !balls[0].isPocketed()) {
                    cue.setAngle(mouse, balls[0].getPosition());
                    cue.beginPull(mouse);
                }
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Right) {
            cancelCueBallDrag();
            cue.cancelPull();
        }

        if (event.type == sf::Event::MouseButtonReleased &&
            event.mouseButton.button == sf::Mouse::Left) {
            if (cueBallPlacementState == CueBallPlacementState::Dragging) {
                const sf::Vector2f mouse = window.mapPixelToCoords(
                    sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                endCueBallDrag(mouse);
                continue;
            }
            if (!cue.isPulling()) continue;

            sf::Vector2f mouse = window.mapPixelToCoords(
                sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
            TwoPlayerMode* versus = dynamic_cast<TwoPlayerMode*>(mode.get());
            if (state != GameState::Menu && (!mode || !mode->isGameOver()) &&
                physics.allBallsStopped(balls)) {
                cue.updatePull(mouse);
                if (cue.getPower() > Cue::minShotPower()) {
                    const float shotPower = cue.getPower();
                    if (mode && mode->hasBallInHand()) {
                        mode->confirmBallInHand();
                        resetBallInHandPlacement();
                    }
                    if (versus) {
                        physics.resetShotEvents();
                        versus->beginShot();
                    }
                    cue.shoot(balls[0]);
                    sound.play(SoundEffect::CueHit, 0.25f + 0.75f * shotPower);
                    // Hitung hanya setelah validasi daya dan eksekusi pukulan berhasil.
                    PracticeMode* practice = dynamic_cast<PracticeMode*>(mode.get());
                    if (practice) practice->recordShot();
                }
                else cue.cancelPull();
            } else {
                cue.cancelPull();
            }
        }
    }
}

void Game::update(float dt) {
    const bool noticeWasActive = ui.isNoticeActive();
    ui.update(dt);
    if (noticeWasActive) {
        if (ui.isNoticeActive()) return;
        dt = 0.f;
    }

    if (state == GameState::Menu || state == GameState::Result ||
        state == GameState::PracticeResult) return;

    TwoPlayerMode* versus = dynamic_cast<TwoPlayerMode*>(mode.get());
    if (!isBallInHandReady()) physics.update(balls, table, dt);

    if (versus)
        versus->recordFirstCueBallContact(physics.getFirstCueBallCollisionNumber());

    const std::vector<int>& pocketedBalls = physics.getPocketedBalls();
    // Teruskan setiap event kantong satu kali ke aturan mode yang sedang aktif.
    while (mode && notifiedPocketedCount < pocketedBalls.size()) {
        const int number = pocketedBalls[notifiedPocketedCount++];
        if (number >= 0 && static_cast<size_t>(number) < balls.size())
            mode->onBallPocketed(balls[number]);
    }
    startPocketAnimations();
    updatePocketAnimations(dt);

    if (cueBallRespawnPending && !hasPocketAnimation(0) &&
        physics.allBallsStopped(balls)) {
        const sf::Vector2f origin = balls[0].getPosition();
        const sf::Vector2f cuePosition = state == GameState::Practice
            ? findOpenCueBallPosition(origin) : table.getHeadSpot();
        balls[0].setPosition(cuePosition);
        balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
        balls[0].setPocketed(false);
        cueBallRespawnPending = false;
        pocketAnimationStarted[0] = false;
    }

    PracticeMode* practice = dynamic_cast<PracticeMode*>(mode.get());
    if (state == GameState::Practice && practice && practice->isGameOver() &&
        !cueBallRespawnPending && physics.allBallsStopped(balls) &&
        pocketAnimations.empty()) {
        cue.cancelPull();
        state = GameState::PracticeResult;
        resetBallInHandPlacement();
        return;
    }

    prepareBallInHand();

    if (versus && versus->hasShotInProgress() && physics.allBallsStopped(balls) &&
        pocketAnimations.empty()) {
        versus->recordFirstCueBallContact(physics.getFirstCueBallCollisionNumber());
        const TurnResult turnResult = versus->onTurnEndWithResult(balls);
        if (turnResult.foul != FoulType::None)
            showFoulNotice(*versus, turnResult);
        if (turnResult.gameOver) {
            cue.cancelPull();
            cancelCueBallDrag();
            resetBallInHandPlacement();
            state = GameState::Result;
            return;
        }
        prepareBallInHand();
        if (turnResult.foul != FoulType::None) return;
    }

    if (versus && !versus->isGameOver() && !versus->hasShotInProgress() &&
        physics.allBallsStopped(balls) && pocketAnimations.empty() &&
        versus->updateTurnTimer(dt)) {
        cancelCueBallDrag();
        cue.cancelPull();
        const TurnResult turnResult = versus->onTimeUp();
        showFoulNotice(*versus, turnResult);
        prepareBallInHand();
        return;
    }

    if (cueBallPlacementState == CueBallPlacementState::Dragging) {
        const sf::Vector2f mouse =
            window.mapPixelToCoords(sf::Mouse::getPosition(window));
        updateCueBallDrag(mouse);
        return;
    }

    if (cue.isPulling() && physics.allBallsStopped(balls)) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        cue.updatePull(mouse);
    } else if (cue.isPulling()) {
        cue.cancelPull();
    } else if (physics.allBallsStopped(balls) && !cueBallMoving() &&
               !balls[0].isPocketed() && pocketAnimations.empty() &&
               (!versus || !versus->hasShotInProgress())) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        cue.setAngle(mouse, balls[0].getPosition());
        aim.calculate(balls[0], balls, cue.getAngle());
        if (versus)
            aim.setTargetValid(aim.hasTarget() &&
                               versus->isValidTargetBall(aim.getTargetBallNumber()));
    }
}

void Game::render() {
    window.clear();
    if (state == GameState::Menu) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        ui.drawMenu(window, mouse);
    } else if (state == GameState::Result) {
        const TwoPlayerMode* versus = dynamic_cast<const TwoPlayerMode*>(mode.get());
        if (versus) {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            ui.drawResult(window, *versus, mouse);
        } else {
            ui.drawMenu(window, window.mapPixelToCoords(sf::Mouse::getPosition(window)));
        }
    } else if (state == GameState::PracticeResult) {
        const PracticeMode* practice = dynamic_cast<const PracticeMode*>(mode.get());
        if (practice) {
            sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            ui.drawPracticeResult(window, practice->getPocketedCount(),
                                  practice->getShotCount(), mouse);
        } else {
            ui.drawMenu(window, window.mapPixelToCoords(sf::Mouse::getPosition(window)));
        }
    } else {
        ui.drawPlayBackground(window, state == GameState::Versus,
                              mode && mode->hasBallInHand());
        const TwoPlayerMode* versus = dynamic_cast<const TwoPlayerMode*>(mode.get());
        if (versus) ui.drawVersusHud(window, *versus);
        const PracticeMode* practice = dynamic_cast<const PracticeMode*>(mode.get());
        if (practice) ui.drawPracticeStats(window, practice->getPocketedCount(),
                                           practice->getShotCount());
        if (state == GameState::Practice && mode && mode->hasBallInHand())
            ui.drawBallInHandHint(window);
        const int powerBarPlayer = versus ? versus->getCurrentPlayerIndex() : 0;
        ui.drawPowerBar(window, cue.getPower(), powerBarPlayer, cue.isPulling());
        table.draw(window);
        for (size_t i = 0; i < pocketAnimations.size(); ++i)
        {
            const PocketAnimation& animation = pocketAnimations[i];
            float progress = animation.elapsed / animation.duration;
            if (progress < 0.f) progress = 0.f;
            if (progress > 1.f) progress = 1.f;
            const float eased = progress * progress;
            const sf::Vector2f position(
                animation.startPosition.x +
                    (animation.pocketPosition.x - animation.startPosition.x) * eased,
                animation.startPosition.y +
                    (animation.pocketPosition.y - animation.startPosition.y) * eased);
            const float scale = 1.f - progress;
            const sf::Uint8 alpha = static_cast<sf::Uint8>(255.f * (1.f - progress));
            animation.ball.drawAnimated(window, position, scale, alpha);
        }
        for (size_t i = 0; i < balls.size(); ++i) balls[i].draw(window);
        const bool showingPlacementRing =
            mode && mode->hasBallInHand() && ballInHandPositionInitialized;
        if (showingPlacementRing && !balls[0].isPocketed())
        {
            const float ringRadius = balls[0].getRadius() + 3.f;
            sf::CircleShape ring(ringRadius);
            ring.setOrigin(ringRadius, ringRadius);
            ring.setPosition(balls[0].getPosition());
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineThickness(1.f);
            const bool invalidDrag =
                cueBallPlacementState == CueBallPlacementState::Dragging &&
                !isValidCuePosition(balls[0].getPosition());
            ring.setOutlineColor(invalidDrag
                ? sf::Color(240, 65, 55, 190)
                : sf::Color(255, 255, 255, 105));
            window.draw(ring);
        }
        if (showPocketDebug) {
            for (int i = 0; i < table.getPocketCount(); ++i) {
                const Pocket& pocket = table.getPocket(i);
                sf::CircleShape capture(pocket.getRadius());
                capture.setOrigin(pocket.getRadius(), pocket.getRadius());
                capture.setPosition(pocket.getPosition());
                capture.setFillColor(sf::Color(30, 210, 235, 35));
                capture.setOutlineThickness(1.5f);
                capture.setOutlineColor(sf::Color(80, 235, 255, 220));
                window.draw(capture);
            }
        }
        if (!ui.isNoticeActive() &&
            cueBallPlacementState != CueBallPlacementState::Dragging &&
            physics.allBallsStopped(balls) && !cueBallMoving() &&
            !balls[0].isPocketed() && pocketAnimations.empty() &&
            (!versus || (!versus->isGameOver() &&
                         !versus->hasShotInProgress()))) {
            aim.draw(window);               // di atas bola agar arah bola target terlihat
            cue.draw(window, balls[0]);
        }
    }
    ui.drawNotice(window);
    window.display();
}
