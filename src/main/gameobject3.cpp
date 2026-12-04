// Unit main/GameObject_3. GameObject is declared standalone here, as in stubs4.cpp (only what these functions touch).
#include "math3d.h"

class GameObject {
public:
    char pad000[0x44];
    unsigned int seed;          // 0x44: eRand() state

    int eRand();
    float eRandf();
    void eRandv(Point3 *v);
    Point3 eRandv();
};

template <class T> void swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}
template void swap(int &, int &);

// A random number in [0, 1).
float GameObject::eRandf() { return (float)eRand() * 1.52587890625e-05f; }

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
