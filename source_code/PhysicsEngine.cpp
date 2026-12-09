#include "PhysicsEngine.h"
#include "SoundManager.h"
#include <algorithm>
#include <cmath>

namespace {
    float impactVolume(float speed)
    {
        const float volume = speed / PhysicsConfig::LOUD_IMPACT_SPEED;
        return volume > 1.f ? 1.f : volume;
    }
}

PhysicsEngine::PhysicsEngine(float friction,
                             float ballRestitution,
                             float stopThreshold,
                             int subSteps,
                             float wallRestitution)
    : friction_(friction), restitution_(ballRestitution),
      wallRestitution_(wallRestitution), stopThreshold_(stopThreshold),
      subSteps_(subSteps > 0 ? subSteps : 1), firstCueBallCollisionNumber_(-1),
      soundManager_(nullptr)
{
}

void PhysicsEngine::update(std::vector<Ball>& balls, const Table& table, float dt)
{
    if (balls.empty()) return;

    if (dt <= 0.f) return;

    float maxSpeed = 0.f;
    for (size_t i = 0; i < balls.size(); ++i)
    {
        if (balls[i].isPocketed()) continue;
        const sf::Vector2f velocity = balls[i].getVelocity();
        const float speed = std::sqrt(velocity.x * velocity.x +
                                      velocity.y * velocity.y);
        if (speed > maxSpeed) maxSpeed = speed;
    }

    int stepCount = subSteps_;
    const int timeSteps = static_cast<int>(
        std::ceil(dt / PhysicsConfig::MAX_SUBSTEP_TIME));
    const int distanceSteps = static_cast<int>(
        std::ceil(maxSpeed * dt / PhysicsConfig::MAX_SUBSTEP_DISTANCE));
    if (timeSteps > stepCount) stepCount = timeSteps;
    if (distanceSteps > stepCount) stepCount = distanceSteps;
    const float subDt = dt / static_cast<float>(stepCount);

    for (int step = 0; step < stepCount; ++step)
    {
        for (size_t i = 0; i < balls.size(); ++i)
        {
            if (!balls[i].isPocketed()) updateSingleBall(balls[i], subDt);
        }

        capturePocketedBalls(balls, table);
        resolveBallCollisions(balls);
        capturePocketedBalls(balls, table);

        for (size_t i = 0; i < balls.size(); ++i)
        {
            if (!balls[i].isPocketed()) resolveWallCollisions(balls[i], table);
        }
    }
}

void PhysicsEngine::capturePocketedBalls(std::vector<Ball>& balls, const Table& table)
{
    for (size_t i = 0; i < balls.size(); ++i)
    {
        Ball& ball = balls[i];
        if (ball.isPocketed()) continue;

        for (int pocketIndex = 0; pocketIndex < table.getPocketCount(); ++pocketIndex)
        {
            if (!table.getPocket(pocketIndex).isBallInside(ball)) continue;

            ball.setPocketed(true);
            ball.setVelocity(sf::Vector2f(0.f, 0.f));
            pocketedBallNumbers_.push_back(ball.getNumber());
            if (soundManager_)
                soundManager_->play(SoundEffect::Pocket,
                                    PhysicsConfig::POCKET_SOUND_VOLUME);
            break;
        }
    }
}

bool PhysicsEngine::allBallsStopped(const std::vector<Ball>& balls) const
{
    for (size_t i = 0; i < balls.size(); ++i)
    {
        if (balls[i].isPocketed()) continue;
        const sf::Vector2f v = balls[i].getVelocity();
        const float speed = std::sqrt(v.x * v.x + v.y * v.y);
        if (speed > stopThreshold_) return false;
    }
    return true;
}

void PhysicsEngine::updateSingleBall(Ball& ball, float dt) const
{
    if (ball.isPocketed()) return;

    sf::Vector2f velocity = ball.getVelocity();
    const float speed = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
    if (speed > 0.f)
    {
        const float damped = speed * std::exp(-friction_ * dt);
        if (damped < stopThreshold_)
        {
            velocity = sf::Vector2f(0.f, 0.f);
        }
        else
        {
            const float scale = damped / speed;
            velocity.x *= scale;
            velocity.y *= scale;
        }
        ball.setVelocity(velocity);
    }

    if (ball.getVelocity().x == 0.f && ball.getVelocity().y == 0.f) return;
    ball.update(dt);
}

bool PhysicsEngine::isPocketMouth(const Ball& ball, const Table& table, int side) const
{
    const sf::FloatRect bounds = table.getBounds();
    const sf::Vector2f position = ball.getPosition();
    const float ballRadius = ball.getRadius();

    for (int i = 0; i < table.getPocketCount(); ++i)
    {
        const Pocket& pocket = table.getPocket(i);
        const sf::Vector2f center = pocket.getPosition();
        const sf::Vector2f toPocket = center - position;
        const sf::Vector2f velocity = ball.getVelocity();
        if (toPocket.x * velocity.x + toPocket.y * velocity.y <= 0.f) continue;

        float mouthWidth = pocket.getRadius() + ballRadius;
        if ((side == 2 || side == 3) &&
            std::abs(center.x - (bounds.left + bounds.width / 2.f)) <= 1.f)
            mouthWidth = pocket.getRadius();

        if (side == 0 && std::abs(center.x - bounds.left) <= pocket.getRadius() &&
            std::abs(position.y - center.y) <= mouthWidth) return true;
        if (side == 1 && std::abs(center.x - (bounds.left + bounds.width)) <= pocket.getRadius() &&
            std::abs(position.y - center.y) <= mouthWidth) return true;
        if (side == 2 && std::abs(center.y - bounds.top) <= pocket.getRadius() &&
            std::abs(position.x - center.x) <= mouthWidth) return true;
        if (side == 3 && std::abs(center.y - (bounds.top + bounds.height)) <= pocket.getRadius() &&
            std::abs(position.x - center.x) <= mouthWidth) return true;
    }
    return false;
}

