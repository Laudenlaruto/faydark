// VIQueryTriList::Intersect: the part of a triangle that lies in the volume, as triangles. The classes are partial.
#define VIPLANE_CTOR
#include "vimath.h"

struct VIQueryTri {
    int material;               // 0x00
    VIVect3 a;                  // 0x04
    VIVect3 b;                  // 0x10
    VIVect3 c;                  // 0x1C
};

class VIClipper {
public:
    int Clip(int numCorners, VIVect3 *corners, int numPlanes, VIPlane *planes, int &count, VIVect3 **out);

    int unknown0[4];
};

class VIQueryTriList {
public:
    int Intersect(int material, const VIVect3 &a, const VIVect3 &b, const VIVect3 &c);

    int count;                  // 0x00
    int capacity;               // 0x04
    VIQueryTri *triangles;      // 0x08
    VIClipper clipper;          // 0x0C
    VIVect3 direction;          // 0x1C
    float minimum;              // 0x28: the cosine of the largest angle
    VIPlane planes[6];          // 0x2C
};

static inline float dot(const VIVect3 &a, const VIVect3 &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int VIQueryTriList::Intersect(int material, const VIVect3 &a, const VIVect3 &b, const VIVect3 &c)
{
    int clipped;
    VIVect3 *out;
    VIVect3 corners[3];
    VIPlane plane;
    if (count == capacity)
        return 0;
    corners[0] = a;
    corners[1] = b;
    corners[2] = c;
    plane(a, b, c);
    if (dot(plane.n, direction) < minimum)
        return 0;
    if (!clipper.Clip(3, corners, 6, planes, clipped, &out))
        return 0;
    for (int i = 2; i < clipped && count < capacity; i++) {
        triangles[count].material = material;
        VIQueryTri &triangle = triangles[count];
        count++;
        triangle.a = out[0];
        triangle.b = out[i - 1];
        triangle.c = out[i];
    }
    return 0;
}
