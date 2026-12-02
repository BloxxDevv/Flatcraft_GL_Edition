#ifndef FLATCRAFT_PLAYER_H
#define FLATCRAFT_PLAYER_H
#include "InputHandler.h"


class Player
{
public:
    float x;
    float y;

    float xd = 0;
    float yd = 0;

    InputHandler inputHandler;

    Player(float x, float y);

    void tick();
};


#endif
