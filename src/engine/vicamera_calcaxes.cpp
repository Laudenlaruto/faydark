// VICamera::CalcAxes: three axes at right angles, the third along the direction. The class is partial.
#include "vimath.h"

class VICamera {
public:
    int CalcAxes(const VIVect3 &along, VIVect3 &right, VIVect3 &up, VIVect3 &ahead);

    int unknown0[2];
    VIVect3 direction;          // 0x08
};

int VICamera::CalcAxes(const VIVect3 &along, VIVect3 &right, VIVect3 &up, VIVect3 &ahead)
{
    VIVect3 world;
    ahead = along;
    ahead.Normalize();
    direction = ahead;
    world[0] = 0.0f;
    world[1] = 1.0f;
    world[2] = 0.0f;
    right = ahead ^ world;
    if (!right.Normalize()) {
        world[0] = 1.0f;
        world[1] = 0.0f;
        world[2] = 0.0f;
        right = ahead ^ world;
        right.Normalize();
    }
    up = right ^ ahead;
    return 0;
}
