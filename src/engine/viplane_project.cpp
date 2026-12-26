// srs/VIPlane: projection of a point. A partial class: normal and distance.
#include "vimath.h"

class VIPlane {
public:
    VIVect3 Project(const VIVect3 &p) const;

    float x, y, z, d;
};

VIVect3 VIPlane::Project(const VIVect3 &p) const
{
    float t = -(x * p.x + y * p.y + z * p.z + d);
    return VIVect3(x * t + p.x, y * t + p.y, z * t + p.z);
}
