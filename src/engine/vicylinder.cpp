// VICylinder: whether a point is in it. The class is partial.
#include "vimath.h"

class VICylinder {
public:
    int PointInSolid(const VIVect3 &point);

    VIVect3 base;               // 0x00
    VIVect3 axis;               // 0x0C: a unit vector
    float length;               // 0x18
    float radius;               // 0x1C
};

#ifdef NONMATCHING
// 26/80: the order of the loads.
int VICylinder::PointInSolid(const VIVect3 &point)
{
    int inside = 0;
    VIVect3 unused;
    VIVect3 offset;
    offset = point;
    offset -= base;
    float along = offset.Dot(axis);
    offset.x -= axis.x * along;
    offset.y -= axis.y * along;
    offset.z -= axis.z * along;
    if (offset.Dot(offset) <= radius * radius) {
        float distance = axis.Dot(point) - base.Dot(axis);
        if (distance >= 0.0f && distance <= length)
            inside = 1;
    }
    return inside;
}
#endif
