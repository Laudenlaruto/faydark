// Small accessors of srs/VIWalkControl. The classes are partial: only the members these functions touch.

#include "vimath.h"

class VIWalkControl {
public:
    int IsUnderWater();
    int IsAtLiquidSurface();
    int IsInLava();
    int IsInSlime();
    int IsInMud();
    ~VIWalkControl();
    int ClearForces();
    int IsUnderLiquid();

    char pad0[0xE0 - 0x0];
    VIVect3 fE0;
    VIVect3 fEC;
    long fF8;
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
    if ((int)fF8 & 0x854) {
        if (!((int)fF8 & 0x10A8)) {
            return 1;
        }
    }
    return 0;
}

int VIWalkControl::IsUnderWater()
{
    return (fF8 & 0xC) == 4;
}

int VIWalkControl::IsAtLiquidSurface()
{
    return ((int)fF8 & 0x10A8) != 0;
}

int VIWalkControl::IsInLava()
{
    return (fF8 & 0x30) != 0;
}

int VIWalkControl::IsInSlime()
{
    return (fF8 & 0xC0) != 0;
}

int VIWalkControl::IsInMud()
{
    return (fF8 & 0x1800) != 0;
}
