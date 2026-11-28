#ifndef ENTITY_H
#define ENTITY_H

#include <QVector2D>

class Entity
{
protected:
    QVector2D position;
    QVector2D velocity;
    bool active = true;

    float width = 40.0f;
    float height = 40.0f;

public:
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;

    QVector2D getPosition() const { return position; }
    QVector2D getVelocity() const { return velocity; }
    bool isActive() const { return active; }

    float getWidth() const { return width; }
    float getHeight() const { return height; }
};

#endif // ENTITY_H
