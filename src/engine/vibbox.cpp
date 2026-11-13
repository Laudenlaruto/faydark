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

#ifdef NONMATCHING
// 11/43, 4 bytes short: same tests; ours copies `this` into a2 first, retail uses a0 throughout.
// The sphere lies wholly outside one of the box's faces (1), so it can be culled.
int VIBBox::CullIntersect(const VISphere &s) const
{
    if (s.r < min[0] - s.c[0]) return 1;
    if (s.r < min[1] - s.c[1]) return 1;
    if (s.r < min[2] - s.c[2]) return 1;
    if (s.r < s.c[0] - max.x) return 1;
    if (s.r < s.c[1] - max.y) return 1;
    if (s.r < s.c[2] - max.z) return 1;
    return 0;
}
#endif

// The 8 corners.
int VIBBox::Store(VIVect3 *corners) const
{
    corners[0][0] = min[0]; corners[0][1] = min[1]; corners[0][2] = min[2];
    corners[1][0] = max[0]; corners[1][1] = min[1]; corners[1][2] = min[2];
    corners[2][0] = max[0]; corners[2][1] = min[1]; corners[2][2] = max[2];
    corners[3][0] = min[0]; corners[3][1] = min[1]; corners[3][2] = max[2];
    corners[4][0] = min[0]; corners[4][1] = max[1]; corners[4][2] = min[2];
    corners[5][0] = max[0]; corners[5][1] = max[1]; corners[5][2] = min[2];
    corners[6][0] = max[0]; corners[6][1] = max[1]; corners[6][2] = max[2];
    corners[7][0] = min[0]; corners[7][1] = max[1]; corners[7][2] = max[2];
    return 0;
}

// The 6 face planes, normals pointing out of the box.
int VIBBox::StoreOutward(VIPlane *planes) const
{
    planes[0].n.Set(-1.0f, 0.0f, 0.0f); planes[0].d = min.x;
    planes[1].n.Set(1.0f, 0.0f, 0.0f);  planes[1].d = -max.x;
    planes[2].n.Set(0.0f, -1.0f, 0.0f); planes[2].d = min.y;
    planes[3].n.Set(0.0f, 1.0f, 0.0f);  planes[3].d = -max.y;
    planes[4].n.Set(0.0f, 0.0f, -1.0f); planes[4].d = min.z;
    planes[5].n.Set(0.0f, 0.0f, 1.0f);  planes[5].d = -max.z;
    return 0;
}

// The 6 face planes, normals pointing into the box.
int VIBBox::StoreInward(VIPlane *planes) const
{
    planes[0].n.Set(1.0f, 0.0f, 0.0f);  planes[0].d = -min.x;
    planes[1].n.Set(-1.0f, 0.0f, 0.0f); planes[1].d = max.x;
    planes[2].n.Set(0.0f, 1.0f, 0.0f);  planes[2].d = -min.y;
    planes[3].n.Set(0.0f, -1.0f, 0.0f); planes[3].d = max.y;
    planes[4].n.Set(0.0f, 0.0f, 1.0f);  planes[4].d = -min.z;
    planes[5].n.Set(0.0f, 0.0f, -1.0f); planes[5].d = max.z;
    return 0;
}

#ifdef NONMATCHING
// 24/79, 20 bytes short: d stays in the frame and the tests branch as retail's (operator[] on both sides of the
// ?: keeps GCC from folding them into max.s); retail rebuilds the 0.0 for every component of the first pass.
// Squared distance from p to the box (0 inside).
float VIBBox::DistanceSquared(const VIVect3 &p) const
{
    VIVect3 d(0.0f, 0.0f, 0.0f);
    float t;

    t = min[0] - p[0]; d[0] = d[0] < t ? t : d[0];
    t = min[1] - p[1]; d[1] = d[1] < t ? t : d[1];
    t = min[2] - p[2]; d[2] = d[2] < t ? t : d[2];
    t = p[0] - max.x; d[0] = d[0] < t ? t : d[0];
    t = p[1] - max.y; d[1] = d[1] < t ? t : d[1];
    t = p[2] - max.z; d[2] = d[2] < t ? t : d[2];
    return d.x * d.x + d.y * d.y + d.z * d.z;
}
#endif

#ifdef NONMATCHING
// DistanceSquared inlined (retail repeats its body), then compared with the radius: matches with it.
int VIBBox::Intersects(const VISphere &s) const
{
    return DistanceSquared(s.c) < s.r * s.r;
}
#endif
