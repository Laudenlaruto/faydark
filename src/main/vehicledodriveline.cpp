// Vehicle::doDriveline (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

extern "C" double sqrt(double);
extern "C" double acos(double);
extern "C" float sqrtf(float);

class GameObject {
public:
    unsigned short eRand();
};
struct ParticleDef;
extern ParticleDef slideDustParticle;
extern ParticleDef slideDustParticleDark;
extern ParticleDef slideDustParticleBig;
extern ParticleDef slideDustParticleBigDark;
extern ParticleDef lavaGoopParticle;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *angle, float f);

class Wheel {
public:
    char pad000[0x168];
    float rpm;                  // 0x168
    float spin;                 // 0x16C
    char pad170[0x178 - 0x170];
    float radius;               // 0x178
    float f17C;                 // 0x17C
    char pad180[0x184 - 0x180];
    int driven;                 // 0x184
    int sliding;                // 0x188
    char pad18C[0x190 - 0x18C];
    Point3 axle;                // 0x190
    Point3 heading;             // 0x19C
};

struct Engine {
    float ratio;                // 0x00
    float maxRpm;               // 0x04
    char pad08[0x38 - 0x08];
    float grip;                 // 0x38
};
struct Tyre {
    float f00;
    float friction;             // 0x04
};

class Vehicle {
public:
    char pad000[0x2A4];
    float wheelLoad[4];         // 0x2A4: per wheel, nonzero while it carries weight
    char pad2B4[0x2E4 - 0x2B4];
    float f2E4;                 // 0x2E4
    char pad2E8[0x2EC - 0x2E8];
    float throttle;             // 0x2EC: the engine's speed
    char pad2F0[0x2F4 - 0x2F0];
    float inertia;              // 0x2F4
    char pad2F8[0x300 - 0x2F8];
    float patchLimit[4];        // 0x300: per wheel, the largest force it can pass to the ground
    char pad310[0x334 - 0x310];
    float f334;                 // 0x334
    float lastRpm;              // 0x338
    char pad33C[0x364 - 0x33C];
    float f364;                 // 0x364
    float slideFactor;          // 0x368
    char pad36C[0x38C - 0x36C];
    float torqueFactor;         // 0x38C
    float gearRatio;            // 0x390
    char pad394[0x3B0 - 0x394];
    float f3B0;                 // 0x3B0
    float f3B4;                 // 0x3B4
    char pad3B8[0x3E8 - 0x3B8];
    int wheelCount;             // 0x3E8
    char pad3EC[0x41C - 0x3EC];
    Wheel *wheels[8];           // 0x41C
    char pad43C[0x45C - 0x43C];
    Point3 axisX;               // 0x45C: the rows of the orientation
    Point3 axisY;               // 0x468
    Point3 axisZ;               // 0x474
    char pad480[0x5A0 - 0x480];
    Point3 contact[4];          // 0x5A0: per wheel, where it touches the ground
    char pad5D0[0x600 - 0x5D0];
    Point3 local[4];            // 0x600
    char pad630[0x66C - 0x630];
    Point3 wheelAxis[4];        // 0x66C: per wheel, the way it rolls
    char pad69C[0x6CC - 0x69C];
    Point3 normal[4];           // 0x6CC: per wheel, the ground's normal
    char pad6FC[0x72C - 0x6FC];
    Point3 wheelVelocity[4];    // 0x72C
    char pad75C[0x804 - 0x75C];
    Engine *engine;             // 0x804
    Tyre *tyres[4];             // 0x808
    char pad818[0x868 - 0x818];
    int reverse;                // 0x868
    void doDifferential();
    float getEngineTorque();
    float scalePatchLimit(int wheel, Point3 *dir);
    void accumForceAndTorque(Point3 *at, Point3 *force, int a);
    void doDriveline();
};

static inline double dabs(double d)
{
    if (d < 0.0)
        d = -d;
    return d;
}

static inline Point3 operator-(const Point3 &a) { return Point3(-a.x, -a.y, -a.z); }

