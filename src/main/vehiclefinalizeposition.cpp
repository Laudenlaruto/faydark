// Vehicle::finalizePosition (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 134/284 aligned, size 0x470 vs 0x45c: layout and call order match, the frame is 288 against 272 (one Point3 temp
// too many) and the loops keep different pointers in saved registers than retail (this+12*i walkers, hoisted constants).
#ifdef NONMATCHING
#include "math3d.h"

class GameObject;
void objectUpdateInGrid(GameObject *o);
extern int frameNm;
extern const float D_004821BC;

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
    float speedSq;              // 0x348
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
    Point3 dd;
    Point3 hit;
    Point3 c;
    Point3 v;
    Point3 p;
    Point3 t;
    Point3 s;
    Point3 d;
    Point3 *wp = wheelPos;
    char *b = (char *)this;
    for (int i = 0; i < wheelCount; i++, b += 12) {
        Point3 *w = (Point3 *)(b + 0x534);
        matTransform(w, &orient, (Point3 *)(b + 0x4D4));
        w->x += pos.x;
        *(float *)(b + 0x538) += pos.y;
        *(float *)(b + 0x53C) += pos.z;
    }
    down.x = -orient.m[6];
    down.y = -orient.m[7];
    down.z = -orient.m[8];
    objectUpdateInGrid((GameObject *)this);
    int o = 0x6C0;
    for (int i = 0; i < wheelCount; i++, o += 12) {
        float r = rayHit(&wp[i], &down, *wheelRay[i] * 39.0f, &hit);
        int found = r != D_004821BC;
        prevLoad[i] = load[i];
        load[i] = 0;
        if (found) {
            if (r < 1.0f) {
                if (r < load[i]) {
                    v = getParticleVelocity(&wp[i]);
                    c = v;
                    if (impulse(&wp[i], &hit, &c, 0.5f, 0, 0))
                        return 1;
                }
                load[i] = 1.0f - r;
                *(float *)((char *)&wp[i] + 0x198) = hit.x;
                *(float *)((char *)&wp[i] + 0x19C) = hit.y;
                *(float *)((char *)this + o + 0x14) = hit.z;
            }
        }
    }
    for (int i = 0; i < wheelCount; i++) {
        float k = 1.0f - load[i];
        Point3 s;
        s.x = down.x * k;
        s.y = down.y * k;
        s.z = down.z * k;
        float len = *wheelRay[i] * 39.0f;
        t.x = s.x * len;
        t.y = s.y * len;
        t.z = s.z * len;
        p.x = wp[i].x + t.x;
        p.y = wp[i].y + t.y;
        p.z = wp[i].z + t.z;
        contact[i] = p;
        d.x = contact[i].x - pos.x;
        d.y = contact[i].y - pos.y;
        d.z = contact[i].z - pos.z;
        dd = d;
        matUntransform(&local[i], &orient, &dd);
        Point3 w = getParticleVelocity(&contact[i]);
        wheelVelocity[i] = w;
        wheels[i]->FinalizePosition();
    }
    resolveCreatureCollisions();
    Point3 *vp = &vel;
    float sq = vp->x * vp->x + vp->y * vp->y + vp->z * vp->z;
    float z = 0.0f;
    speedSq = sq;
    if (sq < z)
        speedSq = z;
    lastFrame = frameNm;
    return 0;
}
#endif
