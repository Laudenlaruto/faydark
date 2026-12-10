// Vehicle::accumForceAndTorque (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 51/117 aligned, 0x14 bytes smaller (0x1c0 vs 0x1d4): the stack layout matches, but retail keeps the vehicle in
// s0, the f pointer in s1, the flag in s2 and the force in s3, and we allocate those saved registers in another order.
#ifdef NONMATCHING
#include "math3d.h"

class Vehicle {
public:
    char pad000[0x45C];
    Matrix33 orient;            // 0x45C
    char pad480[0x7C8 - 0x480];
    Point3 torqueA;             // 0x7C8
    Point3 forceA;              // 0x7D4
    Point3 forceB;              // 0x7E0
    Point3 torqueB;             // 0x7EC
    void accumForceAndTorque(Point3 *ofs, Point3 *force, int second);
};

// Adds a force applied at `ofs` (in world units) to one of the two force/torque accumulators.
void Vehicle::accumForceAndTorque(Point3 *ofs, Point3 *force, int second)
{
    Point3 r;
    Point3 torque;
    Point3 f;
    Point3 scaled;
    Point3 t;
    Point3 *fp = &f;
    Point3 *sp = &scaled;
    sp->x = ofs->x * 0.02564102411f;
    sp->y = ofs->y * 0.02564102411f;
    sp->z = ofs->z * 0.02564102411f;
    *fp = *sp;
    matUntransform(&r, &orient, force);
    t.x = fp->y * r.z - fp->z * r.y;
    t.y = fp->z * r.x - fp->x * r.z;
    t.z = fp->x * r.y - fp->y * r.x;
    Point3 *tp = &torque;
    *tp = t;
    if (second) {
        forceB.x += force->x;
        forceB.y += force->y;
        forceB.z += force->z;
        torqueB.x += tp->x;
        torqueB.y += tp->y;
        torqueB.z += tp->z;
    } else {
        forceA.x += force->x;
        forceA.y += force->y;
        forceA.z += force->z;
        torqueA.x += tp->x;
        torqueA.y += tp->y;
        torqueA.z += tp->z;
    }
}
#endif
