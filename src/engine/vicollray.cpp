// srs/VICollRay: a segment used for collision queries.
#include "vicollray.h"

VICollRay::VICollRay()
{
}

float VICollRay::GetHitTime()
{
    return hitTime;
}

float VICollRay::GetHitDistance()
{
    return hitTime * length;
}

VIVect3 &VICollRay::GetHitNormal()
{
    return hitNormal;
}

VIVect3 VICollRay::GetHitPoint()
{
    return delta * hitTime + p0;
}

int VICollRay::Precalc()
{
    delta = p1;
    delta -= p0;
    dir = delta;
    length = dir.Magnitude();
    if (length != 0.0f) {
        invLength = 1.0f / length;
        dir *= invLength;
    } else {
        invLength = 0.0f;
    }
    return 0;
}

int VICollRay::Init(const VIVect3 &a, const VIVect3 &b)
{
    p0 = a;
    p1 = b;
    Precalc();
    hitTime = 1.0f;
    hitNormal.Set(0.0f, 0.0f, 0.0f);
    hitIndex = -1;
    origin = dir;
    return 0;
}
