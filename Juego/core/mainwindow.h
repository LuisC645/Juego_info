#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <vector>

#include "gamestate.h"
#include "gamelevel1.h"
#include "uimanager.h"
#include "audiomanager.h"
#include "../visuals/charactersprite.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    GameLevel1* gameLevel1;
    UIManager* ui;
    AudioManager* audio;

    QGraphicsScene* scene;

    Difficulty selectedDifficulty = Difficulty::EASY;

    // Sprites de personajes
    CharacterSprite* sowerSprite;
    CharacterSprite* commanderSprite;

    // Sprites de proyectiles
    QPixmap pixBanana;
    QPixmap pixBananaLeft;
    QPixmap pixCopperBall;
    std::vector<QGraphicsPixmapItem*> visualProjectiles;

    // Actualiza sprites de personajes
    void updateCharacterVisuals();

    // Sincroniza sprites de proyectiles
    void updateProjectileVisuals();

    // Muestra u oculta el nivel 1
    void setLevel1Visible(bool visible);

    // Inicia partida
    void startLevel1();

    // Vuelve al menu
    void goToMenu();

protected:
    virtual void keyPressEvent(QKeyEvent *event) override;
    virtual void keyReleaseEvent(QKeyEvent *event) override;

private slots:

    // Actualiza bucle principal
    void updateGameLoop();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
