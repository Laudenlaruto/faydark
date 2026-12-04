// Vehicles and their wheels (unit main/Vehicle).
#pragma once

#include "math3d.h"

struct _modelHeader;
struct _texture;
struct _drawRecord;
struct AnimationState;

void matRot(Matrix34 *m, int axis, short ang);
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
                       unsigned long flags, _drawRecord *rec, int b);
void modelResetOptionalParams();

class Vehicle {
public:
    char pad000[0x2A4];
    float wheelLoad[4];         // 0x2A4: per wheel, nonzero while it carries weight
    char pad2B4[0x400 - 0x2B4];
    int hold;                   // 0x400
    char pad404[0x4D4 - 0x404];
    Point3 wheelOffset[4];      // 0x4D4: per wheel, where it sits relative to the body (x > 0: right side)
    char pad504[0x66C - 0x504];
    float wheelAxis[4][3];      // 0x66C: per wheel (12 bytes each)
    char pad69C[0x72C - 0x69C];
    float wheelVelocity[4][3];  // 0x72C: per wheel (12 bytes each)

    void SetHold(int v);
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
    int f184;                   // 0x184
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
