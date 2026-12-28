// VICollide: a sphere or a line against something with its own place. The classes are partial.
#include "vicontainers.h"
#include "vimath.h"

class VICollRay {
public:
    VICollRay();
    int Init(const VICollRay &ray, const VIMatrix44 &matrix);

    int unknown0[17];
    float hit;                  // 0x44
    int surface;                // 0x48
    VIVect3 normal;             // 0x4C
};

class VICollSphere : public VICollRay {
public:
    VICollSphere();
    int Init(const VICollSphere &sphere, const VIMatrix44 &matrix);

    float radius;               // 0x58
    float inverseRadius;        // 0x5C
};

class VICollBuffer;
class VICapsule;

VIVect4 operator*(const VIVect4 &v, const VIMatrix44 &m);

class VICollide {
public:
    int CollideObj(VICollSphere &sphere, int index);
    int CollideObj(VICollSphere &sphere, VICapsule &capsule);
    int CollideObj(VICollRay &ray, int index);
    int Collide(VICollSphere &sphere, VICollBuffer &buffer);
    int Collide(VICollSphere &sphere, VICapsule &capsule);
    int Collide(VICollRay &ray, VICollBuffer &buffer);

    int unknown0[4];
    VIMatrix44 toWorld;         // 0x010
    VIMatrix44 toObject;        // 0x050
    VIVect3 vertices[32];       // 0x090
    VIPool<VICollBuffer *> buffers; // 0x210
};

// A direction as a vector of four.
static inline void SetDirection(VIVect4 &v, const VIVect3 &direction)
{
    v.x = direction.x;
    v.y = direction.y;
    v.z = direction.z;
    v.w = 0.0f;
}

int VICollide::CollideObj(VICollSphere &sphere, int index)
{
    VICollBuffer *buffer = buffers[index];
    VICollSphere local;
    VIVect4 normal;
    VIVect4 world;
    if (local.Init(sphere, toObject) < 0)
        return -1;
    if (!Collide(local, *buffer))
        return 0;
    sphere.hit = local.hit;
    sphere.surface = local.surface;
    SetDirection(normal, local.normal);
    world = normal * toWorld;
    world.Normalize();
    sphere.normal[0] = world[0];
    sphere.normal[1] = world[1];
    sphere.normal[2] = world[2];
    return 1;
}

int VICollide::CollideObj(VICollSphere &sphere, VICapsule &capsule)
{
    VICollSphere local;
    VIVect4 normal;
    VIVect4 world;
    if (local.Init(sphere, toObject) < 0)
        return -1;
    if (!Collide(local, capsule))
        return 0;
    sphere.hit = local.hit;
    sphere.surface = local.surface;
    SetDirection(normal, local.normal);
    world = normal * toWorld;
    world.Normalize();
    sphere.normal[0] = world[0];
    sphere.normal[1] = world[1];
    sphere.normal[2] = world[2];
    return 1;
}

int VICollide::CollideObj(VICollRay &ray, int index)
{
    VICollBuffer *buffer = buffers[index];
    VICollRay local;
    VIVect4 normal;
    VIVect4 world;
    if (local.Init(ray, toObject) < 0)
        return -1;
    if (!Collide(local, *buffer))
        return 0;
    ray.hit = local.hit;
    ray.surface = local.surface;
    SetDirection(normal, local.normal);
    world = normal * toWorld;
    world.Normalize();
    ray.normal[0] = world[0];
    ray.normal[1] = world[1];
    ray.normal[2] = world[2];
    return 1;
}
