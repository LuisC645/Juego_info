#ifndef GAMELEVEL1_H
#define GAMELEVEL1_H

#include "gamestate.h"

#include <vector>

#include "../entities/sower.h"
#include "../entities/commander.h"
#include "../entities/projectile.h"

class GameLevel1
{
public:
    // Inicializa nivel 1
    GameLevel1();

    ~GameLevel1();

    // Actualiza logica del nivel
    void update(float dt);

    // Reinicia partida
    void reset();

    // Personajes
    Sower* getPlayer() { return &player; }
    Commander* getCommander() { return &commander; }

    // Proyectiles
    const std::vector<Projectile*>& getProjectiles() const { return projectiles; }

    // Estado
    GameStatus getStatus() const { return status; }
    void setStatus(GameStatus newStatus) { status = newStatus; }

    // Configura dificultad
    void setDifficulty(Difficulty difficulty);
    Difficulty getDifficult() const { return difficult; }

    // Eventos de audio
    bool consumeHit();
    bool consumeThrow();

private:
    // Lanza bananas y bolas de cobre
    void spawnAttacks();

    // Detecta colisiones
    void checkCollisions();

    // Elimina proyectiles terminados
    void removeInactiveProjectiles();

    // Libera proyectiles
    void clearProjectiles();

    // Verifica colision AABB
    bool isColliding(const Entity* a, const Entity* b) const;

private:
    // Personajes
    Sower player;
    Commander commander;

    // Proyectiles del nivel
    std::vector<Projectile*> projectiles;

    // Estado y dificultad
    GameStatus status;
    Difficulty difficult;
    unsigned char copperBallDamage;

    // Eventos de audio
    bool hitEvent;
    bool throwEvent;
};

#endif // GAMELEVEL1_H
