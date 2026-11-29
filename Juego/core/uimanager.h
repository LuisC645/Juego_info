#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>

#include "gamestate.h"

class Sower;
class Commander;

class UIManager
{
private:

    QGraphicsScene* scene;

    // Menu
    QGraphicsRectItem* overlay;
    QGraphicsPixmapItem* menuBackground;
    QGraphicsTextItem* menuDifficultyText;
    QGraphicsTextItem* menuInfoText;

    // Mensajes de estado
    QGraphicsTextItem* pauseText;
    QGraphicsTextItem* gameOverText;
    QGraphicsTextItem* levelCompleteText;

    // HUD
    QGraphicsRectItem* sowerHealthBg;
    QGraphicsRectItem* commanderHealthBg;
    QGraphicsRectItem* sowerHealthBar;
    QGraphicsRectItem* commanderHealthBar;

    // Crea texto centrado
    QGraphicsTextItem* createText(const QString& text, const QColor& color, int size, float y);

    // Muestra un mensaje con overlay
    void showMessage(QGraphicsTextItem* message);

public:

    // Inicializa menu, mensajes y HUD
    UIManager(QGraphicsScene* scene);

    // Menu principal
    void showMenu(Difficulty difficulty);

    // Mensajes de estado
    void showPause() { showMessage(pauseText); }
    void showGameOver() { showMessage(gameOverText); }
    void showLevelComplete() { showMessage(levelCompleteText); }

    // Actualiza barras de salud
    void updateHud(const Sower* player, const Commander* commander);

    // Muestra u oculta HUD
    void setHudVisible(bool visible);

    // Oculta menu y mensajes
    void hideAll();
};

#endif // UIMANAGER_H
