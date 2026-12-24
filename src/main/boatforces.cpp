// Boat::doMyUniqueForces (unit main/Boat), on its own.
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
    void accumForceAndTorque(Point3 *ofs, Point3 *force, int second);
};

class Boat : public Vehicle {
public:
    int doMyUniqueForces();
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 63/166 aligned, size 0x298 vs 0x268: retail copies the matrix and sums the random vector differently.
#endif


// A copy of a, scaled.
static inline Point3 times(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }

int Boat::doMyUniqueForces()
{
    Point3 force;
    Point3 ofs(0.0f, 191.0f, 0.0f);
    Matrix33 m = orient;
    matRot(&m, 2, (short)(f320 / 180.0f * 32767.0f));
    force.x = -m.m[3] * (f2E4 * 1216.0f);
    force.y = -m.m[4] * (f2E4 * 1216.0f);
    force.z = -m.m[5] * (f2E4 * 1216.0f);
    accumForceAndTorque(&ofs, &force, 0);
    if (f2E4 != 0.0f && !(frameNm & 3)) {
        Point3 d = times(randomPoint(this), 60.0f);
        d.z = 0.0f;
        worldPerturbWater(world, pos + d, 400.0f, 24.0f);
    }
    return 1;
}
