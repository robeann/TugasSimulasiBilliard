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
#include "SoundManager.h"
#include "GameMode.h"

class TwoPlayerMode;
struct TurnResult;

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

class Game {
public:
    Game();
    void run();

private:
    enum class CueBallPlacementState {
        Idle,
        Dragging
    };

    void handleEvents();
    void update(float dt);
    void render();

    void startMatch();
    void showFoulNotice(const TwoPlayerMode& versus, const TurnResult& result);
    bool cueBallMoving() const;
    bool isBallInHandReady() const;
    bool isCueBallHit(const sf::Vector2f& position) const;
    void beginCueBallDrag(const sf::Vector2f& mousePosition);
    void updateCueBallDrag(const sf::Vector2f& mousePosition);
    void endCueBallDrag(const sf::Vector2f& mousePosition);
    void cancelCueBallDrag();
    void prepareBallInHand();
    void resetBallInHandPlacement();
    sf::Vector2f findOpenCueBallPosition(const sf::Vector2f& origin) const;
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
    SoundManager sound;
    bool showPocketDebug;
    std::vector<bool> pocketAnimationStarted;
    std::vector<PocketAnimation> pocketAnimations;
    bool cueBallRespawnPending;
    CueBallPlacementState cueBallPlacementState;
    sf::Vector2f lastValidCueBallPosition;
    sf::Vector2f cueBallDragOffset;
    bool ballInHandPositionInitialized;
    size_t notifiedPocketedCount;
};

#endif
