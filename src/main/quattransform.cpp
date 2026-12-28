// quatTransform (main/evalHermite3D), on its own.
#include "math3d.h"
#include "gameobject.h"
#include "body.h"           // Quat
#include "vec.h"

#ifdef NONMATCHING
// 109 of 113, same size: q * v * conjugate(q); retail works out the products of the first multiplication in another order. It returns out.
// *out = a * b.
inline void quatMultiply(Quat *out, const Quat *a, const Quat *b)
{
    Quat r;
    r.w = a->w * b->w - (a->x * b->x + a->y * b->y + a->z * b->z);
    r.x = a->w * b->x + b->w * a->x + (a->y * b->z - a->z * b->y);
    r.y = a->w * b->y + b->w * a->y + (a->z * b->x - a->x * b->z);
    r.z = a->w * b->z + b->w * a->z + (a->x * b->y - a->y * b->x);
    *out = r;
}

// Turns the vector `v` by `q`: q * v * conjugate(q).
Point3 *quatTransform(Point3 *out, Quat *q, Point3 *v)
{
    Quat back;
    back.x = -q->x;
    back.y = -q->y;
    back.z = -q->z;
    back.w = q->w;
    Quat p;
    p.x = v->x;
    p.y = v->y;
    p.z = v->z;
    p.w = 0.0f;
    quatMultiply(&p, q, &p);
    quatMultiply(&p, &p, &back);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    return out;
}
#endif
