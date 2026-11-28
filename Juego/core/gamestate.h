#ifndef GAMESTATE_H
#define GAMESTATE_H

enum class GameStatus
{
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER,
    LEVEL_COMPLETE
};

enum class Difficulty
{
    EASY,
    HARD
};

enum class AgentAction
{
    SHOOT_STRAIGHT,
    SHOOT_ARC
};

#endif // GAMESTATE_H
