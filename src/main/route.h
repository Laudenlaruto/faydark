#ifndef ROUTE_H
#define ROUTE_H

#include "item.h"

// Route lattice node: 512 records of 64 bytes in nodes_00438F08.
struct RouteLatticeNode {
    Point3 pos;                     // 0x00
    unsigned short neighbours[12];  // 0x0C (low 15 bits)
    short links[8];                 // 0x24 indexed by the other node
    short count;                    // 0x34
    short pad36;                    // 0x36
    unsigned short next;            // 0x38 free list
    short parent;                   // 0x3A (-2 when free)
    int f3C;                        // 0x3C
};

// Cache entry of 8 recently used clusters (0x20 bytes each) in clustercache.
struct RouteCluster {
    int node;                       // 0x00
    int lastUsed;                   // 0x04
    int pad08[4];
    int state;                      // 0x18 (-2 when free)
    int pad1C;
};

extern RouteLatticeNode nodes_00438F08[512];
extern RouteCluster clustercache[8];
extern int nodecount;
extern int nodeused;
extern int freeroot;

struct _worldHeader;
extern _worldHeader *world;
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0,
            unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, float width);
void routeAddNode(Point3 p);
void routeDrawLattice();
void routeClear();

#endif
