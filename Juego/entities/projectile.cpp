#include "projectile.h"

namespace
{
constexpr float GRAVITY = 900.0f;
constexpr float FLOOR_Y = 500.0f;
constexpr float ARENA_WIDTH = 1280.0f;
constexpr float PROJECTILE_SIZE = 28.0f;
}

// Inicializa proyectil
Projectile::Projectile(QString type, QVector2D position, QVector2D velocity)
{
    this->type = type;
    this->position = position;
    this->velocity = velocity;

    width = PROJECTILE_SIZE;
    height = PROJECTILE_SIZE;
    hasHit = false;
}

// Actualiza trayectoria
void Projectile::update(float dt)
{
    if (!active){ return; }

    // Movimiento parabolico (la bola recta no cae)
    if (type != "copper_ball"){ velocity.setY(velocity.y() + GRAVITY * dt); }

    position += velocity * dt;

    // Sale del area de juego
    if (position.x() < -width || position.x() > ARENA_WIDTH || position.y() + height >= FLOOR_Y)
    {
        active = false;
    }
}

// Marca impacto y se desactiva
void Projectile::onCollision()
{
    hasHit = true;
    active = false;
}
