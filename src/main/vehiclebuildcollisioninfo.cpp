// Vehicle::buildCollisionInfo (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but only with inline `min.s`/`max.s` (minF, maxF): retail has the constant first (0x276f6c: min.s f0,f12,f0 with 60.0 in f12),
// where C++ (?:, if, <?) puts it second. The same helper as in camera.cpp; needs an entry in tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "gameobject.h"
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

extern "C" float sqrtf(float);

class Vehicle : public GameObject {
public:
    char pad04C[0x194 - 0x4C];
    Point3 corner[4];           // 0x194: the box corners in the vehicle's own frame
    char pad1C4[0x1F4 - 0x1C4];
    Point3 edgeDir[4];          // 0x1F4
    char pad224[0x344 - 0x224];
    float boxRadius;            // 0x344
    char pad348[0x384 - 0x348];
    float f384;                 // 0x384
    float f388;                 // 0x388
    char pad38C[0x3A0 - 0x38C];
    float boxA;                 // 0x3A0
    float boxB;                 // 0x3A4
    float boxC;                 // 0x3A8
    float boxD;                 // 0x3AC
    char pad3B0[0x3E8 - 0x3B0];
    int wheelCount;             // 0x3E8
    char pad3EC[0x4D4 - 0x3EC];
    Point3 wheelOffset[4];      // 0x4D4
    char pad504[0x7F8 - 0x504];
    Point3 centre;              // 0x7F8
    char pad804[0x838 - 0x804];
    VehicleBodySphere *spheres[4]; // 0x838
    char pad848[0x85C - 0x848];
    int sphereCount;            // 0x85C
    void buildCollisionInfo();
};

inline float length(const Point3 &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

static inline int round(float f)
{
    return (int)(f >= 0.0f ? f + 0.5f : f - 0.5f);
}

static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// Shifts the wheels to the centre of the body, builds the four box corners and the unit normals of their edges, then lays out
// the spheres that cover the body.
void Vehicle::buildCollisionInfo()
{
    set(&centre, 0.0f, f384, f388);
    for (int i = 0; i < wheelCount; i++)
        wheelOffset[i] -= centre;

    corner[0].x = boxA * 0.5f;
    corner[0].y = -boxB;
    corner[0].z = 0.0f;
    corner[1].x = boxC * 0.5f;
    corner[1].y = boxD;
    corner[1].z = 0.0f;
    corner[2].x = -boxC * 0.5f;
    corner[2].y = boxD;
    corner[2].z = 0.0f;
    corner[3].x = -boxA * 0.5f;
    corner[3].y = -boxB;
    corner[3].z = 0.0f;
    Point3 dir;
    Point3 up(0.0f, 0.0f, 1.0f);
    boxRadius = 0.0f;
    int i;
    for (i = 0; i < 4; i++) {
        int next = i != 3 ? i + 1 : 0;
        sub(&dir, &corner[next], &corner[i]);
        dir *= 1.0f / length(dir);
        cross(&edgeDir[i], &dir, &up);
        edgeDir[i] *= 1.0f / length(edgeDir[i]);
        float d = length(corner[i]);
        if (d > boxRadius)
            boxRadius = d;
    }

    float r = (boxC + boxA) * 0.5f * 0.5f;
    sphereCount = round((boxB + boxD - (r + r)) / (r * 0.5f));
    float step = ((boxB + boxD) * 0.5f - r - (-(boxB + boxD) * 0.5f + r)) / (sphereCount - 1);
    for (i = 0; i < sphereCount; i++) {
        float at = -(boxB + boxD) * 0.5f + r + step * i;
        if (spheres[i])
            delete spheres[i];
        spheres[i] = new (blockAlloc(sizeof(VehicleBodySphere))) VehicleBodySphere(this, at, r);
    }
    radius = minF(60.0f, boxRadius);
    c28 = (unsigned int)radius;
}
#endif
