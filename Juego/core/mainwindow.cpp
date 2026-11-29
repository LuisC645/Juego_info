#include "mainwindow.h"
#include <QDebug>
#include <QKeyEvent>
#include <stdexcept>

namespace
{
constexpr float SCENE_WIDTH = 1280.0f;
constexpr float SCENE_HEIGHT = 600.0f;
}

// Inicializa ventana y recursos
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    try
    {
        // Assets fondo y proyectiles
        QPixmap pixBackground(":/new/prefix1/resources/background.png");
        pixBanana = QPixmap(":/new/prefix1/resources/banana.png");
        pixBananaLeft = QPixmap(":/new/prefix1/resources/banana_left.png");
        pixCopperBall = QPixmap(":/new/prefix1/resources/copper_ball.png");

        if(pixBackground.isNull() || pixBanana.isNull() || pixBananaLeft.isNull() || pixCopperBall.isNull())
        {
            throw std::runtime_error("error cargando fondo o proyectiles");
        }

        // Inicializa backend
        gameLevel1 = new GameLevel1();

        // Configura escena
        scene = new QGraphicsScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT, this);
        scene->addPixmap(pixBackground)->setZValue(-10);

        // Sprites de personajes (uno por accion)
        sowerSprite = new CharacterSprite(scene, "sower", {"idle", "run", "jump", "attack"}, 10);
        commanderSprite = new CharacterSprite(scene, "commander", {"idle", "attack"}, 9);

        // Configura vista
        QGraphicsView* view = new QGraphicsView(scene, this);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        view->setFocusPolicy(Qt::NoFocus);

        setCentralWidget(view);
        setFixedSize(SCENE_WIDTH, SCENE_HEIGHT);
        setWindowTitle("El Sembrador");

        // Inicializa UI y audio
        ui = new UIManager(scene);
        setLevel1Visible(false);

        audio = new AudioManager();
        audio->playMenuMusic();

        // Inicia bucle
        QTimer* timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &MainWindow::updateGameLoop);
        timer->start(16);
    }
    catch(const std::exception& e)
    {
        qDebug() << "EXCEPCION:" << e.what();
    }
}

