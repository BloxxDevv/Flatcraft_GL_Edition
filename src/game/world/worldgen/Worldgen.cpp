#include "Worldgen.h"

#include "src/game/blocks/Block.h"

namespace WorldGen
{
    void generateMap(uint8_t* blocks, int width, int height)
    {
        for (int i = 0; i < width; i++)
        {
            for (int j = 0; j < height; j++)
            {
                if (j < 32)
                {
                    blocks[j * width + i] = Block::STONE.getId();
                }else if (j == 32)
                {
                    blocks[j * width + i] = Block::GRASS.getId();
                }else
                {
                    blocks[j * width + i] = 0;
                }
            }
        }

        blocks[33 * width + 20] = Block::STONE.getId();
        blocks[33 * width + 18] = Block::STONE.getId();
        blocks[33 * width + 15] = Block::STONE.getId();
        blocks[33 * width + 11] = Block::STONE.getId();
        blocks[33 * width + 6] = Block::STONE.getId();
        blocks[34 * width + 4] = Block::STONE.getId();
    }
}
