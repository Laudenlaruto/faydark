// The start-up code of the unit that begins with route_generation: the tables of the route search.
#include "vec.h"

int route_generation = 0;

struct RouteLink {
    int node;                       // 0x00 (-1 = empty)
    float dist;                     // 0x04
    Point3 pos;                     // 0x08
};
RouteLink routeLinks[16];

struct RouteHeap {
    struct RouteLatticeNode *node;
    float cost;
    RouteHeap() {}
};
RouteHeap heap[512];

Point3 route_dirs[8];
