// Small accessors of srs/VICameraEffect. The classes are partial: only the members these functions touch.

#include "vimath.h"

class VICameraEffect {
public:
    ~VICameraEffect();
    const char *ManualXyz() const;
    const char *ManualHpr() const;
    float ManualTerp() const;
    void Reset();
    void SetManualXyz(const VIVect3 &a0);
    void SetManualHpr(const VIVect3 &a0);

    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    VIVect3 f14;
    VIVect3 f20;
    float f2C;
};

VICameraEffect::~VICameraEffect()
{
}

const char *VICameraEffect::ManualXyz() const
{
    return (const char *)&f14;
}

const char *VICameraEffect::ManualHpr() const
{
    return (const char *)&f20;
}

float VICameraEffect::ManualTerp() const
{
    return f2C;
}

void VICameraEffect::Reset()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = 0;
    f10 = 0;
}

void VICameraEffect::SetManualXyz(const VIVect3 &a0)
{
    f14 = a0;
}

void VICameraEffect::SetManualHpr(const VIVect3 &a0)
{
    f20 = a0;
}
