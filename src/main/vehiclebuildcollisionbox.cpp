// Vehicle::buildCollisionBox (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: 3 of 135 rows differ, same size: `addiu a1,sp,48` (the walker over axis) stands two instructions later in retail, so there GCC made it itself
// out of axis[i].
#ifdef NONMATCHING
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

extern "C" float sqrtf(float);
static inline void normalizeXY(Point3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y);
    v->x *= inv;
    v->y *= inv;
}

extern "C" float sqrtf(float);

inline float length(const Point3 &v) { return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x194 - 0x1C];
    Point3 corner[4];           // 0x194: the box corners in the vehicle's own frame
    Point3 floorBox[4];         // 0x1C4
    Point3 edgeDir[4];          // 0x1F4
    Point3 topBox[4];           // 0x224
    char pad254[0x45C - 0x254];
    Matrix33 orient;            // 0x45C
    void buildCollisionBox();
};

// Places the four corners of the collision box in the world, and the four directions of its edges.
void Vehicle::buildCollisionBox()
{
    Point3 flat[4];
    Point3 axis[4];
    int i;
    Point3 *a;
    for (i = 0, a = axis; i < 3; i++, a++) {
        set(&flat[i], orient.m[i * 3], orient.m[i * 3 + 1], 0.0f);
        normalizeXY(&flat[i]);
        a->x = flat[i].x;
        a->y = flat[i].y;
        a->z = 0.0f;
    }
    for (int i = 0; i < 4; i++) {
        floorBox[i].x = axis[0].x * corner[i].x + axis[1].x * corner[i].y + axis[2].x * corner[i].z;
        floorBox[i].y = axis[0].y * corner[i].x + axis[1].y * corner[i].y + axis[2].y * corner[i].z;
        floorBox[i].z = 0.0f;
        floorBox[i] += pos;
        matTransform(&topBox[i], &orient, &edgeDir[i]);
        topBox[i].z = 0.0f;
        topBox[i] *= 1.0f / length(topBox[i]);
    }
}
#endif
