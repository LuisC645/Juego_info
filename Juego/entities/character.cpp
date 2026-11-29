#include "character.h"

namespace
{
constexpr float FLOOR_Y = 500.0f;
constexpr float ARENA_WIDTH = 1280.0f;
constexpr float GRAVITY = 1500.0f;
constexpr unsigned char MAX_HEALTH = 100;
}

// Inicializa personaje
Character::Character()
{
    invincibilityDuration = 0.0f;

    resetCharacter(0.0f);
}

// Aplica daño
void Character::takeDamage(unsigned char amount)
{
    if (getIsInvincible() || !active){ return; }

    if (amount >= health)
    {
        health = 0;
        active = false;
    }
    else
    {
        health -= amount;
    }

    invincibilityTimer = invincibilityDuration;
}

// Obtiene salud maxima
unsigned char Character::getMaxHealth() const
{
    return MAX_HEALTH;
}

// Restaura salud y posicion
void Character::resetCharacter(float startX)
{
    position = QVector2D(startX, FLOOR_Y - height);
    velocity = QVector2D(0.0f, 0.0f);

    health = MAX_HEALTH;
    isGrounded = true;
    invincibilityTimer = 0.0f;
    active = true;
}

// Aplica gravedad, piso y limites
void Character::applyPhysics(float dt)
{
    invincibilityTimer -= dt;

    // Movimiento parabolico en el aire
    if (!isGrounded){ velocity.setY(velocity.y() + GRAVITY * dt); }

    position += velocity * dt;

    // Piso
    if (position.y() + height >= FLOOR_Y)
    {
        position.setY(FLOOR_Y - height);
        velocity.setY(0.0f);
        isGrounded = true;
    }

    // Limites del area
    if (position.x() < 0.0f){ position.setX(0.0f); }
    if (position.x() + width > ARENA_WIDTH){ position.setX(ARENA_WIDTH - width); }
}
