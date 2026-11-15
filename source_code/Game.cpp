#include "Game.h"
#include "Layout.h"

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
      cueBallRespawnPending(false) {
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
    Ball::setFont(&ui.getFont());   // harus dipanggil sebelum bola dibuat (untuk nomor bola)
    startMatch();
}

void Game::startMatch() {
    table.rackBalls(balls, BALL_RADIUS);
    cue.cancelPull();
    physics.resetPocketedBalls();
    pocketAnimationStarted.assign(balls.size(), false);
    pocketAnimations.clear();
    cueBallRespawnPending = false;
}

bool Game::cueBallMoving() const {
    return balls[0].isMoving();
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
        // TODO: SoundManager - mainkan suara saat animasi bola masuk dimulai.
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
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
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
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                if (cue.isPulling()) cue.cancelPull();
                else if (state == GameState::Menu) window.close();
                else state = GameState::Menu;
            }
            if (event.key.code == sf::Keyboard::R && state != GameState::Menu) {
                startMatch();
            }
            if (event.key.code == sf::Keyboard::F1 && state != GameState::Menu) {
                showPocketDebug = !showPocketDebug;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mouse = window.mapPixelToCoords(
                sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            if (state == GameState::Menu) {
                MenuAction action = ui.menuClick(mouse);
                if (action == MenuAction::StartVersus) { startMatch(); state = GameState::Versus; }
                else if (action == MenuAction::StartPractice) { startMatch(); state = GameState::Practice; }
                else if (action == MenuAction::Exit) window.close();
            } else if (physics.allBallsStopped(balls) && !cueBallMoving() &&
                       !balls[0].isPocketed()) {
                cue.setAngle(mouse, balls[0].getPosition());
                cue.beginPull(mouse);
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Right && cue.isPulling()) {
            cue.cancelPull();
        }

        if (event.type == sf::Event::MouseButtonReleased &&
            event.mouseButton.button == sf::Mouse::Left && cue.isPulling()) {
            if (state != GameState::Menu && physics.allBallsStopped(balls)) {
                sf::Vector2f mouse = window.mapPixelToCoords(
                    sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                cue.updatePull(mouse);
                if (cue.getPower() > Cue::minShotPower()) cue.shoot(balls[0]);
                else cue.cancelPull();
            } else {
                cue.cancelPull();
            }
        }
    }
}

void Game::update(float dt) {
    if (state == GameState::Menu) return;

    physics.update(balls, table, dt);
    startPocketAnimations();
    updatePocketAnimations(dt);

    if (cueBallRespawnPending && !hasPocketAnimation(0) &&
        physics.allBallsStopped(balls)) {
        balls[0].setPosition(table.getHeadSpot());
        balls[0].setVelocity(sf::Vector2f(0.f, 0.f));
        balls[0].setPocketed(false);
        cueBallRespawnPending = false;
        pocketAnimationStarted[0] = false;
        // TODO: mode 1v1 akan menetapkan foul dan ball in hand untuk cue ball masuk.
    }

    if (cue.isPulling() && physics.allBallsStopped(balls)) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        cue.updatePull(mouse);
    } else if (cue.isPulling()) {
        cue.cancelPull();
    } else if (physics.allBallsStopped(balls) && !cueBallMoving() &&
               !balls[0].isPocketed()) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        cue.setAngle(mouse, balls[0].getPosition());
        aim.calculate(balls[0], balls, cue.getAngle());
    }
}

void Game::render() {
    window.clear();
    if (state == GameState::Menu) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        ui.drawMenu(window, mouse);
    } else {
        ui.drawPlayBackground(window, state == GameState::Versus);
        ui.drawPowerBar(window, cue.getPower(), 0, cue.isPulling());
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
        if (physics.allBallsStopped(balls) && !cueBallMoving()) {
            aim.draw(window);               // di atas bola agar arah bola target terlihat
            cue.draw(window, balls[0]);
        }
    }
    window.display();
}
