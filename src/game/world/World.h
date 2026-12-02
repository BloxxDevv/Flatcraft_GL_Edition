#ifndef FLATCRAFT_WORLD_H
#define FLATCRAFT_WORLD_H
#include <cstdint>


class World
{
public:
    const int width;
    const int height;
    uint8_t* blocks;

    World(int width, int height);
};


#endif
