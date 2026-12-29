// VIRaster::CalcHitColor: the color where a line hits a triangle, from the colors of its corners. The classes are partial.
#define VIPLANE_CTOR
#include "vimath.h"

struct VIColor32 {
    unsigned char r, g, b, a;
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F &operator=(const VIColor32 &c)
    {
        r = c.r * (1.0f / 255.0f);
        g = c.g * (1.0f / 255.0f);
        b = c.b * (1.0f / 255.0f);
        a = c.a * (1.0f / 255.0f);
        return *this;
    }
    float &operator[](int i) { return (&r)[i]; }
};

static inline void Sub(VIVect3 &to, const VIVect3 &from, const VIVect3 &less)
{
        to.Set(from.x - less.x, from.y - less.y, from.z - less.z);
}

class VIPickSegment {
public:
    VIVect3 GetHitPoint();

    char pad0[0x4C];
    VIColor32F color;           // 0x4C
};

class VIRaster {
public:
    int CalcHitColor(VIPickSegment &segment, VIVect3 &a, VIVect3 &b, VIVect3 &c, VIColor32 &colorA, VIColor32 &colorB, VIColor32 &colorC);
};

#ifdef NONMATCHING
// 317/382 without registers. In retail the address of v gets no register: segment (s6) is allocated before colorB (s7) and colorC (fp), which takes
// 8 counted uses of segment where this has 7, and the address of plane is used three times (s1) where this has two. Tried: 300 forms of the
// differences, of v and of the rows, 288 of the colour's stores.
int VIRaster::CalcHitColor(VIPickSegment &segment, VIVect3 &a, VIVect3 &b, VIVect3 &c, VIColor32 &colorA, VIColor32 &colorB, VIColor32 &colorC)
{
    VIVect3 d;
    VIVect3 v;
    VIPlane plane;
    VIMatrix33 m;
    VIMatrix33 inverse;
    VIVect3 hit;
    VIColor32F ca, cb, cc;
    VIVect3 red, green, blue, alpha;

    hit = segment.GetHitPoint();
    Sub(d, b, a);
    m.row[0][0] = d[0];
    m.row[1][0] = d[1];
    m.row[2][0] = d[2];
    Sub(d, c, a);
    m.row[0].y = d.x;
    m.row[1].y = d.y;
    m.row[2].y = d.z;
    if (plane(a, b, c)) {
        m.row[0].z = plane.n.x;
        m.row[1].z = plane.n.y;
        m.row[2].z = plane.n.z;
        if (inverse.Invert(m) >= 0) {
            ca = colorA;
            cb = colorB;
            cc = colorC;
            v.Set(cb[0] - ca[0], cc[0] - ca[0], 0.0f);
            red = v * inverse;
            v.Set(cb[1] - ca[1], cc[1] - ca[1], 0.0f);
            green = v * inverse;
            v.Set(cb[2] - ca[2], cc[2] - ca[2], 0.0f);
            blue = v * inverse;
            v.Set(cb[3] - ca[3], cc[3] - ca[3], 0.0f);
            alpha = v * inverse;
            Sub(d, hit, a);
            segment.color[0] = ca[0] + d.Dot(red);
            segment.color[1] = ca[1] + d.Dot(green);
            segment.color[2] = ca[2] + d.Dot(blue);
            segment.color[3] = ca[3] + d.Dot(alpha);
            return 1;
        }
    }
    segment.color = colorA;
    return 0;
}
#endif
