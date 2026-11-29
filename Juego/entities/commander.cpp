#include "commander.h"

namespace
{
constexpr float COMMANDER_WIDTH = 80.0f;
constexpr float COMMANDER_HEIGHT = 165.0f;
constexpr float START_X = 1000.0f;
constexpr float ATTACK_POSE_TIME = 0.35f;
}

// Inicializa comandante
Commander::Commander()
{
    width = COMMANDER_WIDTH;
    height = COMMANDER_HEIGHT;
    reloadTime = 1.2f;

    reset();
}

// Mira al sembrador y recarga
void Commander::update(float dt)
{
    if (!active){ return; }

    isFacingRight = (targetX > position.x() + width * 0.5f);

    reloadTimer -= dt;
    attackPoseTimer -= dt;

    applyPhysics(dt);
}

// Inicia un disparo
void Commander::startShot()
{
    ballInFlight = true;
    attackPoseTimer = ATTACK_POSE_TIME;
}

// Termina un disparo
void Commander::finishShot()
{
    ballInFlight = false;
    reloadTimer = reloadTime;
}

// Reinicia estadisticas
void Commander::reset()
{
    resetCharacter(START_X);

    targetX = 0.0f;
    isFacingRight = false;

    ballInFlight = false;
    reloadTimer = reloadTime;
    attackPoseTimer = 0.0f;
}
