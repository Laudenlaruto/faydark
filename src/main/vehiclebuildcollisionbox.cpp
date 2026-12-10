// Vehicle::buildCollisionBox (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 67/131 aligned, size 0x210 vs 0x21c: retail keeps `this` in s4 and derives the corner pointers from this+0xC,
// and loads 1.0 inside both loops; our register assignment and the pointer setup of the second loop differ.
#ifdef NONMATCHING
#include "math3d.h"

extern "C" float sqrtf(float);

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
    Point3 a[4];
    Point3 b[4];
    Point3 *pb = b;
    float *m = &orient.m[1];
    for (int k = 0; k < 3; k++, m += 3, pb++) {
        float z = 0.0f;
        float x = m[-1];
        float y = m[0];
        float inv = 1.0f / sqrtf(x * x + y * y);
        a[k].z = z;
        a[k].x = x * inv;
        a[k].y = y * inv;
        pb->x = a[k].x;
        pb->z = z;
        pb->y = a[k].y;
    }
    for (int k = 0; k < 4; k++) {
        floorBox[k].x = b[0].x * corner[k].x + b[1].x * corner[k].y + b[2].x * corner[k].z;
        floorBox[k].y = b[0].y * corner[k].x + b[1].y * corner[k].y + b[2].y * corner[k].z;
        floorBox[k].z = 0.0f;
        Point3 *f = &floorBox[k];
        f->x += pos.x;
        f->y += pos.y;
        f->z += pos.z;
        Point3 *t = &topBox[k];
        matTransform(t, &orient, &edgeDir[k]);
        topBox[k].z = 0.0f;
        float inv = 1.0f / sqrtf(t->x * t->x + t->y * t->y + t->z * t->z);
        t->z *= inv;
        t->x *= inv;
        t->y *= inv;
    }
}
#endif
