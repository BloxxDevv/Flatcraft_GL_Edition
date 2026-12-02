#include "Player.h"

#include "InputHandler.h"
#include "Keys.h"

Player::Player(float x, float y):
inputHandler()
{
    this->x = x;
    this->y = y;
}

void Player::tick()
{
    xd = 0;
    yd = 0;

    if (inputHandler.keys[Keys::KEY_W])
    {
        yd++;
    }
    if (inputHandler.keys[Keys::KEY_S])
    {
        yd--;
    }
    if (inputHandler.keys[Keys::KEY_D])
    {
        xd++;
    }
    if (inputHandler.keys[Keys::KEY_A])
    {
        xd--;
    }

    x += xd * 0.05F;
    y += yd * 0.05F;
}