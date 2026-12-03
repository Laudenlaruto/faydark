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

// NONMATCHING: 9/117 identical (59/117 aligned), size 0x190 vs 0x1d4. Retail copies the x/y/z of each transformed vector
// through pointers at `sp+4`/`sp+8` (addu with constant offsets) and keeps a second zeroed VIVect4 live across the calls;
// ours uses plain member copies.
#ifdef NONMATCHING
int VICollRay::Init(const VICollRay &ray, const VIMatrix44 &m)
{
    VIVect4 t, d;
    t = ray.p0 * m;
    p0.x = t.x;
    p0.y = t.y;
    p0.z = t.z;
    t = ray.p1 * m;
    p1.x = t.x;
    p1.y = t.y;
    p1.z = t.z;
    t.x = ray.origin.x;
    t.y = ray.origin.y;
    t.z = ray.origin.z;
    t.w = 0.0f;
    d = t * m;
    d.Normalize();
    origin.x = d.x;
    origin.y = d.y;
    origin.z = d.z;
    Precalc();
    hitTime = ray.hitTime;
    hitIndex = ray.hitIndex;
    hitNormal = ray.hitNormal;
    return 0;
}
#endif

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
