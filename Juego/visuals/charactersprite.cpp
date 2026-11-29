#include "charactersprite.h"
#include "../entities/entity.h"

#include <stdexcept>

// Carga un sprite por accion y su version espejo
CharacterSprite::CharacterSprite(QGraphicsScene* scene, const QString& name, const std::vector<QString>& actions, float zValue)
{
    actionNames = actions;

    for(const QString& action : actions)
    {
        pixRight.push_back(QPixmap(":/new/prefix1/resources/" + name + "_" + action + ".png"));
        pixLeft.push_back(QPixmap(":/new/prefix1/resources/" + name + "_" + action + "_left.png"));

        if(pixRight.back().isNull() || pixLeft.back().isNull())
        {
            throw std::runtime_error(("error cargando " + name + "_" + action).toStdString());
        }
    }

    sprite = scene->addPixmap(pixRight[0]);
    sprite->setZValue(zValue);
    sprite->setVisible(false);
}

// Muestra la accion alineada con la hitbox
void CharacterSprite::update(const Entity* e, const QString& action, bool facingRight)
{
    for(size_t i = 0; i < actionNames.size(); i++)
    {
        if(actionNames[i] == action){ sprite->setPixmap(facingRight ? pixRight[i] : pixLeft[i]); }
    }

    // Base del sprite sobre la base de la hitbox
    const float centerX = e->getPosition().x() + e->getWidth() * 0.5f;
    const float bottomY = e->getPosition().y() + e->getHeight();

    sprite->setPos(centerX - sprite->pixmap().width() * 0.5f, bottomY - sprite->pixmap().height());
    sprite->setVisible(e->isActive());
}