static inline void normalize(Point3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

#define RAND ((GameObject *)this)->eRand()

// The wheels' grip and the way each rolls, the engine's speed from the driven wheels, then the friction and drive force of each wheel with
// its dust and lava particles, and what is left for the engine to speed up.
void Vehicle::doDriveline()
{
    Point3 roll;
    Point3 force;
    Point3 slip;
    int i;
    float f;
    float grip = engine->grip * (3.0f / 26.0f) * f364;
    for (i = 0; i < wheelCount; i++) {
        if (wheelLoad[i] != 0.0f) {
            patchLimit[i] = wheelLoad[i] * tyres[i]->friction * grip;
            Point3 w(wheels[i]->axle.x, wheels[i]->axle.y, wheels[i]->axle.z);
            float lean = 90.0f - (float)(acos(dabs(dot(normal[i], w))) * 57.2948f);
            f = 0.4f / engine->grip;
            if (lean < f3B4 * f)
                lean = 0.0f;
            if (f3B0 * f < lean)
                lean = f3B0 * f;
            float left = 1.0f - (float)sqrt(lean / (f3B0 * f));
            if (left > 1.0f)
                left = 1.0f;
            patchLimit[i] *= left;
            Point3 back(-wheels[i]->heading.x, -wheels[i]->heading.y, -wheels[i]->heading.z);
            cross(&w, &normal[i], &back);
            normalize(&w);
            cross(&wheelAxis[i], &w, &normal[i]);
            normalize(&wheelAxis[i]);
        } else {
            patchLimit[i] = 0.0f;
            set(&wheelAxis[i], 0.0f, 0.0f, 0.0f);
        }
    }

    float rpm = 0.0f;
    float driven = 0.0f;
    for (i = 0; i < wheelCount; i++) {
        if (wheels[i]->driven && wheelLoad[i] != 0.0f) {
            driven += 1.0f;
            rpm += wheels[i]->rpm * (engine->ratio / gearRatio);
        }
    }
    if (reverse)
        rpm = -rpm;
    if (driven != 0.0f)
        rpm /= driven;
    else
        rpm = lastRpm;
    if (rpm < 0.0f)
        rpm = 0.0f;
    if (rpm > engine->maxRpm)
        rpm = engine->maxRpm;
    f = rpm - lastRpm;
    throttle += f;
    if (throttle < 0.0f)
        throttle = 0.0f;
    if (throttle > engine->maxRpm)
        throttle = engine->maxRpm;
    lastRpm = rpm;

    doDifferential();
    float torque = torqueFactor * getEngineTorque();
    float given = 0.0f;
    float used = 0.0f;
    for (i = 0; i < wheelCount; i++) {
        if (wheelLoad[i] == 0.0f)
            continue;
        Point3 along(normal[i].x, normal[i].y, normal[i].z);
        along *= dot(normal[i], wheelVelocity[i]);
        slip = wheelVelocity[i] - along;
        roll = wheelAxis[i] * (-(wheels[i]->spin * wheels[i]->f17C) * (1.0f / 60.0f));
        force = -(slip + roll) * patchLimit[i];
        if (wheels[i]->driven) {
            f = torque / f334;
            if (reverse)
                f = -f;
            given += f;
            force += wheelAxis[i] * (f * (engine->ratio / gearRatio) * (1.0f / wheels[i]->radius));
        }
        patchLimit[i] *= scalePatchLimit(i, &force);
        if (wheels[i]->sliding)
            patchLimit[i] *= slideFactor;
        float length = sqrtf(dot(force, force));
        if (length > patchLimit[i]) {
            Point3 dir = force * (1.0f / patchLimit[i]);
            Point3 at = contact[i];
            normalize(&force);
            force *= patchLimit[i];
            if (!wheels[i]->sliding) {
                dir *= -0.25f;
                at.x += (int)(RAND % 12u) - 6;
                at.y += (int)(RAND % 12u) - 6;
                at.z += (int)(RAND % 12u) - 6;
                if (length > patchLimit[i] * 8.0f) {
                    if (RAND & 1)
                        P_AddParticle(&slideDustParticleBigDark, &at, &dir, 0.0f);
                    else
                        P_AddParticle(&slideDustParticleBig, &at, &dir, 0.0f);
                } else {
                    if (RAND & 1)
                        P_AddParticle(&slideDustParticleDark, &at, &dir, 0.0f);
                    else
                        P_AddParticle(&slideDustParticle, &at, &dir, 0.0f);
                }
            }
        }
        if (wheels[i]->sliding && f2E4 > 0.25f && (i == 1 || i == 2)) {
            f = throttle * 0.005f;
            if (reverse)
                f = -f;
            for (int n = 0; n < 3; n++) {
                Point3 vel;
                set(&vel, wheels[i]->heading.x * f, wheels[i]->heading.y * f, wheels[i]->heading.z * f);
                vel.x += (RAND * (1.0f / 65536.0f) * 2.0f - 1.0f) * 10.0f;
                vel.y += (RAND * (1.0f / 65536.0f) * 2.0f - 1.0f) * 10.0f;
                vel.z = RAND * (1.0f / 65536.0f) * 20.0f + 10.0f;
                float side = (RAND * (1.0f / 65536.0f) - 0.5f) * 2.0f * 12.0f;
                float up = RAND * (1.0f / 65536.0f) * 12.0f;
                Point3 at = contact[i];
                Point3 step;
                set(&step, axisY.x * side, axisY.y * side, axisY.z * side);
                at += step;
                Point3 rise;
                set(&rise, axisZ.x * up, axisZ.y * up, axisZ.z * up);
                at += rise;
                P_AddParticle(&lavaGoopParticle, &at, &vel, 0.0f);
            }
        }
        if (wheels[i]->driven)
            used += dot(force, wheelAxis[i]) / (engine->ratio / gearRatio) / (1.0f / wheels[i]->radius);
        accumForceAndTorque(&local[i], &force, 0);
    }

    float before = throttle;
    float change = (given - used) / (inertia * f334) * 150.0f * (1.0f / 60.0f);
    if (reverse)
        throttle -= change;
    else
        throttle += change;
    if (used != 0.0f) {
        if (change > 1.0f && before < rpm && throttle > rpm)
            throttle = rpm;
        if (change < -1.0f && throttle < rpm)
            throttle = rpm;
    }
    if (throttle < 0.0f)
        throttle = 0.0f;
    if (throttle > engine->maxRpm)
        throttle = engine->maxRpm;
}
