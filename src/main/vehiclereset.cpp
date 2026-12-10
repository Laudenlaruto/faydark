// Vehicle::Reset (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 71/136 aligned, 0xC bytes smaller (0x22c vs 0x240): retail keeps the 0.0f in $f20 across the calls and uses
// a 0x90 frame with an extra Point3 temp stored on the stack; we rematerialise the zero and use a 0x70 frame.
#ifdef NONMATCHING
#include "math3d.h"
#include "body.h"

extern int frameNm;

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void matToQuaternion(Quat *q, Matrix34 *m);
void quatToMat(Matrix33 *m, Quat *q);

// What a kind of vehicle is like (one 0x40-byte entry per kind).
struct VehicleSpec {
    float f00;
    float f04;
    char pad08[0x30 - 0x08];
    float f30;
    char pad34[0x40 - 0x34];
};
extern VehicleSpec allVehicleSpecs[];

class Wheel {
public:
    char pad000[0x17C];
    float f17C;                 // 0x17C
    char pad180[0x184 - 0x180];
    int driven;                 // 0x184
    void Reset();
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x6C - 0x1C];
    char f6C;                   // 0x6C
    char f6D;
    char f6E;
    char pad6F[0x2A4 - 0x6F];
    float suspension[8];        // 0x2A4
    char pad2C4[0x2E4 - 0x2C4];
    float f2E4;                 // 0x2E4
    float f2E8;                 // 0x2E8
    float f2EC;                 // 0x2EC
    float f2F0;                 // 0x2F0
    float f2F4;                 // 0x2F4
    float f2F8;                 // 0x2F8
    char pad2FC[0x320 - 0x2FC];
    float f320;                 // 0x320
    char pad324[0x328 - 0x324];
    float f328;                 // 0x328
    char pad32C[0x334 - 0x32C];
    float drivenWheels;         // 0x334
    char pad338[0x340 - 0x338];
    float f340;                 // 0x340
    char pad344[0x350 - 0x344];
    float f350;                 // 0x350
    char pad354[0x390 - 0x354];
    float f390;                 // 0x390
    char pad394[0x3B8 - 0x394];
    float f3B8;                 // 0x3B8
    char pad3BC[0x3E8 - 0x3BC];
    int wheelCount;             // 0x3E8
    char pad3EC[0x404 - 0x3EC];
    int f404;                   // 0x404
    int f408;                   // 0x408
    int f40C;                   // 0x40C
    int f410;                   // 0x410
    char pad414[0x418 - 0x414];
    unsigned short heading;     // 0x418
    char pad41A[0x41C - 0x41A];
    Wheel *wheels[8];           // 0x41C
    Quat quat;                  // 0x43C
    char pad44C[0x45C - 0x44C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 velocity;            // 0x4A4
    Point3 spin;                // 0x4B0
    char pad4BC[0x660 - 0x4BC];
    Point3 start;               // 0x660
    char pad66C[0x804 - 0x66C];
    VehicleSpec *spec;          // 0x804
    char pad808[0x868 - 0x808];
    int f868;                   // 0x868
    char pad86C[0x870 - 0x86C];
    int resetFrame;             // 0x870
    void refreshSettings();
    void Reset(int kind);
};

// Puts the vehicle back at its start: still, facing its start heading, wheels reset, tuned from its spec.
void Vehicle::Reset(int kind)
{
    VehicleSpec *s = &allVehicleSpecs[kind];
    refreshSettings();
    spec = s;
    float zero = 0.0f;
    pos = start;
    velocity.x = zero;
    velocity.y = zero;
    velocity.z = zero;
    resetFrame = frameNm;
    spin.x = zero;
    spin.y = zero;
    spin.z = zero;
    f868 = 0;
    f404 = 0;
    f350 = zero;
    f2F0 = zero;
    f410 = 0;
    Matrix34 m;
    Point3 at = pos;
    matMakeTransYaw(&m, at, heading + 0x4000);
    matToQuaternion(&quat, &m);
    quatToMat(&orient, &quat);
    for (int i = 0; i < wheelCount; i++) {
        suspension[i] = zero;
        suspension[i + 8] = zero;
    }
    f2EC = 0.0f;
    f2E4 = f2EC;
    f2E8 = f2EC;
    f320 = f2EC;
    f40C = 0;
    f408 = 0;
    f2F8 = 1.0f / drivenWheels;
    f3B8 = f2EC;
    f328 = f2EC;
    f6D = 0;
    f6E = 0;
    f6C = 0;
    f2F4 = spec->f30 * 0.07999999821f;
    int first = -1;
    for (int i = 0; i < wheelCount; i++) {
        wheels[i]->Reset();
        if (wheels[i]->driven && first == -1)
            first = i;
    }
    if (first != -1)
        f340 = spec->f04 / (spec->f00 / f390) * 0.01666666567f * wheels[first]->f17C;
}
#endif
