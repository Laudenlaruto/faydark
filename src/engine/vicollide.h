// VICollide and what it takes: moving spheres, rays and the buffers of triangles.
#ifndef VICOLLIDE_H
#define VICOLLIDE_H

#include "vicollray.h"

struct VIVect3S16 {
    short x, y, z;
};

// A sphere on its way from p0 to p1.
class VICollSphere : public VICollRay {
public:
    float radius;               // 0x58
    float invRadius;            // 0x5C
};

// Everything that is not further than `radius` from the axis between two planes.
class VICylinder {
public:
    int PointInSolid(const VIVect3 &point);

    VIVect3 base;               // 0x00
    VIVect3 axis;               // 0x0C: a unit vector
    float length;               // 0x18
    float radius;               // 0x1C

    VICylinder() { base.Set(0.0f, 0.0f, 0.0f); axis.Set(0.0f, 0.0f, 0.0f); length = 0.0f; radius = 0.0f; }
#ifdef VICOLLIDE_SET            // vicollide_capsule.cpp
    void Set(const VIVect3 &b, const VIVect3 &a, float l, float r) { base = b; axis = a; length = l; radius = r; }
#endif
};

// The same with a half sphere at both ends.
class VICapsule {
public:
    int PointInSolid(const VIVect3 &point);

    VIVect3 base;               // 0x00
    VIVect3 axis;               // 0x0C: a unit vector
    float length;               // 0x18
    float radius;               // 0x1C

    VICapsule() { base.Set(0.0f, 0.0f, 0.0f); axis.Set(0.0f, 0.0f, 0.0f); length = 0.0f; radius = 0.0f; }
#ifdef VICOLLIDE_SET            // vicollide_capsule.cpp
    // the same one, thicker
    VICapsule(const VICapsule &c, float by) { base = c.base; axis = c.axis; length = c.length; radius = c.radius + by; }
#endif
};

class VIQueryTriList {
public:
    int Intersect(int material, const VIVect3 &a, const VIVect3 &b, const VIVect3 &c);
};

class VICollBuffer {
public:
    struct Face {
        int strips;             // 0x00
        int vertices;           // 0x04
        VIBBox box;             // 0x08
    };

    struct Strip {
        short material;         // 0x00
        short count;            // 0x02
        VIBBox box;             // 0x04
    };

    int unknown0[2];
    int type;                   // 0x08: 0 floats, 1 packed, 3 packed with groups
    int fC;
    float scale;                // 0x10
    VIBBox box;                 // 0x14
    int numFaces;               // 0x2C
    int stripsMax;              // 0x30
    int numStrips;              // 0x34
    int verticesMax;            // 0x38
    int numVertices;            // 0x3C
    int facesMax;               // 0x40
    Face *faces;                // 0x44
    Strip *strips;              // 0x48
    void *vertices;             // 0x4C
};

class VICollide {
public:
    int CollideBufferV(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferPackV(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferPackVGF(VICollSphere &sphere, VICollBuffer &buffer);
    int CollideBufferV(VICollRay &ray, VICollBuffer &buffer);
    int CollideBufferPackV(VICollRay &ray, VICollBuffer &buffer);
    int CollideBufferPackVGF(VICollRay &ray, VICollBuffer &buffer);
    int Collide(VICollSphere &sphere, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int Collide(VICollSphere &sphere, VIVect3 &a, VIVect3 &b);
    int Collide(VICollSphere &sphere, VIVect3 &point);
    int Collide(VICollRay &ray, int material, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int Collide(VICollSphere &sphere, VISphere &other);
    int Collide(VICollSphere &sphere, VICapsule &capsule);
    int PointInTriangle(VIVect3 &point, VIPlane &plane, VIVect3 &a, VIVect3 &b, VIVect3 &c);
    int Cull(VICollSphere &sphere, VIBBox &box);
    int Cull(VICollSphere &sphere, VISphere &other);
    int Cull(VICollRay &ray, VIBBox &box);
    int Cull(VICollRay &ray, VISphere &sphere);
    int Collide(VICollRay &ray, const VISphere &sphere);
    int CollideNoCaps(VICollRay &ray, const VICylinder &cylinder);
    int QueryBufferV(const VIBBox &world, const VIBBox &local, VIQueryTriList &list, VICollBuffer &buffer);
    int QueryBufferPackV(const VIBBox &world, const VIBBox &local, VIQueryTriList &list, VICollBuffer &buffer);
    int Collide(VICollRay &ray, VICollBuffer &buffer);

    int numBuffers;             // 0x00: tested so far
    int unknown4[3];
    VIMatrix44 matrix;          // 0x10
    VIMatrix44 inverse;         // 0x50
    VIVect3 groups[32];         // 0x90
};

#endif
