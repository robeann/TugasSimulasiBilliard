#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "Types.h"
#include "UIManager.h"
#include "Table.h"
#include "Ball.h"
#include "Cue.h"
#include "AimGuide.h"
#include "PhysicsEngine.h"
#include "GameMode.h"

struct PocketAnimation {
    Ball ball;
    sf::Vector2f startPosition;
    sf::Vector2f pocketPosition;
    float elapsed;
    float duration;

    PocketAnimation(const Ball& capturedBall, const sf::Vector2f& center, float animationDuration)
        : ball(capturedBall), startPosition(capturedBall.getPosition()),
          pocketPosition(center), elapsed(0.f), duration(animationDuration)
    {
        ball.setPocketed(false);
        ball.setVelocity(sf::Vector2f(0.f, 0.f));
    }
};

// Komponen utama: menjalankan game loop, mengelola jendela dan perpindahan layar,
// serta menghubungkan komponen lain (komposisi: 1 Table, 16 Ball, 1 Cue, 1 AimGuide, 1 PhysicsEngine).
class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void update(float dt);
    void render();

    void startMatch();                  // susun ulang bola (F-01)
    bool cueBallMoving() const;
    sf::Vector2f findOpenCueBallPosition() const;
    bool isValidCuePosition(const sf::Vector2f& position) const;
    void startPocketAnimations();
    void updatePocketAnimations(float dt);
    bool hasPocketAnimation(int ballNumber) const;

    sf::RenderWindow window;
    GameState state;
    UIManager ui;
    // Polimorfisme: Game dapat menjalankan aturan PracticeMode atau TwoPlayerMode.
    std::unique_ptr<GameMode> mode;
    Table table;
    std::vector<Ball> balls;            // balls[0] = putih, balls[n] = bola bernomor n
    Cue cue;
    AimGuide aim;
    PhysicsEngine physics;
    bool showPocketDebug;
    std::vector<bool> pocketAnimationStarted;
    std::vector<PocketAnimation> pocketAnimations;
    bool cueBallRespawnPending;
    size_t notifiedPocketedCount;
    // Titik awal putih disimpan agar Practice dapat mengembalikannya setelah scratch.
    sf::Vector2f practiceCueStartPosition;
};

#endif
