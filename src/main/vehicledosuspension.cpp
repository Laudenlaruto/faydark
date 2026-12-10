// Vehicle::doSuspension (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft: spring and damper per wheel, a trial integration step to see where the wheels would end up, the state put back,
// then the corrected spring forces applied; the saved copies and loop shapes follow retail, scheduling and registers do not.
#ifdef NONMATCHING
#include "math3d.h"

struct Quat {
    float v[4];
};
void quatToMat(Matrix33 *m, Quat *q);
extern const float D_004821D0;

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x260 - 0x1C];
    Point3 savedVel;            // 0x260
    Point3 savedPos;            // 0x26C
    Point3 savedSpin;           // 0x278
    Point3 trialPos;            // 0x284
    char pad290[0x2A4 - 0x290];
    float load[4];              // 0x2A4
    char pad2B4[0x2C4 - 0x2B4];
    float prevLoad[4];          // 0x2C4
    char pad2D4[0x3E8 - 0x2D4];
    int wheelCount;             // 0x3E8
    char pad3EC[0x43C - 0x3EC];
    Quat quat;                  // 0x43C
    Quat savedQuat;             // 0x44C
    Matrix33 orient;            // 0x45C
    Matrix33 trialOrient;       // 0x480
    Point3 vel;                 // 0x4A4
    Point3 spin;                // 0x4B0
    char pad4BC[0x594 - 0x4BC];
    Point3 down;                // 0x594
    Point3 contact[4];          // 0x5A0
    char pad5D0[0x600 - 0x5D0];
    Point3 local[4];            // 0x600
    char pad630[0x7E0 - 0x630];
    Point3 force;               // 0x7E0
    Point3 torque;              // 0x7EC
    char pad7F8[0x808 - 0x7F8];
    float *wheelRay[4];         // 0x808
    char pad818[0x860 - 0x818];
    int f860;                   // 0x860
    void accumForceAndTorque(Point3 *at, Point3 *force, int a);
    void getNewRotAndPos(Point3 *force, Point3 *torque, float dt, int a, int b);
    void doSuspension();
};

// Computes each wheel's spring force, takes a trial step to see where the wheels end up, then applies the corrected forces.
void Vehicle::doSuspension()
{
    float spring[4];
    Point3 t;
    Point3 w;
    Point3 r;
    Point3 up;
    savedVel = vel;
    savedSpin = spin;
    savedPos = pos;
    savedQuat = quat;
    force.x = 0.0f;
    force.y = 0.0f;
    force.z = 0.0f;
    torque.x = 0.0f;
    torque.y = 0.0f;
    torque.z = 0.0f;
    for (int i = 0; i < wheelCount; i++) {
        float x = load[i];
        if (x == 0.0f) {
            spring[i] = 0.0f;
            continue;
        }
        float *ray = wheelRay[i];
        spring[i] = x * -ray[1];
        if (!f860) {
            float d = x - prevLoad[i];
            float k = ray[2];
            if (x < prevLoad[i])
                k = k * ray[3];
            spring[i] = spring[i] + d * 60.0f * -k;
        }
        t.x = down.x * spring[i];
        t.y = down.y * spring[i];
        t.z = down.z * spring[i];
        accumForceAndTorque(&local[i], &t, 1);
    }
    getNewRotAndPos(&force, &torque, D_004821D0, 0, 1);
    trialPos = pos;
    trialOrient = orient;
    quatToMat(&orient, &quat);
    vel = savedVel;
    spin = savedSpin;
    pos = savedPos;
    quat = savedQuat;
    up.x = -trialOrient.m[6];
    up.y = -trialOrient.m[7];
    up.z = -trialOrient.m[8];
    float next[4];
    for (int i = 0; i < wheelCount; i++) {
        if (spring[i] == 0.0f) {
            next[i] = 0.0f;
            continue;
        }
        matTransform(&w, &trialOrient, &local[i]);
        w.x += trialPos.x;
        w.y += trialPos.y;
        w.z += trialPos.z;
        r.x = w.x - contact[i].x;
        r.y = w.y - contact[i].y;
        r.z = w.z - contact[i].z;
        next[i] = load[i] + (up.x * r.x + up.y * r.y + up.z * r.z) / (*wheelRay[i] * 39.0f);
    }
    for (int i = 0; i < wheelCount; i++) {
        if (load[i] == 0.0f && next[i] == 0.0f)
            continue;
        float *ray = wheelRay[i];
        float s = next[i] * -ray[1];
        if (!f860) {
            float d = next[i] - prevLoad[i];
            float k = ray[2];
            if (next[i] < prevLoad[i])
                k = k * ray[3];
            s = s + d * 60.0f * -k;
        }
        float m = (s + spring[i]) * 0.5f;
        t.x = down.x * m;
        t.y = down.y * m;
        t.z = down.z * m;
        accumForceAndTorque(&local[i], &t, 0);
    }
}
#endif
