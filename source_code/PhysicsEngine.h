#ifndef PHYSICS_ENGINE_H
#define PHYSICS_ENGINE_H

#include <vector>
#include <SFML/Graphics.hpp>
#include "Ball.h"
#include "Table.h"
#include "PhysicsConfig.h"

class SoundManager;

class PhysicsEngine {
public:
    PhysicsEngine(float friction = PhysicsConfig::FRICTION,
                  float ballRestitution = PhysicsConfig::BALL_RESTITUTION,
                  float stopThreshold = PhysicsConfig::STOP_SPEED,
                  int subSteps = PhysicsConfig::MIN_SUBSTEPS,
                  float wallRestitution = PhysicsConfig::WALL_RESTITUTION);

    void update(std::vector<Ball>& balls, const Table& table, float dt);
    bool allBallsStopped(const std::vector<Ball>& balls) const;
    const std::vector<int>& getPocketedBalls() const { return pocketedBallNumbers_; }
    void resetPocketedBalls() { pocketedBallNumbers_.clear(); }
    int getFirstCueBallCollisionNumber() const { return firstCueBallCollisionNumber_; }
    void resetShotEvents() { firstCueBallCollisionNumber_ = -1; }
    void setSoundManager(SoundManager* sound) { soundManager_ = sound; }

private:
    void updateSingleBall(Ball& ball, float dt) const;
    void capturePocketedBalls(std::vector<Ball>& balls, const Table& table);
    void resolveWallCollisions(Ball& ball, const Table& table) const;
    void resolveBallCollisions(std::vector<Ball>& balls);
    bool isPocketMouth(const Ball& ball, const Table& table, int side) const;

    float friction_;
    float restitution_;
    float wallRestitution_;
    float stopThreshold_;
    int   subSteps_;
    std::vector<int> pocketedBallNumbers_;
    int firstCueBallCollisionNumber_;
    SoundManager* soundManager_;
};

#endif
