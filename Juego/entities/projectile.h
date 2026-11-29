#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "entity.h"
#include <QString>

class Projectile : public Entity
{
public:
    // Inicializa proyectil
    Projectile(QString type, QVector2D position, QVector2D velocity);

    // Actualiza trayectoria
    void update(float dt) override;

    // Marca impacto y se desactiva
    void onCollision();

    QString getType() const { return type; }
    bool getHasHit() const { return hasHit; }

private:
    QString type;
    bool hasHit;
};

#endif // PROJECTILE_H
