#include "WorldRenderer.h"

#include "src/engine/render/Tessellator.h"
#include "src/game/blocks/Block.h"

WorldRenderer::WorldRenderer(World* world)
{
    this->world = world;
}

void WorldRenderer::render() const
{
    Tessellator::getInstance().init();
    for (int x = 0; x < world->width; x++)
    {
        for (int y = 0; y < world->height; y++)
        {
            uint8_t blockID = world->blocks[y * world->width + x];

            if (blockID != 0)
            {
                Block::blocks[blockID]->render(x, y);
            }
        }
    }
    Tessellator::getInstance().flush();
}
