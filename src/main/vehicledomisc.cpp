// Vehicle::doMisc (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft: gravity, wheel and seat forces, then the lava steam particles; the control flow follows retail, the register
// allocation and the particle block's scheduling have not been worked on.
#ifdef NONMATCHING
#include "math3d.h"

class GameObject {
public:
    int eRand();
};
struct ParticleDef;
extern ParticleDef lavaSteamParticle;
extern Point3 nullp;
extern int frameNm;
extern const float D_004821C8;
extern const float D_004821CC;
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *angle, float f);

class Wheel {
public:
    char pad000[0x188];
    int f188;                   // 0x188
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x29C - 0x1C];
    float f29C;                 // 0x29C
    char pad2A0[0x2E4 - 0x2A0];
    float f2E4;                 // 0x2E4
    char pad2E8[0x36C - 0x2E8];
    float f36C;                 // 0x36C
    float f370;                 // 0x370
    char pad374[0x3BC - 0x374];
    int driver;                 // 0x3BC
    char pad3C0[0x3D0 - 0x3C0];
    int seatCount;              // 0x3D0
    char pad3D4[0x3D8 - 0x3D4];
    int seatLoad[4];            // 0x3D8
    int wheelCount;             // 0x3E8
    char pad3EC[0x414 - 0x3EC];
    int f414;                   // 0x414
    char pad418[0x41C - 0x418];
    Wheel *wheels[4];           // 0x41C
    char pad42C[0x45C - 0x42C];
    Matrix33 orient;            // 0x45C
    char pad480[0x600 - 0x480];
    Point3 local[4];            // 0x600
    char pad630[0x72C - 0x630];
    Point3 wheelVelocity[4];    // 0x72C
    char pad75C[0x860 - 0x75C];
    int f860;                   // 0x860
    int f864;                   // 0x864
    char pad868[0x878 - 0x868];
    int smokeCount;             // 0x878
    struct Smoke {
        Point3 a;               // 0x87C
        Point3 b;               // 0x888
    } smoke[1];
    void accumForceAndTorque(Point3 *at, Point3 *force, int a);
    void getSeatPosition(int seat, Point3 *out);
    Point3 getParticleVelocity(Point3 *at);
    void doMisc();
};

// Applies gravity, the wheel forces and the seat loads, then spawns the lava steam particles.
void Vehicle::doMisc()
{
    Point3 force;
    Point3 seat;
    Point3 local2;
    if (!(f414 & 1)) {
        force.x = 0.0f;
        force.y = 0.0f;
        force.z = f29C * -10.0f;
        accumForceAndTorque(&nullp, &force, 0);
    }
    if (!f860) {
        for (int i = 0; i < wheelCount; i++) {
            float k = wheels[i]->f188 ? f370 : f36C;
            k = k * D_004821C8 * f29C;
            force.x = wheelVelocity[i].x * k;
            force.y = wheelVelocity[i].y * k;
            force.z = wheelVelocity[i].z * k;
            accumForceAndTorque(&local[i], &force, 0);
        }
    }
    for (int i = 0; i < seatCount; i++) {
        if (seatLoad[i]) {
            getSeatPosition(i, &seat);
            matUntransform(&local2, &orient, &seat);
            force.x = 0.0f;
            force.y = 0.0f;
            force.z = (float)-seatLoad[i] * D_004821CC;
            accumForceAndTorque(&local2, &force, 0);
            seatLoad[i] = 0;
        }
    }
    if (!smokeCount)
        return;
    if (driver == -1 && !f864)
        return;
    int on = 0;
    float rate = 0.0f;
    if (f2E4 == 1.0f) {
        on = 1;
        rate = (float)((GameObject *)this)->eRand() * (1.0f / 65536.0f) * 10.0f + 5.0f;
    } else if (f2E4 == 0.0f && frameNm % 7 == 0) {
        on = 1;
        rate = (float)((GameObject *)this)->eRand() * (1.0f / 65536.0f) * 25.0f + 5.0f;
    }
    for (int i = 0; i < smokeCount; i++) {
        if (!on || frameNm % smokeCount != i)
            continue;
        Point3 at;
        Point3 vel;
        Point3 rnd;
        matTransform(&at, &orient, &smoke[i].a);
        at.x += pos.x;
        at.y += pos.y;
        at.z += pos.z;
        matTransform(&vel, &orient, &smoke[i].b);
        vel.x *= rate;
        vel.y *= rate;
        vel.z *= rate;
        do {
            rnd.x = (float)((GameObject *)this)->eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            rnd.y = (float)((GameObject *)this)->eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            rnd.z = (float)((GameObject *)this)->eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
        } while (1.0f < rnd.x * rnd.x + rnd.y * rnd.y + rnd.z * rnd.z);
        rnd.x *= 4.0f;
        rnd.y *= 4.0f;
        rnd.z *= 4.0f;
        vel.x += rnd.x;
        vel.y += rnd.y;
        vel.z += rnd.z;
        Point3 pv = getParticleVelocity(&at);
        vel.x += pv.x;
        vel.y += pv.y;
        vel.z += pv.z;
        P_AddParticle(&lavaSteamParticle, &at, &vel, 0.0f);
    }
}
#endif
