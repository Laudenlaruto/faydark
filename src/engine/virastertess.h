// VIRasterTess: cuts polygons along planes, so that near ones are drawn right. The class is partial.
#ifndef VIRASTERTESS_H
#define VIRASTERTESS_H

#include "vimath.h"
#include "vicolor.h"

struct VITessVertex {
    VIVect3 position;           // 0x00
    VIVect3 normal;             // 0x0C
    VIColor32F color;           // 0x18
    VIVect2 uv;                 // 0x28

    void Interpolate(const VITessVertex &from, const VITessVertex &to, float t);
};

class VIRasterTess {
public:
#ifdef VIRASTERTESS_TREE
    int InitTree();
    int Tessellate(int node, int count, VITessVertex *vertices);
    int StoreResult(int count, VITessVertex *vertices);
#endif
    int Tessellate(int count, VITessVertex *vertices);
    int Split(int count, VITessVertex *in, VIPlane &plane, int &frontCount, VITessVertex *front, int &backCount, VITessVertex *back);
#ifdef VIRASTERTESS_TREE

    struct Node {
        VIPlane plane;          // 0x00
        int front;              // 0x10: the node for the part before the plane, or -1
        int back;               // 0x14
    };
    struct Part {
        int count;              // 0x00
        int first;              // 0x04: in partVertices
        int unknown8[2];
    };
    struct Result {
        int count;              // 0x00
        int first;              // 0x04: in resultVertices
    };

    Node nodes[32];             // 0x000
    int top;                    // 0x300: the last one of the parts, or -1
    Part parts[7];              // 0x304
    VITessVertex partVertices[49];  // 0x374
    VITessVertex work[2][7];    // 0xCA4
    int resultCount;            // 0xF44
    Result results[64];         // 0xF48
    VITessVertex resultVertices[1]; // 0x1148
#endif
};

#endif
