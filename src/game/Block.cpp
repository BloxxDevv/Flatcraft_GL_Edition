#include "Block.h"

#include "src/engine/render/Tessellator.h"

Block::Block(int id, int texture)
{
    this->id = id;
    this->texture = texture;
}

Block Block::GRASS(0, 0);
Block Block::STONE(1, 1);

void Block::render(const float x, const float y)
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