// Rigid-body physics (main/quaternionToMatrix).
#ifndef BODY_H
#define BODY_H

#include "item.h"

struct F2 {
    float v[2];
};
struct F4 {
    float v[4];
};

extern const F2 D_00483E78[];
extern const F4 D_00463168;

// Offsets known so far.
struct _body {
    float invMass;              // 0x00
    char pad04[0x10 - 4];
    Point3 pos;                 // 0x10
    char pad1C[0x2C - 0x1C];
    Point3 vel;                 // 0x2C
    char pad38[0x8C - 0x38];
    Point3 angVel;              // 0x8C
    char pad98[0xA0 - 0x98];
};

void bodyGetVelocity(_body *b, Point3 *p, Point3 *out);
void findContactForces(int n, float *a, float *b, float *out);
void testFCF();

#endif
