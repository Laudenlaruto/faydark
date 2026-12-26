// VIVect4: out-of-line lengths and distances.
#include "vimath.h"

float VIVect4::Magnitude() const
{
    return sqrtf(x * x + y * y + z * z + w * w);
}

float VIVect4::Distance(const VIVect4 &v) const
{
    VIVect4 d = *this - v;
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z + d.w * d.w);
}

float VIVect4::DistanceSquared(const VIVect4 &v) const
{
    VIVect4 d = *this - v;
    return d.x * d.x + d.y * d.y + d.z * d.z + d.w * d.w;
}
