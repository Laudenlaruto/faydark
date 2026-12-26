// Small members of srs/VIWalkCamera. The class is partial: only the members these functions touch.

#include "vimath.h"

class VIWalkCamera {
public:
    int SetOrbitPitchAngle(float a0);
    int ClearCameraForces();

    char pad0[0x144 - 0x0];
    float f144;
    char pad148[0x1B0 - 0x148];
    float f1B0;
    char pad1B4[0x1C4 - 0x1B4];
    VIVect3 f1C4;
    char pad1D0[0x1D8 - 0x1D0];
    float f1D8;
    char pad1DC[0x208 - 0x1DC];
    float f208;
    char pad20C[0x268 - 0x20C];
    float f268;
};

int VIWalkCamera::SetOrbitPitchAngle(float a0)
{
    f208 = a0;
    f1B0 = a0;
    return 0;
}

int VIWalkCamera::ClearCameraForces()
{
    f1C4.Set(0.0f, 0.0f, 0.0f);
    f1D8 = 0.0f;
    return 0;
}
