#ifndef PHYSICS_CONFIG_H
#define PHYSICS_CONFIG_H

namespace PhysicsConfig {
    const float FRICTION = 0.65f;                   // lower values keep balls rolling longer
    const float BALL_RESTITUTION = 0.985f;          // energy retained in ball collisions
    const float WALL_RESTITUTION = 0.985f;          // energy retained at cushions
    const float STOP_SPEED = 1.2f;                  // speeds below this are snapped to rest
    const int MIN_SUBSTEPS = 8;                     // baseline collision checks per update
    const float MAX_SUBSTEP_TIME = 1.f / 30.f;      // limits time advanced in one substep
    const float MAX_SUBSTEP_DISTANCE = 6.f;         // limits travel per substep at high speed
    const float MAX_CUE_SPEED = 2000.f;             // cue-ball speed at full power, px/s
    const float LOUD_IMPACT_SPEED = 1200.f;         // impact speed that reaches full volume
    const float MIN_AUDIBLE_SPEED = 25.f;           // suppresses very soft collision sounds
    const float CUSHION_SOUND_VOLUME = 0.8f;
    const float POCKET_SOUND_VOLUME = 0.9f;
}

#endif
