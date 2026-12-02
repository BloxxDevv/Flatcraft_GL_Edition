#include "World.h"

#include "worldgen/Worldgen.h"

World::World(int width, int height):
width(width),
height(height)
{
    this->blocks = new uint8_t[width * height];

    WorldGen::generateMap(blocks, width, height);
}
