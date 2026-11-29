#include "agent.h"

#include <QRandomGenerator>

namespace
{
constexpr unsigned char STATE_COUNT = 6;
constexpr unsigned char ACTION_COUNT = 2;

constexpr float NEAR_DISTANCE = 280.0f;
constexpr float FAR_DISTANCE = 600.0f;

constexpr float HIT_REWARD = 1.0f;
constexpr float MISS_PENALTY = -0.5f;
}

// Inicializa agente autonomo
Agent::Agent()
{
    // Al inicio prefiere el tiro recto
    for (unsigned char state = 0; state < STATE_COUNT; ++state)
    {
        learningTable.push_back(0.2f);
        learningTable.push_back(0.1f);
    }

    setRates(0.2f, 0.15f);

    lastState = 0;
    lastAction = AgentAction::SHOOT_STRAIGHT;
}

// Percepcion: zona de distancia y si el sembrador esta en el aire
unsigned char Agent::perceive(float distance, bool playerInAir) const
{
    unsigned char distanceZone = 1;

    if (distance < NEAR_DISTANCE){ distanceZone = 0; }
    else if (distance > FAR_DISTANCE){ distanceZone = 2; }

    return distanceZone * 2 + (playerInAir ? 1 : 0);
}

// Razonamiento: elige el tipo de disparo
AgentAction Agent::decide(unsigned char state)
{
    lastState = state;

    const float straightValue = learningTable[state * ACTION_COUNT];
    const float arcValue = learningTable[state * ACTION_COUNT + 1];

    // Mejor accion de la tabla o exploracion aleatoria
    lastAction = (arcValue > straightValue) ? AgentAction::SHOOT_ARC : AgentAction::SHOOT_STRAIGHT;

    if (QRandomGenerator::global()->generateDouble() < explorationRate)
    {
        lastAction = (QRandomGenerator::global()->bounded(2) == 0) ? AgentAction::SHOOT_STRAIGHT : AgentAction::SHOOT_ARC;
    }

    return lastAction;
}

// Aprendizaje: premia o castiga el ultimo disparo
void Agent::learn(bool hit)
{
    const float reward = hit ? HIT_REWARD : MISS_PENALTY;

    float& value = learningTable[lastState * ACTION_COUNT + static_cast<unsigned char>(lastAction)];
    value += learningRate * (reward - value);
}

// Configura dificultad
void Agent::setRates(float learning, float exploration)
{
    learningRate = learning;
    explorationRate = exploration;
}
