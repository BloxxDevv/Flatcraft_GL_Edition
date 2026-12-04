#include "WorldRenderer.h"

#include <glad/glad.h>

#include "src/engine/render/Tessellator.h"
#include "src/engine/render/Textures.h"
#include "src/game/blocks/Block.h"

WorldRenderer::WorldRenderer(World* world)
{
    this->world = world;
}

void WorldRenderer::render() const
{
    const int id = Textures::loadTexture("assets/textures/blocks.png");
    glBindTexture(GL_TEXTURE_2D, id);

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
