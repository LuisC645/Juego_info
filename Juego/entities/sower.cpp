#include "sower.h"

namespace
{
constexpr float SOWER_WIDTH = 50.0f;
constexpr float SOWER_HEIGHT = 130.0f;
constexpr float START_X = 200.0f;

constexpr float MOVE_SPEED = 320.0f;
constexpr float JUMP_FORCE = -650.0f;
constexpr float INVINCIBILITY_DURATION = 0.6f;

constexpr float ATTACK_COOLDOWN = 0.4f;
constexpr float ATTACK_POSE_TIME = 0.25f;
}

// Inicializa sembrador
Sower::Sower()
{
    width = SOWER_WIDTH;
    height = SOWER_HEIGHT;
    invincibilityDuration = INVINCIBILITY_DURATION;

    reset();
}

// Actualiza fisica y ataque
void Sower::update(float dt)
{
    if (!active){ return; }

    attackCooldownTimer -= dt;
    attackPoseTimer -= dt;

    velocity.setX(moveDirection * MOVE_SPEED);
    applyPhysics(dt);
}

// Realiza salto parabolico
void Sower::jump()
{
    if (!isGrounded){ return; }

    velocity.setY(JUMP_FORCE);
    isGrounded = false;
}

// Lanza banana hacia un lado
void Sower::attack(bool toRight)
{
    isFacingRight = toRight;

    if (attackCooldownTimer > 0.0f){ return; }

    attackRequested = true;
    attackCooldownTimer = ATTACK_COOLDOWN;
    attackPoseTimer = ATTACK_POSE_TIME;
}

// Reinicia estadisticas
void Sower::reset()
{
    resetCharacter(START_X);

    moveDirection = 0.0f;
    isFacingRight = true;

    attackCooldownTimer = 0.0f;
    attackPoseTimer = 0.0f;
    attackRequested = false;
}

// Consume evento de ataque
bool Sower::consumeAttack()
{
    bool requested = attackRequested;
    attackRequested = false;
    return requested;
}
