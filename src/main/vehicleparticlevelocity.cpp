// Vehicle::getParticleVelocity (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// Written as a free function over the ABI's hidden result pointer (named by its mangled symbol): retail stores into the
// caller's result directly, and a by-value V3 return here keeps a local copy.
#include "math3d.h"

extern const float D_004821A4;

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
};

V3 *vehicleParticleVelocity(V3 *out, Vehicle *o, Point3 *at) __asm__("getParticleVelocity__7VehicleP6Point3");

// Velocity of the point `at` on the body: the linear part plus the spin crossed with the offset from the centre.
V3 *vehicleParticleVelocity(V3 *out, Vehicle *o, Point3 *at)
{
    V3 d, r, s, c;
    V3 *rp = &r;
    V3 *t;
    float tx, ty, tz;
    float dx = at->x - o->pos.x;
    float dy = at->y - o->pos.y;
    float dz = at->z - o->pos.z;
    d.x = dx * D_004821A4;
    d.y = dy * D_004821A4;
    d.z = dz * D_004821A4;
    matTransform((Point3 *)rp, &o->orient, (Point3 *)&o->spin);
    t = &o->lastPos;
    tx = t->x;
    ty = t->y;
    tz = t->z;
    c.x = rp->y * d.z - rp->z * d.y;
    c.y = rp->z * d.x - rp->x * d.z;
    c.z = rp->x * d.y - rp->y * d.x;
    V3 *sp = &s;
    s = c;
    out->x = sp->x + tx;
    out->y = s.y + ty;
    out->z = s.z + tz;
    return out;
}
