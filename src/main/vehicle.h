// Vehicles and their wheels (unit main/Vehicle).
#pragma once

#include "math3d.h"
#include "body.h"
#include "list.h"

class GameObject;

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

// The engine, from the table of the kinds of vehicles.
struct VehicleSpec {
    float ratio;                // 0x00
    float maxRpm;               // 0x04
    float torque[10];           // 0x08: what the engine gives at 0, 1000 ... 9000 turns
};

class NPC;

class Vehicle {
public:
    char pad000[0x0C];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    char pad01C[0x190 - 0x1C];
    int lastMsgFrame;           // 0x190
    char pad194[0x260 - 0x194];
    Point3 savedVel;            // 0x260: vel, pos and spin before a guess (startGuessForce)
    Point3 savedPos;            // 0x26C
    Point3 savedSpin;           // 0x278
    Point3 trialPos;            // 0x284: where the guess puts it
    char pad290[0x29C - 0x290];
    float mass;                 // 0x29C
    float invMass;              // 0x2A0
    float wheelLoad[4];         // 0x2A4: per wheel, nonzero while it carries weight
    char pad2B4[0x2E4 - 0x2B4];
    float throttle;             // 0x2E4
    float differential;         // 0x2E8
    float rpm;                  // 0x2EC: the engine's speed
    char pad2F0[0x328 - 0x2F0];
    float f328;                 // 0x328
    char pad32C[0x374 - 0x32C];
    float baseMass;             // 0x374
    float sizeX, sizeY, sizeZ;  // 0x378
    char pad384[0x390 - 0x384];
    float gearRatio;            // 0x390
    float engineBrake;          // 0x394: how much of its speed the engine takes off the torque without throttle
    char pad398[0x3BC - 0x398];
    int driver;                 // 0x3BC: who sits at the wheel, -1 for nobody
    int seatKey[4];             // 0x3C0: who sits in each seat
    int seatCount;              // 0x3D0
    int seatsTaken;             // 0x3D4
    char pad3D8[0x3E8 - 0x3D8];
    int wheelCount;             // 0x3E8
    char pad3EC[0x400 - 0x3EC];
    int hold;                   // 0x400
    char pad404[0x41C - 0x404];
    Wheel *wheels[8];           // 0x41C: wheelCount of them
    Quat quat;                  // 0x43C
    Quat savedQuat;             // 0x44C
    Matrix33 orient;            // 0x45C
    Matrix33 trialOrient;       // 0x480
    Point3 vel;                 // 0x4A4
    Point3 spin;                // 0x4B0
    Point3 inertia;             // 0x4BC
    Point3 invInertia;          // 0x4C8
    Point3 wheelOffset[4];      // 0x4D4: per wheel, where it sits relative to the body (x > 0: right side)
    char pad504[0x66C - 0x504];
    float wheelAxis[4][3];      // 0x66C: per wheel (12 bytes each)
    char pad69C[0x72C - 0x69C];
    float wheelVelocity[4][3];  // 0x72C: per wheel (12 bytes each)
    char pad75C[0x7C8 - 0x75C];
    Point3 torqueAcc;           // 0x7C8: accumulated this step
    Point3 forceAcc;            // 0x7D4
    Point3 guessForce;          // 0x7E0
    Point3 guessTorque;         // 0x7EC
    char pad7F8[0x804 - 0x7F8];
    VehicleSpec *spec;          // 0x804
    char pad808[0x828 - 0x808];
    Rider *riders[4];           // 0x828: per seat
    char pad838[0x858 - 0x838];
    ListHead hitList;           // 0x858: what ran into it
    char pad85C[0x864 - 0x85C];
    int locked;                 // 0x864: an NPC drives it
    int reverse;                // 0x868

    void SetHold(int v);
    void AddNPCDriver(NPC *npc);
    void RemoveNPCDriver(NPC *npc);
    int haveRoom();
    int isPassenger(int key);
    void msg_collision(GameObject *o);
    void msg_poke(int id);
    void addPassenger(int id);
    void removePassenger(int id);
    void Kick();
    int msg_getPokeName(unsigned short *out, int key);
    void GetPlayerPosition(int key, Point3 *pos, short *heading);
    void getSeatPosition(int seat, Point3 *pos);
    void doDifferential();
    void startForces();
    void setMassAndIBody();
    float getEngineTorque();
    void getNewRotAndPos(Point3 *force, Point3 *torque, float t, int c, int d);
    void startGuessForce();
    void stopGuessForce();
    void queryGuessPosition(Point3 *a, Point3 *b);
    void changeOrientation(Point3 p);
    float rayHit(Point3 *pos, Point3 *unused, float scale, Point3 *out);
    int getClosestSeat(Point3 *p);
    void GetPositionAndYaw(Point3 *a, Point3 *out, short *yaw);
    void GetNPCPosition(Point3 *p, short *yaw);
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
