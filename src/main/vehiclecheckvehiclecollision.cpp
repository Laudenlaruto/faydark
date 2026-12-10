// Vehicle::checkVehicleCollision (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 122/137 aligned (134/137), same size (0x22c): only the float scheduling of the radius sum differs, retail loads
// both radii after the position pointers and the first difference, we hoist the first radius load above the second pointer.
#ifdef NONMATCHING
#include "math3d.h"

extern "C" float sqrtf(float);

class Vehicle;
extern Vehicle *vehicleList[];
extern int vehicleCount;
int segmentLineHit(Point3 *a, Point3 *b, Point3 *c, Point3 *d, Point3 *e, Point3 *f);

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x1C4 - 0x1C];
    Point3 floorBox[4];         // 0x1C4: the corners of the collision box
    char pad1F4[0x224 - 0x1F4];
    Point3 topBox[4];           // 0x224
    char pad254[0x344 - 0x254];
    float radius;               // 0x344
    char pad348[0x86C - 0x348];
    int index;                  // 0x86C: this vehicle's slot in vehicleList
    void dualImpulse(Vehicle *a, Vehicle *b, Point3 *hit, Point3 *edge);
    int checkVehicleCollision();
};

// Run by the last vehicle of the list: tests every pair of vehicles that are close enough, edge of one box against the
// corners of the other (both ways round), and has them bounce off each other at the first hit. Returns 0.
int Vehicle::checkVehicleCollision()
{
    if (index != vehicleCount - 1)
        return 0;
    for (int i = 0; i < vehicleCount; i++) {
        for (int j = 0; j < vehicleCount; j++) {
            if (j == i)
                continue;
            Vehicle *a = vehicleList[j];
            Vehicle *b = vehicleList[i];
            Point3 *bp = &b->pos;
            Point3 *ap = &a->pos;
            float dx = bp->x - ap->x;
            float dy = bp->y - ap->y;
            float dz = bp->z - ap->z;
            float rs = a->radius + b->radius;
            float dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist < rs) {
                for (int pass = 0; pass < 2; pass++) {
                    for (int k = 0; k < 4; k++) {
                        for (int e = 0; e < 4; e++) {
                            int n = e + 1;
                            if (n == 4)
                                n = 0;
                            Point3 out;
                            if (segmentLineHit(&a->floorBox[n], &a->floorBox[e], &a->topBox[e], &b->floorBox[k], &b->pos, &out))
                                dualImpulse(b, a, &b->floorBox[k], &a->topBox[e]);
                        }
                    }
                    Vehicle *t = b;
                    b = a;
                    a = t;
                }
            }
        }
    }
    return 0;
}
#endif
