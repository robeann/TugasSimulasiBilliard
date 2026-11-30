#ifndef PHYSICS_ENGINE_H
#define PHYSICS_ENGINE_H

#include <vector>
#include <SFML/Graphics.hpp>
#include "Ball.h"
#include "Table.h"

class SoundManager;

namespace PhysicsConfig {
    const float DEFAULT_FRICTION = 0.65f;
    const float DEFAULT_RESTITUTION = 0.92f;
    const float DEFAULT_STOP_THRESHOLD = 4.0f;
    const int   DEFAULT_SUBSTEPS = 8;
    const float MAX_STEP_DT = 1.0f / 30.0f;
}

class PhysicsEngine {
public:
    PhysicsEngine(float friction = PhysicsConfig::DEFAULT_FRICTION,
                  float restitution = PhysicsConfig::DEFAULT_RESTITUTION,
                  float stopThreshold = PhysicsConfig::DEFAULT_STOP_THRESHOLD,
                  int subSteps = PhysicsConfig::DEFAULT_SUBSTEPS);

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
    float stopThreshold_;
    int   subSteps_;
    std::vector<int> pocketedBallNumbers_;
    int firstCueBallCollisionNumber_;
    SoundManager* soundManager_;
};

#endif
