// VIBolt: the constructor. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIBoltHarmonic {
public:
    int f0;
    VIVect3 samples[2][17];     // 0x004
    int count;                  // 0x19C
    float phase;                // 0x1A0: between the two sets
    float speed;                // 0x1A4
    float size;                 // 0x1A8
};

class VIBolt {
public:
    VIBolt();
    void Reset();

    VIBoltHarmonic harmonics[3];    // 0x000: of 4, 8 and 16 parts
    VIVect3 points[17];             // 0x504
    VIMatrix44 matrix;              // 0x5D0
};

VIBolt::VIBolt()
{
    Reset();
}
