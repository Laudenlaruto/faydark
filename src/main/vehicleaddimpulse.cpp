// Vehicle::addImpulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"

class Vehicle {
public:
    char pad000[0x2A0];
    float invMass;              // 0x2A0
    char pad2A4[0x45C - 0x2A4];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 vel;                 // 0x4A4
    Point3 spin;                // 0x4B0
    char pad4BC[0x4C8 - 0x4BC];
    Point3 invInertia;          // 0x4C8
    char pad4D4[0x860 - 0x4D4];
    int forced;                 // 0x860
    void addImpulse(Point3 *f, Point3 *at, int apply);
};

// Adds the impulse f applied at `at` (relative to the centre) to the velocity and the spin.
void Vehicle::addImpulse(Point3 *f, Point3 *at, int apply)
{
    Point3 n;
    Point3 w;
    Point3 c;
    Point3 *v = &vel;
    float m = invMass;
    v->x += f->x * m;
    v->y += f->y * m;
    v->z += f->z * m;
    c.x = at->y * f->z - at->z * f->y;
    c.y = at->z * f->x - at->x * f->z;
    c.z = at->x * f->y - at->y * f->x;
    n = c;
    matUntransform(&w, &orient, &n);
    Point3 *pw = &w;
    Point3 *i = &invInertia;
    pw->x *= i->x;
    pw->y *= i->y;
    pw->z *= i->z;
    forced = 1;
    Point3 *s = &spin;
    s->x += pw->x;
    s->y += pw->y;
    s->z += pw->z;
}
