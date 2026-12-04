#include "World.h"

#include "glm/common.hpp"
#include "worldgen/Worldgen.h"

World::World(int width, int height):
width(width),
height(height)
{
    this->blocks = new uint8_t[width * height];

    WorldGen::generateMap(blocks, width, height);
}

int World::getBlockIndex(const int x, const int y) const
{
    return y * width + x;
}

Block* World::getBlock(const int x, const int y) const
{
    return Block::blocks[blocks[getBlockIndex(x, y)]];
}

std::vector<AABB> World::getHitboxes(const AABB& aabb) const
{
    int x0 = glm::floor(aabb.x0-1);
    int x1 = glm::floor(aabb.x1+1);
    int y0 = glm::floor(aabb.y0-1);
    int y1 = glm::floor(aabb.y1+1);

    if (x0 < 0)
    {
        x0 = 0;
    }

    if (x1 > width - 1)
    {
        x1 = width - 1;
    }

    if (y0 < 0)
    {
        y0 = 0;
    }

    if (y1 > width - 1)
    {
        y1 = width - 1;
    }

    std::vector<AABB> hitboxes;

    for (int x = x0; x <= x1; x++)
    {
        for (int y = y0; y <= y1; y++)
        {
            if (Block* block = getBlock(x, y); block != nullptr)
            {
                hitboxes.push_back(block->getAABB(x, y));
            }
        }
    }

    return hitboxes;
}
