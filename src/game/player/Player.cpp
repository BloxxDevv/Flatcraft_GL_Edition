#include "Player.h"

#include <limits>
#include <regex>
#include <glad/glad.h>

#include "InputHandler.h"
#include "Keys.h"
#include "glm/detail/_noise.hpp"
#include "src/engine/render/Tessellator.h"
#include "src/game/world/World.h"

constexpr float SPEED = 0.02F;
constexpr float JUMP_HEIGHT = 1.1F;

Player::Player(const World* world, const float x, const float y):
aabb(x, y, x+w, y+h),
x(x),
y(y),
inputHandler(),
world(world)
{}

void Player::updateAABB()
{
    aabb = AABB(x, y, x+w, y+h);
}

void Player::move(float xa, float ya)
{
    std::vector<AABB> xBoxes = world->getHitboxes(aabb.expand(xa, 0.0F));
    std::vector<AABB> yBoxes = world->getHitboxes(aabb.expand(0.0F, ya));

    float minXDist = std::numeric_limits<float>::max();

    if (xBoxes.empty()) minXDist = xa;

    for (AABB bb : xBoxes)
    {
        float clipDist = aabb.clipXCollision(xa, bb);
        if (glm::abs(clipDist) < abs(minXDist))
            minXDist = clipDist;
    }

    float minYDist = std::numeric_limits<float>::max();

    if (yBoxes.empty()) minYDist = ya;

    for (AABB bb : yBoxes)
    {
        float clipDist = aabb.clipYCollision(ya, bb);
        if (glm::abs(clipDist) < abs(minYDist))
            minYDist = clipDist;
    }

    x += minXDist;
    y += minYDist;

    onGround = minYDist == 0;

    updateAABB();
}

void Player::tick()
{
    if (isFreecam)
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
        return;
    }
    if (inputHandler.keys[Keys::KEY_D])
    {
        xd+=SPEED;
    }
    if (inputHandler.keys[Keys::KEY_A])
    {
        xd-=SPEED;
    }
    if (inputHandler.keys[Keys::KEY_SPACE] && onGround)
    {
        yd=JUMP_HEIGHT;
    }

    yd -= 0.01F;

    const float xa = xd * 0.05F;
    const float ya = yd * 0.05F;

    move(xa, ya);

    xd *= 0.95F;
    yd *= 0.98F;

    if (!onGround)
    {
        xd *= 0.98F;
        if (yd < 0.0F && yd > -5.0F)
        {
            yd *= 1.015F;
        }else if (yd < 0.0F)
        {
            yd = -5.0F;
        }
    }
}

void Player::render() const
{
    Tessellator::getInstance().init();

    Tessellator::getInstance().color(1.0F, 1.0F, 1.0F);
    Tessellator::getInstance().vertex(aabb.x0, aabb.y0, 0.0F);
    Tessellator::getInstance().vertex(aabb.x0, aabb.y1, 0.0F);
    Tessellator::getInstance().vertex(aabb.x1, aabb.y0, 0.0F);
    Tessellator::getInstance().vertex(aabb.x1, aabb.y1, 0.0F);

    Tessellator::getInstance().append({1, 0, 2, 1, 2, 3});

    Tessellator::getInstance().flush();
}

void Player::toggleFreecam()
{
    isFreecam = !isFreecam;
    if (!isFreecam)
    {
        x = aabb.x0;
        y = aabb.y0;
    }
}
