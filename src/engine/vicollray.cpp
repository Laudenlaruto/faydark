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

// NONMATCHING: 77/194 aligned, size 0x2f4 vs 0x308; retail starts n from hitNormal's loads before the dot product and
// schedules the adds differently (VIVect3 operators are worse: size 0x388). Slides the ray along the surface it hit (hitNormal): `v` is projected
// off the normal, the result and the ray's direction are made perpendicular and the rest of the segment is re-aimed
// from the hit point; returns 1 when it did.
#ifdef NONMATCHING
int VICollRay::Skitter(VIVect3 &v)
{
    int result = 0;
    VIVect3 d, n;
    if (hitTime < 1.0f) {
        n = hitNormal;
        float k = -(v.x * hitNormal.x + v.y * hitNormal.y + v.z * hitNormal.z);
        n.x += v.x * k;
        n.y += v.y * k;
        n.z += v.z * k;
        if (n.Normalize()) {
            d = origin;
            k = -(n.x * origin.x + n.y * origin.y + n.z * origin.z);
            d.x += n.x * k;
            d.y += n.y * k;
            d.z += n.z * k;
            if (d.Normalize()) {
                d.x += n.x * 0.01f;
                d.y += n.y * 0.01f;
                d.z += n.z * 0.01f;
                if (d.Normalize()) {
                    k = -(v.x * d.x + v.y * d.y + v.z * d.z);
                    d.x += v.x * k;
                    d.y += v.y * k;
                    d.z += v.z * k;
                    float t = (1.0f - hitTime) * (d.x * origin.x + d.y * origin.y + d.z * origin.z) * length;
                    if (t > 0.0f) {
                        result = 1;
                        VIVect3 hit = GetHitPoint();
                        p0 = hit;
                        p1.x = d.x * t;
                        p1.y = d.y * t;
                        p1.z = d.z * t;
                        p1 += p0;
                        Precalc();
                        hitTime = 1.0f;
                        hitIndex = -1;
                        hitNormal.Set(0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
    }
    return result;
}
#endif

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
