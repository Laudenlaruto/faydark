// Vehicle::buildCollisionBox (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: 16 of 135 rows differ, same size, all in the first loop (the second one is exact): retail writes the flattened axis through
// one pointer, copies it to the second array through another that it moves along, and keeps 0.0 in a register for both z.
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
    for (int i = 0; i < 3; i++) {
        set(&flat[i], orient.m[i * 3], orient.m[i * 3 + 1], 0.0f);
        normalizeXY(&flat[i]);
        set(&axis[i], flat[i].x, flat[i].y, 0.0f);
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
