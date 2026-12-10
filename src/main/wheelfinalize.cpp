// Wheel::FinalizePosition (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 80/116 aligned, same size: retail spills the three Point3 temporaries (up, scaled, p) to the stack and
// reloads them, where we keep scaled and p in registers (the same stored-but-kept-in-registers pattern as backup/addImpulse).
#ifdef NONMATCHING
#include "gameobject.h"
#include "math3d.h"

void matRot(Matrix33 *m, int axis, short ang);

class Vehicle {
public:
    char pad000[0x2A4];
    float suspension[4];        // 0x2A4: per wheel
    char pad2B4[0x320 - 0x2B4];
    float f320;                 // 0x320
    char pad324[0x45C - 0x324];
    Matrix33 orient;            // 0x45C
    char pad480[0x534 - 0x480];
    Point3 anchor[4];           // 0x534: per wheel
    char pad564[0x808 - 0x564];
    float *rest[4];             // 0x808: per wheel
};

class Wheel : public GameObject {
public:
    char pad_wheel[0x16C - sizeof(GameObject)];
    float spin;                 // 0x16C
    float angle;                // 0x170
    float steer;                // 0x174
    float f178;                 // 0x178
    char pad17C[0x180 - 0x17C];
    int index;                  // 0x180
    char pad184[0x18C - 0x184];
    Vehicle *vehicle;           // 0x18C
    Matrix33 orient;            // 0x190
    void FinalizePosition();
};

// Settles the wheel on its suspension and turns it: copies the vehicle's orientation, hangs the wheel off its anchor along its up
// axis, then advances the spin angle.
void Wheel::FinalizePosition()
{
    orient = vehicle->orient;
    Point3 up;
    up.x = orient.m[6];
    up.y = orient.m[7];
    up.z = orient.m[8];
    int i = index;
    float d = -*vehicle->rest[i] * 39.0f * (1.0f - vehicle->suspension[i]) + f178 * 39.0f;
    Point3 scaled;
    scaled.x = up.x * d;
    scaled.y = up.y * d;
    scaled.z = up.z * d;
    Point3 p;
    p.x = vehicle->anchor[i].x + scaled.x;
    p.y = vehicle->anchor[i].y + scaled.y;
    p.z = vehicle->anchor[i].z + scaled.z;
    pos = p;
    objectUpdateInGrid(this);
    if (steer != 0.0f)
        matRot(&orient, 2, (short)(int)(vehicle->f320 * 32767.0f * (steer * 0.0055555553f)));
    angle = angle + spin * 0.01666666567f * 5.999999523f;
    if (angle >= 360.0f)
        angle = angle - 360.0f;
}
#endif
