#include "uimanager.h"
#include "../entities/sower.h"
#include "../entities/commander.h"

#include <QFont>
#include <QPen>
#include <QBrush>

namespace
{
constexpr float SCENE_WIDTH = 1280.0f;
constexpr float BAR_WIDTH = 400.0f;
constexpr float BAR_HEIGHT = 22.0f;
constexpr float BAR_Y = 30.0f;
}

// Inicializa menu, mensajes y HUD
UIManager::UIManager(QGraphicsScene* scene)
{
    this->scene = scene;

    overlay = scene->addRect(0, 0, SCENE_WIDTH, 600, Qt::NoPen, QBrush(QColor(0, 0, 0, 160)));
    overlay->setZValue(50);

    // Menu con logo
    menuBackground = scene->addPixmap(QPixmap(":/new/prefix1/resources/menu.png"));
    menuBackground->setZValue(55);

    menuDifficultyText = createText("", Qt::white, 26, 400);
    menuInfoText = createText("ENTER -> JUGAR   |   <- -> DIFICULTAD\n" "A / D: MOVER   W: SALTAR   FLECHAS <- ->: LANZAR BANANA   ESC: PAUSA", Qt::white, 16, 500);

    // Mensajes de estado
    pauseText = createText("PAUSA\n\n" "ESC -> CONTINUAR\n" "R -> REINICIAR\n" "M -> MENU", Qt::yellow, 30, 150);
    gameOverText = createText("GAME OVER\n\n" "R -> REINICIAR\n" "M -> MENU", Qt::red, 30, 150);
    levelCompleteText = createText("NIVEL COMPLETADO\n\n" "R -> REINTENTAR\n" "M -> MENU", Qt::green, 30, 150);

    // HUD
    sowerHealthBg = scene->addRect(40, BAR_Y, BAR_WIDTH, BAR_HEIGHT, QPen(Qt::white, 2), QBrush(QColor(60, 0, 0)));
    commanderHealthBg = scene->addRect(SCENE_WIDTH - 40 - BAR_WIDTH, BAR_Y, BAR_WIDTH, BAR_HEIGHT, QPen(Qt::white, 2), QBrush(QColor(60, 0, 0)));
    sowerHealthBg->setZValue(40);
    commanderHealthBg->setZValue(40);

    sowerHealthBar = scene->addRect(0, 0, 0, 0, Qt::NoPen, QBrush(QColor(80, 200, 80)));
    commanderHealthBar = scene->addRect(0, 0, 0, 0, Qt::NoPen, QBrush(QColor(220, 120, 40)));
    sowerHealthBar->setZValue(41);
    commanderHealthBar->setZValue(41);

    hideAll();
}

// Crea texto centrado
QGraphicsTextItem* UIManager::createText(const QString& text, const QColor& color, int size, float y)
{
    QFont font;
    font.setPointSize(size);
    font.setBold(true);

    QGraphicsTextItem* item = scene->addText(text, font);
    item->setDefaultTextColor(color);
    item->setPos((SCENE_WIDTH - item->boundingRect().width()) * 0.5f, y);
    item->setZValue(60);

    return item;
}

// Muestra un mensaje con overlay
void UIManager::showMessage(QGraphicsTextItem* message)
{
    overlay->setVisible(true);
    message->setVisible(true);
}

// Muestra menu principal
void UIManager::showMenu(Difficulty difficulty)
{
    menuDifficultyText->setPlainText(difficulty == Difficulty::EASY ? "<   FACIL   >" : "<  DIFICIL  >");
    menuDifficultyText->setX((SCENE_WIDTH - menuDifficultyText->boundingRect().width()) * 0.5f);

    menuBackground->setVisible(true);
    menuDifficultyText->setVisible(true);
    menuInfoText->setVisible(true);
}

// Actualiza barras de salud
void UIManager::updateHud(const Sower* player, const Commander* commander)
{
    const float sowerRatio = static_cast<float>(player->getHealth()) / player->getMaxHealth();
    const float commanderRatio = static_cast<float>(commander->getHealth()) / commander->getMaxHealth();

    sowerHealthBar->setRect(40, BAR_Y, BAR_WIDTH * sowerRatio, BAR_HEIGHT);
    commanderHealthBar->setRect(SCENE_WIDTH - 40 - BAR_WIDTH * commanderRatio, BAR_Y, BAR_WIDTH * commanderRatio, BAR_HEIGHT);
}

// Muestra u oculta HUD
void UIManager::setHudVisible(bool visible)
{
    sowerHealthBg->setVisible(visible);
    commanderHealthBg->setVisible(visible);
    sowerHealthBar->setVisible(visible);
    commanderHealthBar->setVisible(visible);
}

// Oculta menu y mensajes
void UIManager::hideAll()
{
    overlay->setVisible(false);
    menuBackground->setVisible(false);
    menuDifficultyText->setVisible(false);
    menuInfoText->setVisible(false);
    pauseText->setVisible(false);
    gameOverText->setVisible(false);
    levelCompleteText->setVisible(false);
}
