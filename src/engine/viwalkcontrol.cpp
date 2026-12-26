// Small accessors of srs/VIWalkControl. The classes are partial: only the members these functions touch.

#include "vimath.h"

class VIWalkControl {
public:
    ~VIWalkControl();
    int ClearForces();
    int IsUnderLiquid();

    char pad0[0xE0 - 0x0];
    VIVect3 fE0;
    VIVect3 fEC;
    int fF8;
};

class VIWalkFloorFilter {
public:
};

VIWalkControl::~VIWalkControl()
{
}

int VIWalkControl::ClearForces()
{
    fE0.Set(0.0f, 0.0f, 0.0f);
    fEC.Set(0.0f, 0.0f, 0.0f);
    return 0;
}

int VIWalkControl::IsUnderLiquid()
{
    if (fF8 & 0x854) {
        if (!(fF8 & 0x10A8)) {
            return 1;
        }
    }
    return 0;
}
