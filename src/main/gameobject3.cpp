// Unit main/GameObject_3. GameObject is declared standalone here, as in stubs4.cpp (only what these functions touch).
#include "math3d.h"

class GameObject {
public:
    char pad000[0x44];
    unsigned int seed;          // 0x44: eRand() state

    int eRand();
    void msg_collisionWorld(Point3 where);
    float eRandf();
    void eRandv(Point3 *v);
    Point3 eRandv();
};

// A skill's ramps: five (threshold, base, slope) steps giving a value from a rank.
class Skill {
public:
    char pad000[0xE];
    short rampRank[5];          // 0x0E
    short rampBase[5];          // 0x18
    char pad022[2];
    float rampSlope[5];         // 0x24
    short creatureRank[5];      // 0x38: the same, for creatures
    short creatureBase[5];      // 0x42
    float creatureSlope[5];     // 0x4C

    int evaluateRampAtRank(int i, int v);
    int evaluateCreatureRampAtRank(int i, int v);
    int initRamps();
};

// Gives every ramp the default: from rank 0, one plus twice the rank.
int Skill::initRamps()
{
    float *f = rampSlope;
    short *o = rampBase;
    short *z = rampRank;
    int i = 0;
    int c;
    do {
        i++;
        *z = 0;
        *f = 2.0f;
        *o = 1;
        c = i < 5;
        o++;
        f++;
        z++;
    } while (c);
    return c;
}

// The rounded value of ramp `i` at rank `v`: nothing below its threshold.
int Skill::evaluateRampAtRank(int i, int v)
{
    float f;
    int ret;
    if (v == 0)
        return 0;
    if (v < rampRank[i])
        return 0;
    f = (float)rampBase[i] + rampSlope[i] * (float)(v - rampRank[i]);
    if (f >= 0.0f)
        ret = (int)(f + 0.5f);
    else
        ret = (int)(f - 0.5f);
    return ret;
}

// The same for the creature ramps.
int Skill::evaluateCreatureRampAtRank(int i, int v)
{
    float f;
    int ret;
    if (v == 0)
        return 0;
    if (v < creatureRank[i])
        return 0;
    f = (float)creatureBase[i] + creatureSlope[i] * (float)(v - creatureRank[i]);
    if (f >= 0.0f)
        ret = (int)(f + 0.5f);
    else
        ret = (int)(f - 0.5f);
    return ret;
}

// Two-word entries of the route search (Creature::RoutePoint is what RouteBuffer points at); only swap copies them here.
struct RouteHeap {
    int node;
    int cost;
};
struct RouteBuffer {
    int x, y;
};

template <class T> void swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
template void swap(int &, int &);
template void swap(short &, short &);
template void swap(float &, float &);
template void swap(RouteHeap &, RouteHeap &);
template void swap(RouteBuffer &, RouteBuffer &);

// A random number in [0, 1).
float GameObject::eRandf() { return (float)eRand() * 1.52587890625e-05f; }

// Nothing happens when a plain object touches the world.
void GameObject::msg_collisionWorld(Point3 where)
{
}

// The same, returned by value.
Point3 GameObject::eRandv()
{
    Point3 v;
    do {
        v.x = 2.0f * ((float)eRand() * (1.0f / 65536.0f)) - 1.0f;
        v.y = 2.0f * ((float)eRand() * (1.0f / 65536.0f)) - 1.0f;
        v.z = 2.0f * ((float)eRand() * (1.0f / 65536.0f)) - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
    return v;
}

// A random point inside the unit sphere (picked in the cube, retried until it fits).
void GameObject::eRandv(Point3 *v)
{
    do {
        v->x = 2.0f * ((float)eRand() / 65536.0f) - 1.0f;
        v->y = 2.0f * ((float)eRand() / 65536.0f) - 1.0f;
        v->z = 2.0f * ((float)eRand() / 65536.0f) - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}
