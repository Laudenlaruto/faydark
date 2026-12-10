// Vehicle::buildCollisionInfo (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 145/280 aligned, size 0x480 vs 0x470: logic and field offsets match; retail keeps up.x in memory and indexes
// corner[k] / corner[(k+1)%4] from this each time, while we hoist the bases into registers.
#ifdef NONMATCHING
#include "gameobject.h"
#include "math3d.h"

extern "C" float sqrtf(float);
void *blockAlloc(int size);

class Vehicle : public GameObject {
public:
    char pad04C[0x194 - 0x4C];
    Point3 corner[4];           // 0x194: the box corners in the vehicle's own frame
    char pad1C4[0x1F4 - 0x1C4];
    Point3 edgeDir[4];          // 0x1F4
    char pad224[0x344 - 0x224];
    float radiusSq;             // 0x344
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

// Shifts the wheels to the centre of the body, builds the four box corners and the unit normals of their edges, then lays out
// the spheres that cover the body.
void Vehicle::buildCollisionInfo()
{
    Point3 dir;
    Point3 up;
    Point3 cr;
    Point3 *c = &centre;
    c->x = 0.0f;
    c->y = f384;
    c->z = f388;
    Point3 *w = wheelOffset;
    for (int i = wheelCount; i > 0; i--, w++) {
        w->x -= c->x;
        w->y -= c->y;
        w->z -= c->z;
    }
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
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    radiusSq = 0.0f;
    for (int k = 0; k < 4; k++) {
        int n = k == 3 ? 0 : k + 1;
        dir.x = corner[n].x - corner[k].x;
        dir.y = corner[n].y - corner[k].y;
        dir.z = corner[n].z - corner[k].z;
        float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        cr.x = dir.y * up.z - dir.z * up.y;
        cr.y = dir.z * up.x - dir.x * up.z;
        cr.z = dir.x * up.y - dir.y * up.x;
        edgeDir[k] = cr;
        Point3 *e = &edgeDir[k];
        float inv2 = 1.0f / sqrtf(e->x * e->x + e->y * e->y + e->z * e->z);
        e->z *= inv2;
        e->x *= inv2;
        e->y *= inv2;
        float d = corner[k].x * corner[k].x + corner[k].y * corner[k].y + corner[k].z * corner[k].z;
        if (d > radiusSq)
            radiusSq = d;
    }
    float r = (boxA + boxC) * 0.5f * 0.5f;
    float q = ((boxB + boxD) - (r + r)) / (r * 0.5f);
    int cnt = (int)(q >= 0.0f ? q + 0.5f : q - 0.5f);
    sphereCount = cnt;
    float step = ((boxB + boxD) * 0.5f - r - (-(boxB + boxD) * 0.5f + r)) / (float)(cnt - 1);
    for (int i = 0; i < cnt; i++) {
        float c = -(boxB + boxD) * 0.5f + r + step * (float)i;
        if (spheres[i])
            delete spheres[i];
        spheres[i] = new VehicleBodySphere(this, c, r);
    }
    float m = radiusSq < 60.0f ? radiusSq : 60.0f;
    *(float *)((char *)this + 0x1C) = m;
    *(unsigned char *)((char *)this + 0x28) = (unsigned int)m;
}
#endif