MainWindow::~MainWindow()
{
    delete gameLevel1;
    delete sowerSprite;
    delete commanderSprite;
    delete ui;
    delete audio;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    GameStatus currentStatus = gameLevel1->getStatus();

    // MENU
    if(currentStatus == GameStatus::MENU)
    {
        if(event->key() == Qt::Key_Left || event->key() == Qt::Key_Right)
        {
            selectedDifficulty = (selectedDifficulty == Difficulty::EASY) ? Difficulty::HARD : Difficulty::EASY;
        }
        else if(event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
        {
            gameLevel1->setDifficulty(selectedDifficulty);
            startLevel1();
        }
        return;
    }

    // PAUSA
    if(currentStatus == GameStatus::PLAYING && event->key() == Qt::Key_Escape)
    {
        gameLevel1->setStatus(GameStatus::PAUSED);
        return;
    }
    if(currentStatus == GameStatus::PAUSED && event->key() == Qt::Key_Escape)
    {
        gameLevel1->setStatus(GameStatus::PLAYING);
        ui->hideAll();
        return;
    }

    // PAUSA / GAME OVER / WIN
    if(currentStatus != GameStatus::PLAYING)
    {
        if(event->key() == Qt::Key_R){ startLevel1(); }
        else if(event->key() == Qt::Key_M){ goToMenu(); }
        return;
    }

    // NIVEL 1
    Sower* player = gameLevel1->getPlayer();
    if(event->key() == Qt::Key_A){ player->moveLeft(); }
    else if(event->key() == Qt::Key_D){ player->moveRight(); }
    else if(event->key() == Qt::Key_W){ player->jump(); }
    else if(event->key() == Qt::Key_Right){ player->attack(true); }
    else if(event->key() == Qt::Key_Left){ player->attack(false); }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    if(event->isAutoRepeat()){ return; }

    if(event->key() == Qt::Key_A){ gameLevel1->getPlayer()->stopLeft(); }
    if(event->key() == Qt::Key_D){ gameLevel1->getPlayer()->stopRight(); }
}

void MainWindow::updateGameLoop()
{
    // MENU
    if(gameLevel1->getStatus() == GameStatus::MENU)
    {
        ui->showMenu(selectedDifficulty);
        return;
    }

    // NIVEL 1
    gameLevel1->update(0.016f);

    // Sonidos
    if(gameLevel1->consumeHit()){ audio->playHitSound(); }
    if(gameLevel1->consumeThrow()){ audio->playThrowSound(); }

    updateCharacterVisuals();
    updateProjectileVisuals();
    ui->updateHud(gameLevel1->getPlayer(), gameLevel1->getCommander());

    GameStatus currentStatus = gameLevel1->getStatus();

    if(currentStatus == GameStatus::PAUSED){ ui->showPause(); }
    else if(currentStatus == GameStatus::GAME_OVER){ ui->showGameOver(); }
    else if(currentStatus == GameStatus::LEVEL_COMPLETE){ ui->showLevelComplete(); }
}

// Actualiza sprites de personajes
void MainWindow::updateCharacterVisuals()
{
    // Sembrador: sprite segun accion
    const Sower* p = gameLevel1->getPlayer();
    QString sowerAction = "idle";

    if(p->getIsAttacking()){ sowerAction = "attack"; }
    else if(!p->getIsGrounded()){ sowerAction = "jump"; }
    else if(p->getIsMoving()){ sowerAction = "run"; }

    sowerSprite->update(p, sowerAction, p->getIsFacingRight());

    // Efecto invencibilidad (parpadeo)
    static unsigned int frameCounter = 0;
    frameCounter++;
    sowerSprite->setOpacity(p->getIsInvincible() && (frameCounter / 4) % 2 == 0 ? 0.3f : 1.0f);

    // Comandante: idle o ataque
    const Commander* c = gameLevel1->getCommander();
    commanderSprite->update(c, c->getIsAttacking() ? "attack" : "idle", c->getIsFacingRight());
}

// Sincroniza sprites de proyectiles
void MainWindow::updateProjectileVisuals()
{
    const auto& projectiles = gameLevel1->getProjectiles();

    // Ajusta cantidad de sprites
    while(visualProjectiles.size() < projectiles.size())
    {
        visualProjectiles.push_back(scene->addPixmap(QPixmap()));
        visualProjectiles.back()->setZValue(15);
    }
    while(visualProjectiles.size() > projectiles.size())
    {
        delete visualProjectiles.back();
        visualProjectiles.pop_back();
    }

    for(size_t i = 0; i < projectiles.size(); i++)
    {
        const Projectile* p = projectiles[i];
        QGraphicsPixmapItem* sprite = visualProjectiles[i];

        if(p->getType() != "banana"){ sprite->setPixmap(pixCopperBall); }
        else { sprite->setPixmap(p->getVelocity().x() >= 0.0f ? pixBanana : pixBananaLeft); }

        // Centra sprite en la hitbox
        sprite->setPos(p->getPosition().x() + (p->getWidth() - sprite->pixmap().width()) * 0.5f, p->getPosition().y() + (p->getHeight() - sprite->pixmap().height()) * 0.5f);
        sprite->setVisible(p->isActive());
    }
}

// Muestra u oculta el nivel 1
void MainWindow::setLevel1Visible(bool visible)
{
    sowerSprite->setVisible(visible);
    commanderSprite->setVisible(visible);
    ui->setHudVisible(visible);

    for(auto sprite : visualProjectiles){ delete sprite; }
    visualProjectiles.clear();
}

// Inicia partida
void MainWindow::startLevel1()
{
    gameLevel1->reset();
    gameLevel1->setStatus(GameStatus::PLAYING);

    setLevel1Visible(true);
    ui->hideAll();

    audio->playGameMusic();
}

// Vuelve al menu
void MainWindow::goToMenu()
{
    gameLevel1->reset();

    setLevel1Visible(false);
    ui->hideAll();

    audio->playMenuMusic();
}
