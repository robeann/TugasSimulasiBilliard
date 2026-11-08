#include "Game.h"
#include <cmath>

namespace {
    const float BALL_RADIUS = 12.f;
}

Game::Game()
    : state(GameState::Menu),
      table(170.f, 110.f, 760.f, 380.f),
      aim(table.getBounds()) {
    sf::ContextSettings settings;
    settings.antialiasingLevel = 8;
    window.create(sf::VideoMode(1100, 650), "SimulasiBilliard",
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
    cue.setPower(30.f);
}

bool Game::cueBallMoving() const {
    return balls[0].isMoving();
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
                if (state == GameState::Menu) window.close();
                else state = GameState::Menu;
            }
            if (event.key.code == sf::Keyboard::R && state != GameState::Menu) {
                startMatch();
            }
        }

        if (state != GameState::Menu && event.type == sf::Event::MouseWheelScrolled) {
            cue.setPower(cue.getPower() + event.mouseWheelScroll.delta * 5.f);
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
            } else if (!cueBallMoving()) {
                cue.shoot(balls[0]);
            }
        }
    }
}

void Game::update(float dt) {
    if (state == GameState::Menu) return;

    updateSementara(dt);

    if (!cueBallMoving()) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        cue.setAngle(mouse, balls[0].getPosition());
        aim.calculate(balls[0], balls, cue.getAngle());
    }
}

// SEMENTARA (dari demo aset): hanya bola putih yang bergerak, tanpa tumbukan antar bola.
// Seluruh isi method ini akan digantikan oleh PhysicsEngine::update().
void Game::updateSementara(float dt) {
    Ball& putih = balls[0];
    putih.update(dt);

    sf::Vector2f v = putih.getVelocity();
    v *= std::pow(0.35f, dt);                           // gesekan
    sf::Vector2f p = putih.getPosition();
    sf::FloatRect b = table.getBounds();
    const float R = BALL_RADIUS;
    if (p.x < b.left + R)           { p.x = b.left + R;           v.x = -v.x; }
    if (p.x > b.left + b.width - R) { p.x = b.left + b.width - R; v.x = -v.x; }
    if (p.y < b.top + R)            { p.y = b.top + R;            v.y = -v.y; }
    if (p.y > b.top + b.height - R) { p.y = b.top + b.height - R; v.y = -v.y; }
    if (std::sqrt(v.x * v.x + v.y * v.y) < 6.f) v = sf::Vector2f(0.f, 0.f);
    putih.setPosition(p);
    putih.setVelocity(v);

    for (int i = 0; i < table.getPocketCount(); ++i) {
        if (table.getPocket(i).isBallInside(putih)) {
            putih.setPosition(table.getHeadSpot());
            putih.setVelocity(sf::Vector2f(0.f, 0.f));
        }
    }
}

void Game::render() {
    window.clear();
    if (state == GameState::Menu) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        ui.drawMenu(window, mouse);
    } else {
        ui.drawPlayBackground(window, state == GameState::Versus);
        table.draw(window);
        for (size_t i = 0; i < balls.size(); ++i) balls[i].draw(window);
        if (!cueBallMoving()) {
            aim.draw(window);               // di atas bola agar arah bola target terlihat
            cue.draw(window, balls[0]);
        }
    }
    window.display();
}
