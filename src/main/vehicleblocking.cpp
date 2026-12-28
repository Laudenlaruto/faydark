// Vehicle::getBlockingVehicle (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but with an inline `min.s` (minF): retail has the constant first (0x274d0c: min.s f12,f20,f12 with 1.0 in f20), where a
// minimum in C++ (?:, <?) puts it second and lets GCC move the literals behind it. The same helper as in camera.cpp; needs an entry in
// tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "math3d.h"
#include "vec.h"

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

static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern Vehicle *vehicleList[];
extern int vehicleCount;

// The other vehicle in front that is about to be run into (closer than a speed-scaled reach, within three quarters of the
// summed radii sideways), with its sideways offset in *side; 0 when the way is clear.
Vehicle *Vehicle::getBlockingVehicle(float *side)
{
    Point3 back(-orient.m[3], -orient.m[4], -orient.m[5]);
    Point3 fwd(orient.m[0], orient.m[1], orient.m[2]);
    for (int i = 0; i < vehicleCount; i++) {
        if (i == index)
            continue;
        if (speed < dot(vehicleList[i]->bodyPos, back))
            continue;
        float gap = distanceToPlane(&pos, &back, &vehicleList[i]->pos) - vehicleList[i]->radius;
        float reach = radius * (2.1f + (4.0f - 2.1f) * minF(1.0f, speed * 0.1f));
        if (gap > 0.0f && gap < reach) {
            float lateral = distanceToPlane(&pos, &fwd, &vehicleList[i]->pos);
            if (fabsf(lateral) < (radius + vehicleList[i]->radius) * 0.75f) {
                if (side)
                    *side = lateral;
                return vehicleList[i];
            }
        }
    }
    return 0;
}
#endif
