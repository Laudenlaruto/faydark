// srs/VIPlane: projection of a point.
#include "vimath.h"

VIVect3 VIPlane::Project(const VIVect3 &p) const
{
    float t = -(n.x * p.x + n.y * p.y + n.z * p.z + d);
    return VIVect3(n.x * t + p.x, n.y * t + p.y, n.z * t + p.z);
}
