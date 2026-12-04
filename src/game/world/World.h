#ifndef FLATCRAFT_WORLD_H
#define FLATCRAFT_WORLD_H
#include <cstdint>

#include "src/game/blocks/Block.h"


class World
{
public:
    const int width;
    const int height;
    uint8_t* blocks;

    World(int width, int height);

    Block* getBlock(int x, int y) const;
    int getBlockIndex(int x, int y) const;

    std::vector<AABB> getHitboxes(const AABB& aabb) const;
};


#endif
