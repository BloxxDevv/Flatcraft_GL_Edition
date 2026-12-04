#include "AABB.h"

#include <algorithm>

AABB::AABB(const float x0, const float y0, const float x1, const float y1): x0(x0), y0(y0), x1(x1), y1(y1){}

float AABB::clipXCollision(const float xa, const AABB& bb) const
{
    if (bb.y0 >= y1 || y0 >= bb.y1) return xa;

    if (xa < 0)
    {
        if (x1 <= bb.x0) return xa;

        const float min = bb.x1 - x0;

        return std::max(min, xa);
    }

    if (xa > 0)
    {
        if (x0 >= bb.x1) return xa;

        const float max = bb.x0 - x1;

        return std::min(max, xa);
    }

    return xa;
}

float AABB::clipYCollision(const float ya, const AABB& bb) const
{
    if (bb.x0 >= x1 || x0 >= bb.x1) return ya;

    if (ya < 0)
    {
        if (y1 <= bb.y0) return ya;

        const float min = bb.y1 - y0;

        return std::max(min, ya);
    }

    if (ya > 0)
    {
        if (y0 >= bb.y1) return ya;

        const float max = bb.y0 - y1;

        return std::min(max, ya);
    }

    return ya;
}

AABB AABB::expand(const float xa, const float ya) const
{
    float x0_ = x0;
    float y0_ = y0;
    float x1_ = x1;
    float y1_ = y1;

    if (xa < 0)
        x0_ += xa;
    if (ya < 0)
        y0_ += ya;
    if (xa > 0)
        x1_ += xa;
    if (ya > 0)
        y1_ += ya;

    return {x0_, y0_, x1_, y1_};
}
