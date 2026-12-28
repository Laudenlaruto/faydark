// Vehicle::doSuspension (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

struct Quat {
    float v[4];
};
void quatToMat(Matrix33 *m, Quat *q);

static inline void clear(Point3 *v)
{
    v->z = v->y = v->x = 0.0f;
}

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
    float load[8];              // 0x2A4
    float prevLoad[8];          // 0x2C4
    char pad2E4[0x3E8 - 0x2E4];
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

    // startGuessForce, stopGuessForce and queryGuessPosition (stubs13.cpp), written out here
    void startGuess()
    {
        savedVel = vel;
        savedSpin = spin;
        savedPos = pos;
        savedQuat = quat;
        clear(&force);
        clear(&torque);
    }
    void stopGuess()
    {
        getNewRotAndPos(&force, &torque, 1.0f / 60.0f, 0, 1);
        trialPos = pos;
        trialOrient = orient;
        vel = savedVel;
        spin = savedSpin;
        pos = savedPos;
        quat = savedQuat;
        quatToMat(&orient, &quat);
    }
    void guessPosition(Point3 *out, Point3 *local)
    {
        matTransform(out, &trialOrient, local);
        add(out, &trialPos);
    }
};

// Computes each wheel's spring force, takes a trial step to see where the wheels end up, then applies the corrected forces.
void Vehicle::doSuspension()
{
    float spring[8];
    float next[8];
    Point3 t;
    Point3 w;
    Point3 r;
    Point3 up;
    int i;
    startGuess();
    for (i = 0; i < wheelCount; i++) {
        float x = load[i];
        if (x != 0.0f) {
            float *ray = wheelRay[i];
            spring[i] = x * -ray[1];
            if (!f860) {
                float d = x - prevLoad[i];
                float k = ray[2];
                if (x < prevLoad[i])
                    k *= ray[3];
                spring[i] = spring[i] + d * 60.0f * -k;
            }
            scaled(&t, &down, spring[i]);
            accumForceAndTorque(&local[i], &t, 1);
        } else {
            spring[i] = 0.0f;
        }
    }
    stopGuess();
    set(&up, -trialOrient.m[6], -trialOrient.m[7], -trialOrient.m[8]);
    for (i = 0; i < wheelCount; i++) {
        if (spring[i] != 0.0f) {
            guessPosition(&w, &local[i]);
            sub(&r, &w, &contact[i]);
            next[i] = load[i] + dot(up, r) / (*wheelRay[i] * 39.0f);
        } else {
            next[i] = 0.0f;
        }
    }
    for (i = 0; i < wheelCount; i++) {
        if (load[i] != 0.0f || next[i] != 0.0f) {
            float *ray = wheelRay[i];
            float s = next[i] * -ray[1];
            if (!f860) {
                float speed = (next[i] - prevLoad[i]) * 60.0f;
                float k = ray[2];
                if (next[i] < prevLoad[i])
                    k *= ray[3];
                s = s + speed * -k;
            }
            scaled(&t, &down, (s + spring[i]) * 0.5f);
            accumForceAndTorque(&local[i], &t, 0);
        }
    }
}
