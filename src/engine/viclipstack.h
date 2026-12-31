// VIClipStack: volumes of planes with their corners (srs/VIClipStack). VIClipper, which cuts polygons by them, is in viclipper.h.
#ifndef VICLIPSTACK_H
#define VICLIPSTACK_H

#include "vimath.h"
#include "vicamera.h"
#include "viclipper.h"
#include "vicontainers.h"

class VIClipEntry {
public:
    int numPlanes;              // 0x00
    int firstPlane;             // 0x04
    int numVertices;            // 0x08
    int firstVertex;            // 0x0C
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

#endif
