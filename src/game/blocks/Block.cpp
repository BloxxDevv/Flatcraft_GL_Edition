#include "Block.h"

#include "src/engine/render/Tessellator.h"
#include "src/game/phys/AABB.h"

std::vector<Block*> Block::blocks;

Block::Block(int id, int texture)
{
    if (blocks.empty())
    {
        blocks.resize(256);
    }

    this->id = id;
    this->texture = texture;
    blocks[id] = this;
}

Block Block::GRASS(1, 0);
Block Block::STONE(2, 1);

void Block::render(const float x, const float y) const
{
    const float x0 = x;
    const float y0 = y;
    const float x1 = x + 1.0F;
    const float y1 = y + 1.0F;

    const float u0 = (1.0F / 16.0F) * static_cast<float>(texture%16);
    const float u1 = u0 + (1.0F / 16.0F);
    const float v0 = (1.0F / 16.0F) * static_cast<float>(texture/16);
    const float v1 = v0 + (1.0F / 16.0F);

    Tessellator::getInstance().tex(u0, v1);
    Tessellator::getInstance().vertex(x0, y0, 0.0F);
    Tessellator::getInstance().tex(u0, v0);
    Tessellator::getInstance().vertex(x0, y1, 0.0F);
    Tessellator::getInstance().tex(u1, v0);
    Tessellator::getInstance().vertex(x1, y1, 0.0F);
    Tessellator::getInstance().tex(u1, v1);
    Tessellator::getInstance().vertex(x1, y0, 0.0F);

    Tessellator::getInstance().append({0, 1, 2, 3, 2, 0});
}

int Block::getId() const
{
    return this->id;
}

AABB Block::getAABB(const float x, const float y)
{
    return AABB(x, y, x+1.0F, y+1.0F);
}
