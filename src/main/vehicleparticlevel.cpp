// Vehicle::getParticleVelocity (unit main/Vehicle), on its own: the shared Vehicle header does not carry these fields.
// NONMATCHING draft, 25/75 aligned, same size +4: retail keeps the cross-product temporaries in a different order/registers.
#ifdef NONMATCHING
#include "math3d.h"

extern const float D_004821A4;

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x45C - 0x1C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 velocity;            // 0x4A4
    Point3 spin;                // 0x4B0

    Point3 getParticleVelocity(Point3 *at);
};

// Velocity of the body at a world point: linear velocity plus spin x (point - centre), scaled.
Point3 Vehicle::getParticleVelocity(Point3 *at)
{
    Point3 r;
    r.x = (at->x - pos.x) * D_004821A4;
    r.y = (at->y - pos.y) * D_004821A4;
    r.z = (at->z - pos.z) * D_004821A4;
    Point3 w;
    matTransform(&w, &orient, &spin);
    Point3 c;
    c.x = w.y * r.z - w.z * r.y;
    c.y = w.z * r.x - w.x * r.z;
    c.z = w.x * r.y - w.y * r.x;
    Point3 out;
    out = c;
    out.x = out.x + velocity.x;
    out.y = out.y + velocity.y;
    out.z = out.z + velocity.z;
    return out;
}
#endif
