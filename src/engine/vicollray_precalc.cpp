// What is computed once for a line: its direction and length. The classes are partial.
#include "vimath.h"

class VICollSphere {
public:
    int Precalc();

    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 delta;              // 0x18
    VIVect3 direction;          // 0x24
    float length;               // 0x30
    float inverseLength;        // 0x34
    int unknown38[8];
    float radius;               // 0x58
    float inverseRadius;        // 0x5C
};

class VIPickSegment {
public:
    int Precalc();

    VIVect3 start;              // 0x00
    VIVect3 end;                // 0x0C
    VIVect3 delta;              // 0x18
    VIVect3 direction;          // 0x24
    float length;               // 0x30
    float inverseLength;        // 0x34
    float hit;                  // 0x38
    int f3C;
};

int VICollSphere::Precalc()
{
    delta = end;
    delta -= start;
    direction = delta;
    length = direction.Magnitude();
    if (length != 0.0f) {
        inverseLength = 1.0f / length;
        direction *= inverseLength;
    } else {
        inverseLength = 0.0f;
    }
    if (radius != 0.0f)
        inverseRadius = 1.0f / radius;
    else
        inverseRadius = 0.0f;
    return 0;
}

int VIPickSegment::Precalc()
{
    delta = end;
    delta -= start;
    direction = delta;
    length = direction.Magnitude();
    if (length != 0.0f) {
        inverseLength = 1.0f / length;
        direction *= inverseLength;
    } else {
        inverseLength = 0.0f;
    }
    f3C = -1;
    hit = 1.0f;
    return 0;
}
