// VIQueryTriList: the triangles that lie in a box and face a direction (srs/VIQueryTriList).
#ifndef VIQUERYTRILIST_H
#define VIQUERYTRILIST_H

#include "vimath.h"
#include "viclipper.h"

struct VIQueryTri {
    int material;               // 0x00
    VIVect3 a;                  // 0x04
    VIVect3 b;                  // 0x10
    VIVect3 c;                  // 0x1C
};

class VIQueryTriList {
public:
    VIQueryTriList();
    ~VIQueryTriList();
    int Allocate();
    int Init(int newCapacity, const VIBBox &box, const VIVect3 &newDirection, float angle);
    int Reset(const VIBBox &box, const VIVect3 &newDirection, float angle);
    int Clear();
    int Volume(const VIBBox &box);
    int Intersect(int material, const VIVect3 &a, const VIVect3 &b, const VIVect3 &c);

    int count;                  // 0x00
    int capacity;               // 0x04
    VIQueryTri *triangles;      // 0x08
    VIClipper clipper;          // 0x0C
    VIVect3 direction;          // 0x1C
    float minimum;              // 0x28: the cosine of the largest angle
    VIPlane planes[6];          // 0x2C: of the box, outward
};

#endif
