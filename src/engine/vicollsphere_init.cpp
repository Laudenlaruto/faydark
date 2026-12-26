// srs/VICollSphere: setting up a sphere to sweep.
#include "vimath.h"

class VICollSphere {
public:
    int Init(VIVect3 &from, VIVect3 &to, float r);
    void Precalc();

    VIVect3 start;                  // 0x00
    VIVect3 end;                    // 0x0C
    char pad18[0x24 - 0x18];
    VIVect3 position;               // 0x24
    char pad30[0x38 - 0x30];
    VIVect3 result;                 // 0x38
    float time;                     // 0x44
    int object;                     // 0x48
    VIVect3 normal;                 // 0x4C
    float radius;                   // 0x58
};

int VICollSphere::Init(VIVect3 &from, VIVect3 &to, float r)
{
    start = from;
    end = to;
    radius = r;
    Precalc();
    time = 1.0f;
    normal.Set(0.0f, 0.0f, 0.0f);
    object = -1;
    result = position;
    return 0;
}
