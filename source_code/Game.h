#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Types.h"
#include "UIManager.h"
#include "Table.h"
#include "Ball.h"
#include "Cue.h"
#include "AimGuide.h"

// Komponen utama: menjalankan game loop, mengelola jendela dan perpindahan layar,
// serta menghubungkan komponen lain (komposisi: 1 Table, 16 Ball, 1 Cue, 1 AimGuide).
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
    void updateSementara(float dt);     // SEMENTARA: gerak bola putih saja, nanti diganti PhysicsEngine

    sf::RenderWindow window;
    GameState state;
    UIManager ui;
    Table table;
    std::vector<Ball> balls;            // balls[0] = putih, balls[n] = bola bernomor n
    Cue cue;
    AimGuide aim;
};

#endif
