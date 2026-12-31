// VIWalkCamera::OrbitIn.

#include "viwalkcamera.h"

int VIWalkCamera::OrbitIn(float amount)
{
    VIVect3 position;
    VIVect3 target;

    if (mode == 1 || mode == 3) {
        float a = amount >? -1.0f;
        a = a <? 1.0f;
        amount = -a;
        next.distanceForce += distancePower * amount;
    }
    return 0;
}
