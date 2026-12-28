// VIClipStack: what lies outside the planes on top of the stack. The class is partial.
#include "vicontainers.h"
#include "vimath.h"

struct VIClipEntry {
    int count;                  // 0x00
    int first;                  // 0x04
    int unknown8[2];
};

struct VIClipPlane {
    float x, y, z, d;
};

class VIClipStack {
public:
    int CullByTop(const VIBBox &box);
    int CullByTop(const VISphere &sphere);

    VIVector<VIClipEntry> entries;  // 0x00
    int unknownC[3];
    VIVector<VIPlane> planes;   // 0x18
};

#ifdef NONMATCHING
// Retail keeps the addresses of all corners in registers.
int VIClipStack::CullByTop(const VIBBox &box)
{
    const VIClipEntry &top = entries[entries.size - 1];
    const VIPlane *plane = &planes[top.first];
    int count = top.count;
    VIVect3 corner;
    for (int i = 0; i < count; i++) {
        for (int axis = 0; axis < 3; axis++)
            corner[axis] = plane->n[axis] >= 0.0f ? box.min[axis] : box.max[axis];
        if (corner.Dot(plane->n) + plane->d > 0.0f)
            return 1;
        plane++;
    }
    return 0;
}
#endif

int VIClipStack::CullByTop(const VISphere &sphere)
{
    const VIClipEntry &top = entries[entries.size - 1];
    const VIPlane *plane = &planes[top.first];
    int count = top.count;
    for (int i = 0; i < count; i++) {
        if (sphere.c.Dot(plane->n) + plane->d > sphere.r)
            return 1;
        plane++;
    }
    return 0;
}
