#ifndef CHARACTERSPRITE_H
#define CHARACTERSPRITE_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QString>
#include <vector>

class Entity;

class CharacterSprite
{
public:
    // Carga un sprite por accion y su version espejo
    CharacterSprite(QGraphicsScene* scene, const QString& name, const std::vector<QString>& actions, float zValue);

    // Muestra la accion alineada con la hitbox
    void update(const Entity* e, const QString& action, bool facingRight);

    // Muestra u oculta
    void setVisible(bool visible) { sprite->setVisible(visible); }

    // Transparencia del sprite
    void setOpacity(float opacity) { sprite->setOpacity(opacity); }

private:
    QGraphicsPixmapItem* sprite;

    // Sprites por accion
    std::vector<QString> actionNames;
    std::vector<QPixmap> pixRight;
    std::vector<QPixmap> pixLeft;
};

#endif // CHARACTERSPRITE_H
