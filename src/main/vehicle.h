// Vehicles and their wheels (unit main/Vehicle).
#pragma once

#include "math3d.h"

struct _modelHeader;
struct _texture;
struct _drawRecord;
struct AnimationState;

void matRot(Matrix34 *m, int axis, short ang);
void matRot(Matrix33 *m, int axis, short ang);
int iatan2(float y, float x);
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
                       unsigned long flags, _drawRecord *rec, int b);
void modelResetOptionalParams();

class Wheel;

// What sits in a seat: only its turn angle (degrees) is used here.
struct Rider {
    char pad000[0x118];
    float angle;                // 0x118
};

class Vehicle {
public:
    char pad000[0x190];
    int lastMsgFrame;           // 0x190
    char pad194[0x2A4 - 0x194];
    float wheelLoad[4];         // 0x2A4: per wheel, nonzero while it carries weight
    char pad2B4[0x2E8 - 0x2B4];
    float differential;         // 0x2E8
    float throttle;             // 0x2EC
    char pad2F0[0x390 - 0x2F0];
    float gearRatio;            // 0x390
    char pad394[0x3BC - 0x394];
    int driver;                 // 0x3BC: who sits at the wheel, -1 for nobody
    int seatKey[4];             // 0x3C0: who sits in each seat
    int seatCount;              // 0x3D0
    char pad3D4[0x3E8 - 0x3D4];
    int wheelCount;             // 0x3E8
    char pad3EC[0x400 - 0x3EC];
    int hold;                   // 0x400
    char pad404[0x41C - 0x404];
    Wheel *wheels[8];           // 0x41C: wheelCount of them
    char pad43C[0x45C - 0x43C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4D4 - 0x480];
    Point3 wheelOffset[4];      // 0x4D4: per wheel, where it sits relative to the body (x > 0: right side)
    char pad504[0x66C - 0x504];
    float wheelAxis[4][3];      // 0x66C: per wheel (12 bytes each)
    char pad69C[0x72C - 0x69C];
    float wheelVelocity[4][3];  // 0x72C: per wheel (12 bytes each)
    char pad75C[0x7C8 - 0x75C];
    Point3 torqueAcc;           // 0x7C8: accumulated this step
    Point3 forceAcc;            // 0x7D4
    char pad7E0[0x804 - 0x7E0];
    float *engineRpm;           // 0x804
    char pad808[0x828 - 0x808];
    Rider *riders[4];           // 0x828: per seat
    char pad838[0x864 - 0x838];
    int locked;                 // 0x864
    int reverse;                // 0x868

    void SetHold(int v);
    int haveRoom();
    int isPassenger(int key);
    int msg_getPokeName(unsigned short *out, int key);
    void GetPlayerPosition(int key, Point3 *pos, short *heading);
    void getSeatPosition(int seat, Point3 *pos);
    void doDifferential();
    void startForces();
};

// A GameObject in retail; declared standalone until its vtable data can be emitted where retail has it (deriving it from
// GameObject makes the build emit Wheel's vtable and type info, 3880 bytes of data in the wrong place).
class Wheel {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x4C - 0x1C];
    _modelHeader *model;        // 0x4C
    _texture *texture;          // 0x50
    char pad054[0x160 - 0x54];
    unsigned long drawFlags;    // 0x160
    float f168;                 // 0x168
    float rpm;                  // 0x16C
    float f170;                 // 0x170
    char pad174[4];
    float f178;                 // 0x178
    float radius;               // 0x17C
    int index;                  // 0x180: this wheel's slot in its vehicle
    int driven;                 // 0x184: the engine turns this wheel
    int f188;                   // 0x188
    Vehicle *vehicle;           // 0x18C
    Point3 axis;                // 0x190: the direction the wheel rolls along
    Point3 up;                  // 0x19C
    Point3 side;                // 0x1A8

    void ModifyRPM(float v);
    void Reset();
    void SetNaturalRPM();
    void msg_draw();
};