void PhysicsEngine::resolveWallCollisions(Ball& ball, const Table& table) const
{
    if (ball.isPocketed()) return;

    const sf::FloatRect bounds = table.getBounds();
    const float radius = ball.getRadius();
    sf::Vector2f position = ball.getPosition();
    sf::Vector2f velocity = ball.getVelocity();
    float wallImpactSpeed = 0.f;

    if (position.x - radius < bounds.left && !isPocketMouth(ball, table, 0))
    {
        position.x = bounds.left + radius;
        if (velocity.x < 0.f) {
            wallImpactSpeed = std::max(wallImpactSpeed, -velocity.x);
            velocity.x = -velocity.x * wallRestitution_;
        }
    }
    else if (position.x + radius > bounds.left + bounds.width && !isPocketMouth(ball, table, 1))
    {
        position.x = bounds.left + bounds.width - radius;
        if (velocity.x > 0.f) {
            wallImpactSpeed = std::max(wallImpactSpeed, velocity.x);
            velocity.x = -velocity.x * wallRestitution_;
        }
    }

    if (position.y - radius < bounds.top && !isPocketMouth(ball, table, 2))
    {
        position.y = bounds.top + radius;
        if (velocity.y < 0.f) {
            wallImpactSpeed = std::max(wallImpactSpeed, -velocity.y);
            velocity.y = -velocity.y * wallRestitution_;
        }
    }
    else if (position.y + radius > bounds.top + bounds.height && !isPocketMouth(ball, table, 3))
    {
        position.y = bounds.top + bounds.height - radius;
        if (velocity.y > 0.f) {
            wallImpactSpeed = std::max(wallImpactSpeed, velocity.y);
            velocity.y = -velocity.y * wallRestitution_;
        }
    }

    ball.setPosition(position);
    ball.setVelocity(velocity);

    if (soundManager_ && wallImpactSpeed > PhysicsConfig::MIN_AUDIBLE_SPEED)
        soundManager_->play(SoundEffect::CushionHit,
                            impactVolume(wallImpactSpeed) *
                                PhysicsConfig::CUSHION_SOUND_VOLUME);
}

void PhysicsEngine::resolveBallCollisions(std::vector<Ball>& balls)
{
    for (size_t i = 0; i < balls.size(); ++i)
    {
        Ball& a = balls[i];
        if (a.isPocketed()) continue;

        for (size_t j = i + 1; j < balls.size(); ++j)
        {
            Ball& b = balls[j];
            if (b.isPocketed()) continue;

            const sf::Vector2f delta = b.getPosition() - a.getPosition();
            const float totalRadius = a.getRadius() + b.getRadius();
            const float distanceSq = delta.x * delta.x + delta.y * delta.y;
            if (distanceSq >= totalRadius * totalRadius) continue;

            // Simpan hanya tumbukan pertama yang melibatkan cue agar foul dinilai dari kontak awal.
            if (firstCueBallCollisionNumber_ < 0)
            {
                if (a.getNumber() == 0 && b.getNumber() != 0)
                    firstCueBallCollisionNumber_ = b.getNumber();
                else if (b.getNumber() == 0 && a.getNumber() != 0)
                    firstCueBallCollisionNumber_ = a.getNumber();
            }

            float distance = std::sqrt(distanceSq);
            sf::Vector2f normal(0.f, 0.f);
            if (distance > 0.0001f)
            {
                normal.x = delta.x / distance;
                normal.y = delta.y / distance;
            }
            else
            {
                normal.x = 1.f;
                normal.y = 0.f;
                distance = 1.f;
            }

            const float overlap = totalRadius - distance;
            sf::Vector2f aPos = a.getPosition();
            sf::Vector2f bPos = b.getPosition();
            aPos -= normal * (overlap * 0.5f);
            bPos += normal * (overlap * 0.5f);
            a.setPosition(aPos);
            b.setPosition(bPos);

            const sf::Vector2f va = a.getVelocity();
            const sf::Vector2f vb = b.getVelocity();
            const float vn = (va.x - vb.x) * normal.x + (va.y - vb.y) * normal.y;
            if (vn <= 0.f) continue;

            if (soundManager_ && vn > PhysicsConfig::MIN_AUDIBLE_SPEED)
                soundManager_->play(SoundEffect::BallCollision, impactVolume(vn));

            const float impulse = (1.f + restitution_) * vn / 2.f;
            sf::Vector2f newVa = va - normal * impulse;
            sf::Vector2f newVb = vb + normal * impulse;
            a.setVelocity(newVa);
            b.setVelocity(newVb);
        }
    }
}
