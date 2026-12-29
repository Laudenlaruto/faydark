// VIPickSegment hit point.

#include "vimath.h"

class VIPickSegment {
public:
    VIVect3 GetHitPoint();

    VIVect3 mStart;
    char padC[0x18 - 0xC];
    VIVect3 mDirection;
    char pad24[0x38 - 0x24];
    float mDistance;
};

#ifdef NONMATCHING
// float register allocation differs
VIVect3 VIPickSegment::GetHitPoint()
{
    VIVect3 way = mDirection * mDistance;
    return VIVect3(way.x + mStart.x, way.y + mStart.y, way.z + mStart.z);
}
#endif
