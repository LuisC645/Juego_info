#ifndef AGENT_H
#define AGENT_H

#include "../core/gamestate.h"

#include <vector>

class Agent
{
public:
    // Inicializa agente autonomo
    Agent();

    // Percepcion: zona de distancia y si el sembrador esta en el aire
    unsigned char perceive(float distance, bool playerInAir) const;

    // Razonamiento: elige el tipo de disparo
    AgentAction decide(unsigned char state);

    // Aprendizaje: premia o castiga el ultimo disparo
    void learn(bool hit);

    // Configura dificultad
    void setRates(float learning, float exploration);

private:
    // Tabla de aprendizaje en memoria
    std::vector<float> learningTable;

    float learningRate;
    float explorationRate;

    // Ultima decision
    unsigned char lastState;
    AgentAction lastAction;
};

#endif // AGENT_H
