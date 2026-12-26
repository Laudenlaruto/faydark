// srs/VISphere: the sphere around a box.
#include "vimath.h"

int VISphere::Init(const VIBBox &box)
{
    c = box.min;
    c += box.max;
    c *= 0.5f;
    VIVect3 d; d = box.max; d -= c; r = d.Magnitude();
    return 0;
}
