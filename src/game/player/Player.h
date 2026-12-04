#ifndef FLATCRAFT_PLAYER_H
#define FLATCRAFT_PLAYER_H
#include "InputHandler.h"
#include "src/game/phys/AABB.h"
#include "src/game/world/World.h"


class Player
{
private:
    const float w = 0.375F;
    const float h = 1.75F;

    const World* world = nullptr;

    AABB aabb;

    bool isFreecam = false;

    bool onGround;

    bool flipTexture = false;

    void updateAABB();
    void move(float xa, float ya);
public:
    float x;
    float y;

    float xd = 0;
    float yd = 0;

    InputHandler inputHandler;

    Player(const World* world, float x, float y);

    void tick();
    void render() const;
    void toggleFreecam();
};


#endif
