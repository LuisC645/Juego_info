#include "gamelevel1.h"

#include <cmath>

namespace
{
constexpr float BANANA_SPEED_X = 650.0f;
constexpr float BANANA_SPEED_Y = -260.0f;
constexpr unsigned char BANANA_DAMAGE = 5;

constexpr float COPPER_BALL_Y = 385.0f;
constexpr float MUZZLE_OFFSET = 110.0f;
constexpr float STRAIGHT_SPEED = 520.0f;
constexpr float ARC_TIME = 1.0f;
constexpr float GRAVITY = 900.0f;

constexpr unsigned char CONTACT_DAMAGE = 6;
}

// Inicializa nivel 1
GameLevel1::GameLevel1()
{
    setDifficulty(Difficulty::EASY);
    reset();
}

// Libera memoria del nivel
GameLevel1::~GameLevel1()
{
    clearProjectiles();
}

// Actualiza logica del nivel
void GameLevel1::update(float dt)
{
    if(status != GameStatus::PLAYING){ return; }

    commander.setTargetX(player.getPosition().x() + player.getWidth() * 0.5f);

    player.update(dt);
    commander.update(dt);

    spawnAttacks();

    for(Projectile* projectile : projectiles){ projectile->update(dt); }

    checkCollisions();
    removeInactiveProjectiles();

    // Verifica fin de partida
    if(!player.isActive()){ status = GameStatus::GAME_OVER; }
    else if(!commander.isActive()){ status = GameStatus::LEVEL_COMPLETE; }
}

// Reinicia partida
void GameLevel1::reset()
{
    clearProjectiles();

    player.reset();
    commander.reset();

    status = GameStatus::MENU;
    hitEvent = false;
    throwEvent = false;
}

// Lanza bananas y bolas de cobre
void GameLevel1::spawnAttacks()
{
    // Banana del sembrador
    if(player.consumeAttack())
    {
        const float direction = player.getIsFacingRight() ? 1.0f : -1.0f;
        const QVector2D hand(player.getPosition().x() + 25.0f + direction * 30.0f, player.getPosition().y() + 30.0f);

        projectiles.push_back(new Projectile("banana", hand, QVector2D(direction * BANANA_SPEED_X, BANANA_SPEED_Y)));
        throwEvent = true;
    }

    if(!commander.isReadyToShoot()){ return; }

    // Turno del agente: percibe y decide el disparo
    Agent& agent = commander.getAgent();

    const float dx = (player.getPosition().x() + player.getWidth() * 0.5f) - (commander.getPosition().x() + commander.getWidth() * 0.5f);
    const unsigned char state = agent.perceive(std::abs(dx), !player.getIsGrounded());
    const AgentAction action = agent.decide(state);

    const float direction = (dx >= 0.0f) ? 1.0f : -1.0f;
    const QVector2D muzzle(commander.getPosition().x() + 26.0f + direction * MUZZLE_OFFSET, COPPER_BALL_Y);

    if(action == AgentAction::SHOOT_STRAIGHT)
    {
        projectiles.push_back(new Projectile("copper_ball", muzzle, QVector2D(direction * STRAIGHT_SPEED, 0.0f)));
    }
    else
    {
        // Tiro parabolico que cae sobre el sembrador en ARC_TIME
        const float targetY = player.getPosition().y() + player.getHeight() * 0.5f;
        const float vx = (dx - direction * MUZZLE_OFFSET) / ARC_TIME;
        const float vy = (targetY - muzzle.y() - 0.5f * GRAVITY * ARC_TIME * ARC_TIME) / ARC_TIME;

        projectiles.push_back(new Projectile("copper_arc", muzzle, QVector2D(vx, vy)));
    }

    commander.startShot();
}

// Detecta colisiones
void GameLevel1::checkCollisions()
{
    for(Projectile* projectile : projectiles)
    {
        if(!projectile->isActive()){ continue; }

        // Banana contra comandante
        if(projectile->getType() == "banana")
        {
            if(isColliding(projectile, &commander))
            {
                commander.takeDamage(BANANA_DAMAGE);
                projectile->onCollision();
                hitEvent = true;
            }
        }
        // Bola de cobre contra sembrador
        else if(isColliding(projectile, &player))
        {
            if(!player.getIsInvincible()){ hitEvent = true; }
            player.takeDamage(copperBallDamage);
            projectile->onCollision();
        }
    }

    // Contacto cuerpo a cuerpo
    if(isColliding(&player, &commander) && !player.getIsInvincible())
    {
        player.takeDamage(CONTACT_DAMAGE);
        hitEvent = true;
    }
}

// Elimina proyectiles terminados
void GameLevel1::removeInactiveProjectiles()
{
    for(size_t i = 0; i < projectiles.size();)
    {
        if(projectiles[i]->isActive()){ ++i; continue; }

        // Aprende si su disparo acerto o fue evadido
        if(projectiles[i]->getType() != "banana")
        {
            commander.getAgent().learn(projectiles[i]->getHasHit());
            commander.finishShot();
        }

        delete projectiles[i];
        projectiles.erase(projectiles.begin() + i);
    }
}

// Libera proyectiles
void GameLevel1::clearProjectiles()
{
    for(Projectile* projectile : projectiles){ delete projectile; }
    projectiles.clear();
}

// Verifica colision AABB
bool GameLevel1::isColliding(const Entity* a, const Entity* b) const
{
    const float ax = a->getPosition().x();
    const float ay = a->getPosition().y();
    const float bx = b->getPosition().x();
    const float by = b->getPosition().y();

    return (ax < bx + b->getWidth() && ax + a->getWidth() > bx && ay < by + b->getHeight() && ay + a->getHeight() > by);
}

// Configura dificultad
void GameLevel1::setDifficulty(Difficulty difficulty)
{
    difficult = difficulty;

    if(difficulty == Difficulty::EASY)
    {
        commander.setReloadTime(1.2f);
        commander.getAgent().setRates(0.15f, 0.25f);
        copperBallDamage = 8;
    }
    else
    {
        commander.setReloadTime(0.5f);
        commander.getAgent().setRates(0.3f, 0.1f);
        copperBallDamage = 12;
    }
}

// Consume evento de golpe
bool GameLevel1::consumeHit()
{
    bool hit = hitEvent;
    hitEvent = false;
    return hit;
}

// Consume evento de lanzamiento
bool GameLevel1::consumeThrow()
{
    bool thrown = throwEvent;
    throwEvent = false;
    return thrown;
}
