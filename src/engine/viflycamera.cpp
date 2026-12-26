// Small accessors of srs/VIFlyCamera. The classes are partial: only the members these functions touch.
class VIScene;

#include "vimath.h"

class VIFlyCamera {
public:
    int MoveCamera(VIScene & a0);
    int FreeLook(float a0, float a1);
    int ClearCameraForces();

    char pad0[0x3C - 0x0];
    VIVect3 f3C;
    char pad48[0x60 - 0x48];
    VIVect3 f60;
    VIVect3 f6C;
};

int VIFlyCamera::MoveCamera(VIScene & a0)
{
    return 0;
}

int VIFlyCamera::FreeLook(float a0, float a1)
{
    f3C[0] += a0;
    f3C[1] += a1;
    return 0;
}

int VIFlyCamera::ClearCameraForces()
{
    f60.Set(0.0f, 0.0f, 0.0f);
    f6C.Set(0.0f, 0.0f, 0.0f);
    return 0;
}
