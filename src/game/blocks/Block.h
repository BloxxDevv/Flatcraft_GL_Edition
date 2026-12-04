#ifndef FLATCRAFT_BLOCK_H
#define FLATCRAFT_BLOCK_H
#include <vector>

#include "src/game/phys/AABB.h"

class Block
{
    int id;
    int texture;
    Block(int id, int texture);
public:
    static std::vector<Block*> blocks;

    static Block GRASS;
    static Block STONE;

    void render(float x, float y) const;

    int getId() const;
    AABB getAABB(float x, float y) ;
};

#endif
