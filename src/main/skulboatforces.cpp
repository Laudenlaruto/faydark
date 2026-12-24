// SkulBoat::doMyUniqueForces (unit main/Boat), on its own.
#include "gameobject.h"
#include "creature.h"
#include "math3d.h"
#include "vec.h"
#include "insphere.h"

void matRot(Matrix33 *m, int axis, short ang);

class Vehicle : public GameObject {
public:
    char pad4C[0x2E4 - 0x4C];
    float f2E4;
    char pad2E8[0x320 - 0x2E8];
    float f320;
    char pad324[0x45C - 0x324];
    Matrix33 orient;
    char pad480[0x4A4 - 0x480];
    Point3 f4A4;
    void accumForceAndTorque(Point3 *ofs, Point3 *force, int second);
};

class SkulBoat : public Vehicle {
public:
    int doMyUniqueForces();
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 62/173 aligned, size 0x2b4 vs 0x294: the angle and force constants are copied from Boat's draft, and the water kick is guessed from m2c.
// The skull boat's engine push, plus a random splash while it moves.
#endif


// A copy of a, scaled.
static inline Point3 times(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }

// How long *p is.
static inline float vecLength(Point3 *p) { return sqrtf(p->x * p->x + p->y * p->y + p->z * p->z); }

int SkulBoat::doMyUniqueForces()
{
    Point3 force;
    Point3 ofs(0.0f, 191.0f, 0.0f);
    Matrix33 m = orient;
    matRot(&m, 2, (short)(-f320 / 180.0f * 32767.0f));
    force.x = -m.m[3] * (f2E4 * 2671.0f);
    force.y = -m.m[4] * (f2E4 * 2671.0f);
    force.z = -m.m[5] * (f2E4 * 2671.0f);
    accumForceAndTorque(&ofs, &force, 0);
    if (vecLength(&f4A4) > 0.0f) {
        Point3 d = times(randomPoint(this), 80.0f);
        d.z = -30.0f;
        worldPerturbWater(world, pos + d, 400.0f, 48.0f);
    }
    return 1;
}
