#ifndef FLATCRAFT_WORLDRENDERER_H
#define FLATCRAFT_WORLDRENDERER_H
#include "World.h"


class WorldRenderer
{
private:
    World* world = nullptr;
public:
    WorldRenderer(World* world);

    void render() const;
};


#endif
