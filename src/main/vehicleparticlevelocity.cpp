// Vehicle::getParticleVelocity (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                     // 0x10
    char pad01C[0x45C - 0x1C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 lastPos;                 // 0x4A4
    Point3 spin;                    // 0x4B0 (angular velocity, world units)
    Point3 getParticleVelocity(Point3 *at);
};

// Velocity of the point `at` on the body: the linear part plus the spin crossed with the offset from the centre (in metres).
Point3 Vehicle::getParticleVelocity(Point3 *at)
{
    Point3 d;
    set(&d, (at->x - pos.x) * 0.025641025f, (at->y - pos.y) * 0.025641025f, (at->z - pos.z) * 0.025641025f);
    Point3 r;
    matTransform(&r, &orient, &spin);
    Point3 s;
    cross(&s, &r, &d);
    return s + lastPos;
}
