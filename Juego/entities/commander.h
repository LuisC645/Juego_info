#ifndef COMMANDER_H
#define COMMANDER_H

#include "character.h"
#include "agent.h"

class Commander : public Character
{
public:
    // Inicializa comandante
    Commander();

    // Mira al sembrador y recarga
    void update(float dt) override;

    // Posicion del sembrador
    void setTargetX(float x) { targetX = x; }

    // Indica si puede disparar
    bool isReadyToShoot() const { return !ballInFlight && reloadTimer <= 0.0f; }

    // Inicia y termina un disparo
    void startShot();
    void finishShot();

    // Reinicia estadisticas
    void reset();

    void setReloadTime(float time) { reloadTime = time; }

    // Getters
    Agent& getAgent() { return agent; }
    const Agent& getAgent() const { return agent; }
    bool getIsAttacking() const { return attackPoseTimer > 0.0f; }

private:
    // Agente autonomo
    Agent agent;
    float targetX;

    // Disparo
    bool ballInFlight;
    float reloadTimer;
    float reloadTime;
    float attackPoseTimer;
};

#endif // COMMANDER_H
