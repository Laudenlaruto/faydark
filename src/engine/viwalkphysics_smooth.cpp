// srs/VIWalkPhysics: the position with the step smoothing applied. A partial class.
#include "vimath.h"

class VIWalkPhysics {
public:
    VIVect3 GetSmoothLocation() const;

    char pad0[0x8];
    VIVect3 position;               // 0x08
    char pad14[0x5C - 0x14];
    float stepOffset;               // 0x5C
};

VIVect3 VIWalkPhysics::GetSmoothLocation() const
{
    VIVect3 p;
    p = position;
    p[1] += stepOffset;
    return VIVect3(p.x, p.y, p.z);
}
