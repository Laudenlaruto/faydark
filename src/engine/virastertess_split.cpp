// VIRasterTess::Split: one polygon to the part before a plane and the part behind it.
#include "virastertess.h"

#ifdef NONMATCHING
// 412/421: the registers of `front` and `in` are the other way round, and three temporaries.
static inline void Mix(VIVect2 &out, const VIVect2 &from, const VIVect2 &to, float t)
{
    out.x = from.x + (to.x - from.x) * t;
    out.y = from.y + (to.y - from.y) * t;
}

static inline void Mix(VIVect3 &out, const VIVect3 &from, const VIVect3 &to, float t)
{
    out.x = from.x + (to.x - from.x) * t;
    out.y = from.y + (to.y - from.y) * t;
    out.z = from.z + (to.z - from.z) * t;
}

static inline void Mix(VIColor32F &out, const VIColor32F &from, const VIColor32F &to, float t)
{
    out.r = from.r + (to.r - from.r) * t;
    out.g = from.g + (to.g - from.g) * t;
    out.b = from.b + (to.b - from.b) * t;
    out.a = from.a + (to.a - from.a) * t;
}

inline void VITessVertex::Interpolate(const VITessVertex &from, const VITessVertex &to, float t)
{
    Mix(position, from.position, to.position, t);
    Mix(normal, from.normal, to.normal, t);
    Mix(uv, from.uv, to.uv, t);
    Mix(color, from.color, to.color, t);
}

static inline float Distance(const VIPlane &plane, const VIVect3 &v) { float d = v.Dot(plane.n); d += plane.d; return d; }

int VIRasterTess::Split(int count, VITessVertex *in, VIPlane &plane, int &frontCount, VITessVertex *front, int &backCount, VITessVertex *back)
{
    VITessVertex *last = &in[count - 1];
    float lastDistance = Distance(plane, last->position);

    frontCount = 0;
    backCount = 0;
    while (count) {
        float distance = Distance(plane, in->position);
        if (lastDistance > 0.0f) {
            *front = *last;
            front++;
            frontCount++;
        } else if (lastDistance < 0.0f) {
            *back = *last;
            back++;
            backCount++;
        } else {
            *front = *last;
            front++;
            frontCount++;
            *back = *last;
            back++;
            backCount++;
        }
        if (lastDistance < 0.0f && distance > 0.0f) {
            float t = lastDistance / (lastDistance - distance);
            front->Interpolate(*last, *in, t);
            *back = *front;
            front++;
            back++;
            frontCount++;
            backCount++;
        } else if (distance < 0.0f && lastDistance > 0.0f) {
            float t = distance / (distance - lastDistance);
            front->Interpolate(*in, *last, t);
            *back = *front;
            front++;
            back++;
            frontCount++;
            backCount++;
        }
        last = in;
        lastDistance = distance;
        in++;
        count--;
    }
    return 0;
}
#endif
