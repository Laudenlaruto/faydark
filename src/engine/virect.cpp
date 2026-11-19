// srs/VIRect: the Snowblind engine's 2-D integer rectangle (VIBRect with ints).
#include "vimath.h"

// Scales the rectangle about the sum of its corners (as VIBRect::Scale).
void VIRect::Scale(int s)
{
    VIVect2I c = min + max;
    min.ScaleAbout(c, s);
    max.ScaleAbout(c, s);
}

void VIRect::Scale(const VIVect2I &s)
{
    VIVect2I c = min + max;
    min.ScaleAbout(c, s);
    max.ScaleAbout(c, s);
}

void VIRect::Union(const VIRect &b)
{
    min[0] = b.min[0] < min[0] ? b.min[0] : min[0];
    min[1] = b.min[1] < min[1] ? b.min[1] : min[1];
    max[0] = max[0] > b.max[0] ? max[0] : b.max[0];
    max[1] = max[1] > b.max[1] ? max[1] : b.max[1];
}

void VIRect::Union(const VIRect &a, const VIRect &b)
{
    min[0] = a.min[0] > b.min[0] ? b.min[0] : a.min[0];
    min[1] = a.min[1] > b.min[1] ? b.min[1] : a.min[1];
    max[0] = a.max[0] > b.max[0] ? a.max[0] : b.max[0];
    max[1] = a.max[1] > b.max[1] ? a.max[1] : b.max[1];
}

#ifdef NONMATCHING
// 16/35, same size: the final test is retail's (`max[0] < min[0]` early return, then `!(max[1] < min[1])` as slt/sltiu);
// left: the order of the address computations and loads of the min/max selects (see VIBBox::Intersect).
int VIRect::Intersect(const VIRect &a, const VIRect &b)
{
    min[0] = b.min[0] < a.min[0] ? a.min[0] : b.min[0];
    min[1] = b.min[1] < a.min[1] ? a.min[1] : b.min[1];
    max[0] = b.max[0] < a.max[0] ? b.max[0] : a.max[0];
    max[1] = b.max[1] < a.max[1] ? b.max[1] : a.max[1];
    if (max[0] < min[0])
        return 0;
    return !(max[1] < min[1]);
}
#endif

int VIRect::Contains(const VIVect2I &p) const
{
    if (p[0] >= min[0] && p[1] >= min[1] && p[0] <= max[0] && p[1] <= max[1])
        return 1;
    return 0;
}

int VIRect::Intersects(const VIRect &b) const
{
    if (min.x > b.max.x || max.x < b.min.x || min.y > b.max.y || max.y < b.min.y)
        return 0;
    return 1;
}

// The 4 corners. As in retail, every corner gets min.y (max.y is never used).
int VIRect::Store(VIVect2I *corners) const
{
    corners[0][0] = min[0]; corners[0][1] = min[1];
    corners[1][0] = max[0]; corners[1][1] = min[1];
    corners[2][0] = max[0]; corners[2][1] = min[1];
    corners[3][0] = min[0]; corners[3][1] = min[1];
    return 0;
}

#ifdef NONMATCHING
// 9/39, 4 bytes over: d stays in the frame as retail's; the slt/movz pairs come out in another order.
int VIRect::DistanceSquared(const VIVect2I &p) const
{
    VIVect2I d(0, 0);
    int t;

    t = min[0] - p[0]; d[0] = d[0] < t ? t : d[0];
    t = min[1] - p[1]; d[1] = d[1] < t ? t : d[1];
    t = p[0] - max.x; d[0] = d[0] < t ? t : d[0];
    t = p[1] - max.y; d[1] = d[1] < t ? t : d[1];
    return d.x * d.x + d.y * d.y;
}

// Grows the rectangle to hold p (the first point sets it).
#endif

void VIRect::Bound(int first, const VIVect2I &p)
{
    if (!first) {
        min.Min(p);
        max.Max(p);
    } else {
        min = p;
        max = p;
    }
}

VIVect2I VIRect::Size() const
{
    return VIVect2I(max.x - min.x + 1, max.y - min.y + 1);
}

int VIRect::Area()
{
    return (max.x - min.x + 1) * (max.y - min.y + 1);
}

VIVect2I VIRect::Center() const
{
    return VIVect2I((min.x + max.x) >> 1, (min.y + max.y) >> 1);
}
