// srs/VIBBox: the Snowblind engine's axis-aligned bounding box.
#include "vimath.h"

#ifdef NONMATCHING
// 1/40, 0x13c vs 0xa0: retail computes each corner in registers with one store per component; ours keeps the
// operator temporaries in memory. The expression shape (temporaries, a member Scale helper?) is not found yet.
// Scales the box about the sum of its corners (as retail computes it: min + max, not the centre).
void VIBBox::Scale(float s)
{
    VIVect3 c = min + max;
    min = (min - c) * s + c;
    max = (max - c) * s + c;
}
#endif

#ifdef NONMATCHING
// 51/56, same size: only the order of the first loads differs (retail loads min.z before max.x).
void VIBBox::Scale(const VIVect3 &s)
{
    VIVect3 c = min + max;
    min -= c;
    min *= s;
    min += c;
    max -= c;
    max *= s;
    max += c;
}
#endif

void VIBBox::Union(const VIBBox &b)
{
    min[0] = b.min[0] < min[0] ? b.min[0] : min[0];
    min[1] = b.min[1] < min[1] ? b.min[1] : min[1];
    min[2] = b.min[2] < min[2] ? b.min[2] : min[2];
    max[0] = b.max[0] < max[0] ? max[0] : b.max[0];
    max[1] = b.max[1] < max[1] ? max[1] : b.max[1];
    max[2] = b.max[2] < max[2] ? max[2] : b.max[2];
}

void VIBBox::Union(const VIBBox &a, const VIBBox &b)
{
    min[0] = b.min[0] < a.min[0] ? b.min[0] : a.min[0];
    min[1] = b.min[1] < a.min[1] ? b.min[1] : a.min[1];
    min[2] = b.min[2] < a.min[2] ? b.min[2] : a.min[2];
    max[0] = b.max[0] < a.max[0] ? a.max[0] : b.max[0];
    max[1] = b.max[1] < a.max[1] ? a.max[1] : b.max[1];
    max[2] = b.max[2] < a.max[2] ? a.max[2] : b.max[2];
}

#ifdef NONMATCHING
// 57/65, 4 bytes over: the final test (retail reuses the max pointers and keeps max.z in $f2).
// The overlap of a and b; 0 when they do not overlap.
int VIBBox::Intersect(const VIBBox &a, const VIBBox &b)
{
    min[0] = b.min[0] < a.min[0] ? a.min[0] : b.min[0];
    min[1] = b.min[1] < a.min[1] ? a.min[1] : b.min[1];
    min[2] = b.min[2] < a.min[2] ? a.min[2] : b.min[2];
    max[0] = b.max[0] < a.max[0] ? b.max[0] : a.max[0];
    max[1] = b.max[1] < a.max[1] ? b.max[1] : a.max[1];
    max[2] = b.max[2] < a.max[2] ? b.max[2] : a.max[2];
    if (max[0] >= min[0] && max[1] >= min[1] && max[2] >= min[2])
        return 1;
    return 0;
}
#endif

int VIBBox::Contains(const VIVect3 &p) const
{
    if (p[0] >= min[0] && p[1] >= min[1] && p[2] >= min[2] && p[0] <= max[0] && p[1] <= max[1] && p[2] <= max[2])
        return 1;
    return 0;
}

int VIBBox::Intersects(const VIBBox &b) const
{
    if (min.x > b.max.x || max.x < b.min.x || min.y > b.max.y || max.y < b.min.y || min.z > b.max.z ||
        max.z < b.min.z)
        return 0;
    return 1;
}

VIVect3 VIBBox::Size() const
{
    return VIVect3(max.x - min.x, max.y - min.y, max.z - min.z);
}

VIVect3 VIBBox::Center() const
{
    return VIVect3((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f, (min.z + max.z) * 0.5f);
}

int VIBBox::Init(int n, VIVect3 *points)
{
    for (int i = 0; i < n; i++)
        Bound(i == 0, points[i]);
    return 0;
}

// Grows the box to hold p (the first point sets it).
void VIBBox::Bound(int first, const VIVect3 &p)
{
    if (!first) {
        min.Min(p);
        max.Max(p);
    } else {
        min = p;
        max = p;
    }
}
