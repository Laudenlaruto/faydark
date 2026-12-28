// Vehicle::getParticleVelocity (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// GCC 2.96's named return value (`return out`) stores into the caller's result directly, as retail does.
#include "math3d.h"


struct V3 {
    float x, y, z;
};

class Vehicle {
public:
    char pad000[0x10];
    V3 pos;                     // 0x10
    char pad01C[0x45C - 0x1C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    V3 lastPos;                 // 0x4A4
    V3 spin;                    // 0x4B0 (angular velocity, world units)
    V3 getParticleVelocity(Point3 *at);
};

#ifdef NONMATCHING
// FAKEMATCH: it matched as a free function over the hidden result pointer, named `getParticleVelocity__7VehicleP6Point3`
// by an asm label. As the member it is, 73/74 aligned: $f1/$f2 swapped in the first cross-product term.
// Velocity of the point `at` on the body: the linear part plus the spin crossed with the offset from the centre.
V3 Vehicle::getParticleVelocity(Point3 *at) return out
{
    V3 d, r, s, c;
    V3 *rp = &r;
    V3 *t;
    float tx, ty, tz;
    float dx = at->x - pos.x;
    float dy = at->y - pos.y;
    float dz = at->z - pos.z;
    d.x = dx * 0.025641025f;
    d.y = dy * 0.025641025f;
    d.z = dz * 0.025641025f;
    matTransform((Point3 *)rp, &orient, (Point3 *)&spin);
    t = &lastPos;
    tx = t->x;
    ty = t->y;
    tz = t->z;
    float ry = rp->y;
    float rz = rp->z;
    c.x = ry * d.z - rz * d.y;
    c.y = rp->z * d.x - rp->x * d.z;
    c.z = rp->x * d.y - rp->y * d.x;
    V3 *sp = &s;
    s = c;
    out.x = sp->x + tx;
    out.y = s.y + ty;
    out.z = s.z + tz;
}
#endif
