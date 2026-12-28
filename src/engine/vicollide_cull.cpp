// VICollide: whether a moving sphere misses a box. The classes are partial.
#include "vimath.h"

class VICollSphere {
public:
    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    int unknown18[16];
    float radius;               // 0x58
};

class VICollide {
public:
    int Cull(VICollSphere &sphere, VIBBox &box);
};

#ifdef NONMATCHING
// 49/94: the order of the loads.
int VICollide::Cull(VICollSphere &sphere, VIBBox &box)
{
    VIVect3 max;
    VIVect3 min;
    float r = sphere.radius;
    max = box.max;
    max.x += r;
    max.y += r;
    max.z += r;
    min = box.min;
    min.x -= r;
    min.y -= r;
    min.z -= r;
    if ((sphere.start[0] > max[0] && sphere.end[0] > max[0]) || (sphere.start[1] > max[1] && sphere.end[1] > max[1])
        || (sphere.start[2] > max[2] && sphere.end[2] > max[2]) || (sphere.start.x < min.x && sphere.end.x < min.x)
        || (sphere.start.y < min.y && sphere.end.y < min.y) || (sphere.start.z < min.z && sphere.end.z < min.z))
        return 1;
    return 0;
}
#endif
