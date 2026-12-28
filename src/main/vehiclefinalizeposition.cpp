// Vehicle::finalizePosition (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

class GameObject;
void objectUpdateInGrid(GameObject *o);
extern int frameNm;

inline float length(const Point3 &v) { return __builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

class Wheel {
public:
    void FinalizePosition();
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x2A4 - 0x1C];
    float load[4];              // 0x2A4: how hard each wheel presses on the ground
    char pad2B4[0x2C4 - 0x2B4];
    float prevLoad[4];          // 0x2C4
    char pad2D4[0x348 - 0x2D4];
    float speed;                // 0x348
    char pad34C[0x3E8 - 0x34C];
    int wheelCount;             // 0x3E8
    char pad3EC[0x41C - 0x3EC];
    Wheel *wheels[4];           // 0x41C
    char pad42C[0x45C - 0x42C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 vel;                 // 0x4A4
    char pad4B0[0x4D4 - 0x4B0];
    Point3 wheelOffset[4];      // 0x4D4
    char pad504[0x534 - 0x504];
    Point3 wheelPos[4];         // 0x534
    char pad564[0x594 - 0x564];
    Point3 down;                // 0x594
    Point3 contact[4];          // 0x5A0
    char pad5D0[0x600 - 0x5D0];
    Point3 local[4];            // 0x600
    char pad630[0x6CC - 0x630];
    Point3 hitPoint[4];         // 0x6CC
    char pad6FC[0x72C - 0x6FC];
    Point3 wheelVelocity[4];    // 0x72C
    char pad75C[0x808 - 0x75C];
    float *wheelRay[4];         // 0x808
    char pad818[0x870 - 0x818];
    int lastFrame;              // 0x870
    float rayHit(Point3 *from, Point3 *dir, float len, Point3 *out);
    Point3 getParticleVelocity(Point3 *at);
    int impulse(Point3 *at, Point3 *normal, Point3 *vel, float k, int a, int b);
    void resolveCreatureCollisions();
    int finalizePosition();
};

// Puts the wheels in the world, casts a ray down from each, bounces the body off the ground it hits and records each wheel's load
// and velocity. Returns 1 if an impulse was applied at once, else 0.
int Vehicle::finalizePosition()
{
    Point3 rel;
    Point3 hit;
    Point3 v;
    for (int i = 0; i < wheelCount; i++) {
        matTransform(&wheelPos[i], &orient, &wheelOffset[i]);
        wheelPos[i] += pos;
    }
    down.x = -orient.m[6];
    down.y = -orient.m[7];
    down.z = -orient.m[8];
    objectUpdateInGrid((GameObject *)this);
    int i;
    for (i = 0; i < wheelCount; i++) {
        float r = rayHit(&wheelPos[i], &down, *wheelRay[i] * 39.0f, &hit);
        int found = r != -9999.0f;
        prevLoad[i] = load[i];
        load[i] = 0.0f;
        if (found) {
            if (r < 1.0f) {
                if (r < load[i]) {
                    r = load[i];
                    v = getParticleVelocity(&wheelPos[i]);
                    if (impulse(&wheelPos[i], &hit, &v, 0.5f, 0, 0))
                        return 1;
                }
                load[i] = 1.0f - r;
                hitPoint[i].x = hit.x;
                hitPoint[i].y = hit.y;
                hitPoint[i].z = hit.z;
            }
        }
    }
    for (i = 0; i < wheelCount; i++) {
        contact[i] = wheelPos[i] + down * (1.0f - load[i]) * (*wheelRay[i] * 39.0f);
        rel = contact[i] - pos;
        matUntransform(&local[i], &orient, &rel);
        wheelVelocity[i] = getParticleVelocity(&contact[i]);
        wheels[i]->FinalizePosition();
    }
    resolveCreatureCollisions();
    speed = length(vel);
    if (speed < 0.0f)
        speed = 0.0f;
    lastFrame = frameNm;
    return 0;
}
