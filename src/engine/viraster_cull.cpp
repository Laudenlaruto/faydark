// VIRaster: whether a line to pick things with misses a sphere or a box. The classes are partial.
#include "vimath.h"

class VIPickSegment {
public:
    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 delta;              // 0x18
    VIVect3 direction;          // 0x24
    float length;               // 0x30
    float inverseLength;        // 0x34
    float hit;                  // 0x38
};

class VIRaster {
public:
    int Cull(VIPickSegment &segment, VISphere &sphere);
    int Cull(VIPickSegment &segment, VIBBox &box);
};

#ifdef NONMATCHING
// 52/54: the last branch.
int VIRaster::Cull(VIPickSegment &segment, VISphere &sphere)
{
    VIVect3 offset(segment.start.x - sphere.c.x, segment.start.y - sphere.c.y, segment.start.z - sphere.c.z);
    float c = offset.Dot(offset) - sphere.r * sphere.r;
    if (c > 0.0f) {
        float b = offset.Dot(segment.direction);
        if (b >= 0.0f)
            return 1;
        float d = b * b - c;
        if (d <= 0.0f)
            return 1;
        if (-(b + sqrtf(d)) * segment.inverseLength >= segment.hit)
            return 1;
        return 0;
    }
    return 1;
}
#endif

int VIRaster::Cull(VIPickSegment &segment, VIBBox &box)
{
    if ((segment.start.x > box.max.x && segment.end.x > box.max.x) || (segment.start.y > box.max.y && segment.end.y > box.max.y)
        || (segment.start.z > box.max.z && segment.end.z > box.max.z) || (segment.start.x < box.min.x && segment.end.x < box.min.x)
        || (segment.start.y < box.min.y && segment.end.y < box.min.y) || (segment.start.z < box.min.z && segment.end.z < box.min.z))
        return 1;
    return 0;
}
