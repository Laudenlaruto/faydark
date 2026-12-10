// Vehicle::impulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 77/176 aligned, same size (0x2c8): the stack layout matches, but retail keeps the velocity in s2 and the
// relative-position pointer in s4 (we swap them) and loads the pool scale after the two subtractions, so the float scheduling differs.
#ifdef NONMATCHING
#include "math3d.h"

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x2A0 - 0x1C];
    float mass;                 // 0x2A0
    char pad2A4[0x45C - 0x2A4];
    Matrix33 orient;            // 0x45C
    char pad480[0x4C8 - 0x480];
    Point3 invInertia;          // 0x4C8
    void backup();
    void addImpulse(Point3 *f, Point3 *at, int apply);
    int impulse(Point3 *at, Point3 *vel, Point3 *normal, float bounce, int keepBackup, int flat);
};

// Applies the impulse of a hit at `at` with the given normal, bouncing by `bounce`. Returns 0 if the bodies were separating.
int Vehicle::impulse(Point3 *at, Point3 *vel, Point3 *normal, float bounce, int keepBackup, int flat)
{
    Point3 n;
    Point3 a;
    Point3 rel;
    Point3 out;
    Point3 c;
    Point3 b;
    float k = -(bounce + 1.0f);
    n.x = normal->x * k;
    n.y = normal->y * k;
    n.z = normal->z * k;
    if (flat)
        n.z = 0.0f;
    float d = n.x * vel->x + n.y * vel->y + n.z * vel->z;
    if (d < 0.0f)
        return 0;
    Point3 *p = &pos;
    Point3 *r = &rel;
    r->x = (at->x - p->x) * 0.02564102411f;
    r->y = (at->y - p->y) * 0.02564102411f;
    r->z = at->z - p->z;
    if (flat)
        r->z = 0.0f;
    else
        r->z *= 0.02564102411f;
    c.x = r->y * vel->z - r->z * vel->y;
    c.y = r->z * vel->x - r->x * vel->z;
    c.z = r->x * vel->y - r->y * vel->x;
    n = c;
    matUntransform(&a, &orient, &n);
    a.x *= invInertia.x;
    a.y *= invInertia.y;
    a.z *= invInertia.z;
    matTransform(&n, &orient, &a);
    b.x = n.y * r->z - n.z * r->y;
    b.y = n.z * r->x - n.x * r->z;
    b.z = n.x * r->y - n.y * r->x;
    a = b;
    float m = mass + (a.x * vel->x + a.y * vel->y + a.z * vel->z);
    float s = d / m;
    out.x = vel->x * s;
    out.y = vel->y * s;
    out.z = vel->z * s;
    if (!keepBackup)
        backup();
    addImpulse(&out, r, 1);
    return 1;
}
#endif
