// srs/VIBRect: the Snowblind engine's 2-D float rectangle (VIBBox in two dimensions).
#include "vimath.h"

// Scales the rectangle about the sum of its corners (as retail computes it: min + max, not the centre).
void VIBRect::Scale(float s)
{
    VIVect2 c = min + max;
    min.ScaleAbout(c, s);
    max.ScaleAbout(c, s);
}

#ifdef NONMATCHING
// 36/38, same size: retail loads min.x, min.y before max.x (ours min.x, max.x); as VIBBox::Scale(VIVect3).
void VIBRect::Scale(const VIVect2 &s)
{
    VIVect2 c = min + max;
    min.ScaleAbout(c, s);
    max.ScaleAbout(c, s);
}
#endif

void VIBRect::Union(const VIBRect &b)
{
    min[0] = b.min[0] < min[0] ? b.min[0] : min[0];
    min[1] = b.min[1] < min[1] ? b.min[1] : min[1];
    max[0] = b.max[0] < max[0] ? max[0] : b.max[0];
    max[1] = b.max[1] < max[1] ? max[1] : b.max[1];
}

void VIBRect::Union(const VIBRect &a, const VIBRect &b)
{
    min[0] = b.min[0] < a.min[0] ? b.min[0] : a.min[0];
    min[1] = b.min[1] < a.min[1] ? b.min[1] : a.min[1];
    max[0] = b.max[0] < a.max[0] ? a.max[0] : b.max[0];
    max[1] = b.max[1] < a.max[1] ? a.max[1] : b.max[1];
}

#ifdef NONMATCHING
// 42/44, 4 bytes over: the tests are retail's `c.lt.s` + `bc1t`; the return-0 tail differs as in VIBBox::Intersect.
// The overlap of a and b; 0 when they do not overlap.
int VIBRect::Intersect(const VIBRect &a, const VIBRect &b)
{
    min[0] = b.min[0] < a.min[0] ? a.min[0] : b.min[0];
    min[1] = b.min[1] < a.min[1] ? a.min[1] : b.min[1];
    max[0] = b.max[0] < a.max[0] ? b.max[0] : a.max[0];
    max[1] = b.max[1] < a.max[1] ? b.max[1] : a.max[1];
    if (max[0] < min[0] || max[1] < min[1])
        return 0;
    return 1;
}
#endif

int VIBRect::Contains(const VIVect2 &p) const
{
    if (p[0] >= min[0] && p[1] >= min[1] && p[0] <= max[0] && p[1] <= max[1])
        return 1;
    return 0;
}

int VIBRect::Intersects(const VIBRect &b) const
{
    if (min.x > b.max.x || max.x < b.min.x || min.y > b.max.y || max.y < b.min.y)
        return 0;
    return 1;
}

// The 4 corners. As in retail, every corner gets min.y (max.y is never used).
int VIBRect::Store(VIVect2 *corners) const
{
    corners[0][0] = min[0]; corners[0][1] = min[1];
    corners[1][0] = max[0]; corners[1][1] = min[1];
    corners[2][0] = max[0]; corners[2][1] = min[1];
    corners[3][0] = min[0]; corners[3][1] = min[1];
    return 0;
}

#ifdef NONMATCHING
// 18/50, 4 bytes short: as VIBBox::DistanceSquared (the zero re-materialised per component in retail).
// Squared distance from p to the rectangle (0 inside).
float VIBRect::DistanceSquared(const VIVect2 &p) const
{
    VIVect2 d(0.0f, 0.0f);
    float t;

    t = min[0] - p[0]; d[0] = d[0] < t ? t : d[0];
    t = min[1] - p[1]; d[1] = d[1] < t ? t : d[1];
    t = p[0] - max.x; d[0] = d[0] < t ? t : d[0];
    t = p[1] - max.y; d[1] = d[1] < t ? t : d[1];
    return d.x * d.x + d.y * d.y;
}
#endif

// Grows the rectangle to hold p (the first point sets it).
void VIBRect::Bound(int first, const VIVect2 &p)
{
    if (!first) {
        min.Min(p);
        max.Max(p);
    } else {
        min = p;
        max = p;
    }
}

// The 4 corners (every one has min.y, as in Store) through the matrix: each is (x, y, 1), multiplied, and its x and y kept.
int VIBRect::Transform(const VIMatrix33 &m, VIVect2 *c) const
{
    VIVect3 v;
    v[0] = min[0]; v[1] = min[1]; v[2] = 1.0f;
    v = v * m;
    c[0][0] = v[0]; c[0][1] = v[1];
    v[0] = max[0]; v[1] = min[1]; v[2] = 1.0f;
    v = v * m;
    c[1][0] = v[0]; c[1][1] = v[1];
    v[0] = max[0]; v[1] = min[1]; v[2] = 1.0f;
    v = v * m;
    c[2][0] = v[0]; c[2][1] = v[1];
    v[0] = min[0]; v[1] = min[1]; v[2] = 1.0f;
    v = v * m;
    c[3][0] = v[0]; c[3][1] = v[1];
    return 0;
}

VIVect2 VIBRect::Size()
{
    return VIVect2(max.x - min.x, max.y - min.y);
}

VIVect2 VIBRect::Center() const
{
    return VIVect2((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f);
}
