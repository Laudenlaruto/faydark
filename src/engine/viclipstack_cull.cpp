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
    int CullByTop(const VISphere &sphere);

    VIVector<VIClipEntry> entries;  // 0x00
    int unknownC[3];
    VIVector<VIPlane> planes;   // 0x18
};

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
