#ifndef CHARACTER_H
#define CHARACTER_H

#include "entity.h"

class Character : public Entity
{
public:
    // Inicializa personaje
    Character();

    // Aplica daño
    void takeDamage(unsigned char amount);

    // Getters
    unsigned char getHealth() const { return health; }
    unsigned char getMaxHealth() const;

    bool getIsFacingRight() const { return isFacingRight; }
    bool getIsGrounded() const { return isGrounded; }
    bool getIsInvincible() const { return invincibilityTimer > 0.0f; }
    bool getIsMoving() const { return velocity.x() != 0.0f; }

protected:
    // Restaura salud y posicion
    void resetCharacter(float startX);

    // Aplica gravedad, piso y limites
    void applyPhysics(float dt);

protected:
    unsigned char health;

    bool isFacingRight;
    bool isGrounded;

    // Invencibilidad
    float invincibilityTimer;
    float invincibilityDuration;
};

#endif // CHARACTER_H
