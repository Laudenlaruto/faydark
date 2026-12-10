// Vehicle::getBlockingVehicle (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 72/112 aligned, 0x1b0 vs 0x1c0: retail keeps &fwd in a saved register ($s4) and `side` in $s5 across the
// loop, and loads the three gp-relative literals after the first distanceToPlane call rather than hoisting them.
#ifdef NONMATCHING
#include "math3d.h"

extern "C" float fabsf(float);

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x344 - 0x1C];
    float radius;               // 0x344
    float speed;                // 0x348
    char pad34C[0x45C - 0x34C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 bodyPos;             // 0x4A4
    char pad4B0[0x86C - 0x4B0];
    int index;                  // 0x86C: this vehicle's slot in vehicleList
    Vehicle *getBlockingVehicle(float *side);
};

extern Vehicle *vehicleList[];
extern int vehicleCount;

// The other vehicle in front that is about to be run into (closer than a speed-scaled reach, within three quarters of the
// summed radii sideways), with its sideways offset in *side; 0 when the way is clear.
Vehicle *Vehicle::getBlockingVehicle(float *side)
{
    Point3 back;
    back.x = -orient.m[6];
    back.y = -orient.m[7];
    back.z = -orient.m[8];
    Point3 fwd;
    fwd.x = orient.m[0];
    fwd.y = orient.m[1];
    fwd.z = orient.m[2];
    float one = 1.0f;
    for (int i = 0; i < vehicleCount; i++) {
        if (i == index)
            continue;

        if (speed < vehicleList[i]->bodyPos.x * back.x + vehicleList[i]->bodyPos.y * back.y + vehicleList[i]->bodyPos.z * back.z)
            continue;
        float gap = distanceToPlane(&pos, &back, &vehicleList[i]->pos) - vehicleList[i]->radius;
        if (gap > 0.0f) {
            float t = speed * 0.09999999404f;
            float s = t < one ? t : one;
            if (gap < radius * (s * 1.900000095f + 2.099999905f)) {
                float lateral = distanceToPlane(&pos, &fwd, &vehicleList[i]->pos);
                if (fabsf(lateral) < (radius + vehicleList[i]->radius) * 0.75f) {
                    if (side)
                        *side = lateral;
                    return vehicleList[i];
                }
            }
        }
    }
    return 0;
}
#endif
