// Vehicle::impulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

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
    Point3 r;
    Point3 out;
    float k = -(bounce + 1.0f);
    n.x = normal->x * k;
    n.y = normal->y * k;
    n.z = normal->z * k;
    if (flat)
        n.z = 0.0f;
    float d = dot(n, *vel);
    if (d < 0.0f)
        return 0;
    sub(&r, at, &pos);
    r.x *= 1.0f / 39.0f;
    r.y *= 1.0f / 39.0f;
    if (flat)
        r.z = 0.0f;
    else
        r.z *= 1.0f / 39.0f;
    cross(&n, &r, vel);
    matUntransform(&a, &orient, &n);
    scale(&a, &invInertia);
    matTransform(&n, &orient, &a);
    cross(&a, &n, &r);
    float s = d / (mass + dot(a, *vel));
    scaled(&out, vel, s);
    if (!keepBackup)
        backup();
    addImpulse(&out, &r, 1);
    return 1;
}
