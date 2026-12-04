#ifndef FLATCRAFT_AABB_H
#define FLATCRAFT_AABB_H


class AABB
{
public:
     float x0;
     float y0;
     float x1;
     float y1;

     AABB(float x0, float y0, float x1, float y1);

     //If this BB moved xa units along the x axis would it be inside bb? if yes, reduce movement.
     float clipXCollision(float xa, const AABB& bb) const;
     float clipYCollision(float ya, const AABB& bb) const;

     AABB expand(float xa, float ya) const;
};


#endif
