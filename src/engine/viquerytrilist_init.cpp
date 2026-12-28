// VIQueryTriList: Init. The classes are partial.
#include "vimath.h"

void *operator new[](unsigned int size) throw();

struct VIQueryTri {
    int f0;
    VIVect3 a;                  // 0x04
    VIVect3 b;                  // 0x10
    VIVect3 c;                  // 0x1C
};

class VIClipper {
public:
    int Init(int planes);

    int unknown0[4];
};

class VIQueryTriList {
public:
    int Allocate();
    int Init(int newCapacity, const VIBBox &box, const VIVect3 &newDirection, float angle);
    int Volume(const VIBBox &box);

    int count;                  // 0x00
    int capacity;               // 0x04
    VIQueryTri *triangles;      // 0x08
    VIClipper clipper;          // 0x0C
    VIVect3 direction;          // 0x1C
    float minimum;              // 0x28: the cosine of the largest angle
};

int VIQueryTriList::Allocate()
{
    if (capacity) {
        triangles = new VIQueryTri[capacity];
        if (!triangles)
            return -1;
    }
    return 0;
}

int VIQueryTriList::Init(int newCapacity, const VIBBox &box, const VIVect3 &newDirection, float angle)
{
    capacity = newCapacity;
    count = 0;
    if (Allocate() < 0 || clipper.Init(9) < 0 || Volume(box) < 0)
        return -1;
    direction = newDirection;
    minimum = cosf(angle * (3.1415926f / 180.0f));
    return 0;
}
