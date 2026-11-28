#ifndef SOWER_H
#define SOWER_H

#include "character.h"

class Sower : public Character
{
public:
    // Inicializa sembrador
    Sower();

    // Actualiza fisica y ataque
    void update(float dt) override;

    // Movimiento por input
    void moveLeft() { moveDirection = -1.0f; isFacingRight = false; }
    void moveRight() { moveDirection = 1.0f; isFacingRight = true; }
    void stopLeft() { if (moveDirection < 0.0f){ moveDirection = 0.0f; } }
    void stopRight() { if (moveDirection > 0.0f){ moveDirection = 0.0f; } }

    // Realiza salto parabolico
    void jump();

    // Lanza banana hacia un lado
    void attack(bool toRight);

    // Reinicia estadisticas
    void reset();

    // Evento de ataque para el nivel
    bool consumeAttack();

    bool getIsAttacking() const { return attackPoseTimer > 0.0f; }

private:
    float moveDirection;

    // Ataque
    float attackCooldownTimer;
    float attackPoseTimer;
    bool attackRequested;
};

#endif // SOWER_H
