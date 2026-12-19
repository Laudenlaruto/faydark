// Boat::doMyUniqueForces (unit main/Boat), on its own.
#include "gameobject.h"
#include "creature.h"
#include "math3d.h"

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
int Boat::doMyUniqueForces()
{
    Point3 ofs;
    ofs.x = 0.0f;
    ofs.y = 191.0f;
    ofs.z = 0.0f;
    Matrix33 m = orient;
    matRot(&m, 2, (short)(f320 * 0.005555555224f * 57.29578f));
    Point3 force;
    force.x = -m.m[3] * (f2E4 * 1216.0f);
    force.y = -m.m[4] * (f2E4 * 1216.0f);
    force.z = -m.m[5] * (f2E4 * 1216.0f);
    accumForceAndTorque(&ofs, &force, 0);
    if (f2E4 != 0.0f && !(frameNm & 3)) {
        Point3 v;
        do {
            v.x = eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            v.y = eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            v.z = eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        Point3 p;
        p.x = pos.x + v.x * 60.0f;
        p.y = pos.y + v.y * 60.0f;
        p.z = pos.z + 0.0f;
        worldPerturbWater(world, p, 400.0f, 24.0f);
    }
    return 1;
}
#endif
