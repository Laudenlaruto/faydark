// srs/VIClipStack and srs/VIClipper: volumes of planes with their corners, and cutting polygons by them.
#ifndef VICLIPSTACK_H
#define VICLIPSTACK_H

#include "vimath.h"
#include "vifrustum.h"

template <class T> class VIArray {
public:
    int Init(int n);
    int Clear();
    T &operator[](int i) const { return data[i]; }

    T *Data() const { return data; }

    int size;                   // 0x00
    T *data;                    // 0x04
};

class VIClipEntry {
public:
    int numPlanes;              // 0x00
    int firstPlane;             // 0x04
    int numVertices;            // 0x08
    int firstVertex;            // 0x0C
};

// partial
class VICamera {
public:
    const VIVect3 &Location() const { return location; }

    int unknown0;
    float nearDistance;         // 0x004
    VIVect3 direction;          // 0x008
    int unknown14[2];
    VIVect3 location;           // 0x01C
    char unknown28[0x130 - 0x28];
    VIFrustum frustum;          // 0x130
};

class VIClipStack {
public:
    int Init(int n);
    int Clear();
    int Reset();
    int CullByTop(const VISphere &sphere);
    int CullByTop(const VIBBox &box);
    int PushFrustum(VICamera &camera);
    int PushTranslatedFrustum(VICamera &camera, const VIVect3 &offset);
    int PushTranslatedVolume(int numVertices, VIVect3 *corners, int numPlanes, VIPlane *sides, const VIVect3 &offset);
    int PushBBox(VIBBox &box);
    int PushPortal(VICamera &camera, int count, VIVect3 *corners);
    int PushPortal(VIVect3 &center, float radius, int count, VIVect3 *corners, VIPlane &plane);
    int ClipByTop(int count, VIVect3 *in, int &outCount, VIVect3 **out);
    int GetTop(int &numVertices, VIVect3 **corners, int &numPlanes, VIPlane **sides);
    int GetEntry(int index, int &numVertices, VIVect3 **corners, int &numPlanes, VIPlane **sides);

    int numEntries;             // 0x00
    VIArray<VIClipEntry> entries;   // 0x04
    int numVertices;            // 0x0C
    VIArray<VIVect3> vertices;  // 0x10
    int numPlanes;              // 0x18
    VIArray<VIPlane> planes;    // 0x1C
    VIArray<VIVect3> first;     // 0x24: polygons while they are cut
    VIArray<VIVect3> second;    // 0x2C
};

class VIClipper {
public:
    int Init(int n);
    int Clear();
    int Clip(int count, VIVect3 *in, int numPlanes, VIPlane *planes, int &outCount, VIVect3 **out);

    VIArray<VIVect3> first;     // 0x00
    VIArray<VIVect3> second;    // 0x08
};

#endif
