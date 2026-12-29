// VILightning: the constructor. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIBolt {
public:
    VIBolt();

    int unknown0[372];
    VIMatrix44 matrix;          // 0x5D0
};

struct VILightningPatch {
    int unknown0;
    VIVect3 points[4][17];      // 0x004
};

class VILightning {
public:
    VILightning();

    VIVect3 from;               // 0x0000
    VIVect3 to;                 // 0x000C
    int unknown18[2];
    VIMatrix44 matrix;          // 0x0020: the bolt goes along one of the axes
    int time;                   // 0x0060: until the next bolts
    int boltCount;              // 0x0064
    int unknown68[2];
    VIBolt bolts[4];            // 0x0070
    VIColor32F color;           // 0x18B0
    int unknown18C0;
    float unknown18C4;
    float unknown18C8;
    int unknown18CC;
    int unknown18D0;
    int unknown18D4;
    VILightningPatch patches[3];    // 0x18D8
};

VILightning::VILightning()
{
    from.Set(0.0f, 0.0f, 0.0f);
    to.Set(0.0f, 0.0f, 0.0f);
    unknown18D0 = -1;
    time = 0;
    color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    boltCount = 0;
    unknown18D4 = 0;
    unknown18CC = 0;
    unknown18C0 = 0;
    unknown18C8 = 0.0f;
    unknown18C4 = 0.0f;
}
