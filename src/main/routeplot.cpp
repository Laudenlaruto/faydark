// routePlot (unit main/routeClear): plans the oldest request of the route queue.
//
// The world has a lattice of waypoints (nodes_00438F08, the first nodecount of them are fixed). A place that somebody
// walks from or to is not a waypoint, so it gets nodes of its own that are tied into the lattice: a "cluster". The last 8
// clusters are kept (clustercache), each with a number that indexes RouteLatticeNode::links. routePlot finds or makes the
// clusters of both ends and searches the cheapest way between them with a binary heap (Dijkstra).
#include "creature.h"
#include "routenode.h"
#include "world.h"

#define ROUTE_FAR 1e20f

// One of the 16 lattice points nearest to a place. A node number of 512 or more stands for a point on the edge between two
// nodes: 512 + 512 * a + b.
struct RouteLink {
    int node;                       // 0x00 (-1 = empty)
    float dist;                     // 0x04
    Point3 pos;                     // 0x08
};

struct RouteHeap {
    RouteLatticeNode *node;
    float cost;
};

struct RouteBuffer {
    int x, y;
};

extern RouteLink routeLinks[16];
extern RouteHeap heap[512];
extern Point3 route_dirs[8];
extern int route_generation;
extern int heapcount;

extern "C" void qsort(void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
template <class T> void swap(T &a, T &b);
int rlcompare(const void *a, const void *b);     // by RouteLink::dist (gameobject.cpp)

#ifdef NONMATCHING
// NONMATCHING: 4771 of 4827 instructions with register names and stack offsets ignored; exact up to 0x18E0 but for the stack
// offsets. What differs (offsets in retail; build/t/handover/README.txt of the run had the details):
//  - Retail's frame has 4 x 80 bytes that nothing uses, one for each expansion of routeFindLinks (sp+0x40, 0x160, 0x2E0, 0x400),
//    right behind the int and the float that routeInsertLink swaps. They belong to the loop over a node's neighbours, which
//    retail runs with an empty body. Ours is 320 bytes smaller for that reason.
//  - 0x1F20 and its copy at 0x401C: retail keeps the addresses of the last two Point3 of routeConnect in registers when it is
//    expanded in routeMakeCircle: the loop pass moved two things more out of that loop before it came to them. The registers
//    up to 0x2700 follow from that.
//  - 0x4264: the constant -1 is loaded a few instructions earlier.
//  - 0x4744: retail works out nodes + to * 64 + 0x30 ahead of the distance to a neighbour, as if the loop read a field of that
//    node (count, heapIndex, next or parent) and did not use it.
// Tests only, not in the code (rows of the exact comparison; this version: 881): 80 bytes of plain data in the empty loop over the neighbours (an
// array that nothing uses) give 438 and retail's frame; five unused Point3, which take as much, give 836. With an unused read of the neighbour's count in
// the search loop as well: 255. Nearly all of those seem to follow from 0x1FFC (and its copy), where retail keeps the address of a Point3 of routeConnect
// in the loop and ours moves it out. Assumed, not proved: the loop pass weighs the loop's length (848 instructions here) against a limit that falls with
// every value moved, so retail's loop was longer at that moment.
inline double fabs(double x) { return __builtin_fabs(x); }

// Puts a lattice point into routeLinks (sorted by distance) if it is nearer than the last one there.
inline void routeInsertLink(int node, float dist)
{
    if (dist > routeLinks[15].dist)
        return;
    for (int i = 0; i < 16; i++) {
        if (dist < routeLinks[i].dist) {
            swap(routeLinks[i].node, node);
            swap(routeLinks[i].dist, dist);
        }
    }
}

// Fills routeLinks with the 16 lattice nodes nearest to `p`.
inline void routeFindLinks(const Point3 &p)
{
    for (int i = 0; i < 16; i++) {
        routeLinks[i].node = -1;
        routeLinks[i].dist = ROUTE_FAR;
    }
    for (int n = 0; n < nodecount; n++) {
        float dist = routeDistance(nodes_00438F08[n].pos, p);
        routeInsertLink(n, dist);
        for (int i = 0; i < nodes_00438F08[n].count; i++) {
        }
    }
}

// Gives node `from` a way to node `to`; `to` remembers its nearest node of the cluster.
inline void routeAddLink(int from, int to, float dist, int cluster)
{
    routeAddNeighbour(from, to);
    if (dist < routeDistance(nodes_00438F08[nodes_00438F08[to].links[cluster]].pos, nodes_00438F08[to].pos))
        nodes_00438F08[to].links[cluster] = from;
}

inline int routeIsClear(const Point3 &from, const Point3 &to)
{
    return worldHitscan(world, from, to - from, 1.0f, 3) < 0.0f;
}

// Makes a node at `p` and ties it to the lattice points in routeLinks that can be reached in a straight line.
inline int routeEdgeFrom(int node) { return (node - 512) / 512; }
inline int routeEdgeTo(int node) { return (node - 512) % 512; }

inline void routePlaceLinks(const Point3 &p)
{
    int i;
    for (i = 0; i < 16; i++) {
        if (routeLinks[i].node == -1)
            break;
        if (routeLinks[i].node < 512) {
            routeLinks[i].pos = nodes_00438F08[routeLinks[i].node].pos;
            routeLinks[i].dist = routeDistance(routeLinks[i].pos, p);
        } else {
            int b = routeEdgeTo(routeLinks[i].node);
            int a = routeEdgeFrom(routeLinks[i].node);
            const Point3 &from = nodes_00438F08[b].pos;
            const Point3 &to = nodes_00438F08[a].pos;
            float t = ((p.x - from.x) * (to.x - from.x) + (p.y - from.y) * (to.y - from.y) + (p.z - from.z) * (to.z - from.z)) /
                      routeDistanceSq(to, from);
            if (t >= 0.0f && t <= 1.0f) {
                Point3 at;
                at.x = from.x + t * (to.x - from.x);
                at.y = from.y + t * (to.y - from.y);
                at.z = from.z + t * (to.z - from.z);
                routeLinks[i].pos = at;
                routeLinks[i].dist = routeDistance(routeLinks[i].pos, p);
            } else {
                routeLinks[i].dist = ROUTE_FAR;
            }
        }
    }
    qsort(routeLinks, i, sizeof(RouteLink), rlcompare);
}

inline int routeConnect(const Point3 &p, int cluster)
{
    routePlaceLinks(p);
    int n = routeNewNode(p, cluster);
    for (int i = 0; i < 16; i++) {
        if (routeLinks[i].node == -1 || routeLinks[i].dist == ROUTE_FAR)
            break;
        if (nodes_00438F08[n].count >= 12)
            break;
        if (!routeIsClear(p, routeLinks[i].pos))
            continue;
        if (routeLinks[i].node < 512) {
            int to = routeLinks[i].node;
            if (nodes_00438F08[to].count >= 12)
                continue;
            routeAddLink(n, to, routeLinks[i].dist, cluster);
        } else {
            int b = routeEdgeTo(routeLinks[i].node);
            int a = routeEdgeFrom(routeLinks[i].node);
            if (nodes_00438F08[b].count >= 12 || nodes_00438F08[a].count >= 12)
                continue;
            int mid = routeNewNode(routeLinks[i].pos, cluster);
            routeAddLink(n, mid, routeLinks[i].dist, cluster);
            routeAddLink(mid, b, routeDistance(routeLinks[mid].pos, routeLinks[b].pos), cluster);
            routeAddLink(mid, a, routeDistance(routeLinks[mid].pos, routeLinks[a].pos), cluster);
        }
    }
    return n;
}

// The node of a new cluster that is just the place itself.
inline int routeMakePoint(const Point3 &p, int cluster)
{
    routeFindLinks(p);
    return routeConnect(p, cluster);
}

// The centre node of a new cluster that also has 8 nodes in a circle around it; mode 1: no further than one can see.
inline int routeMakeCircle(const Point3 &p, float radius, int mode, int cluster)
{
    routeFindLinks(p);
    int centre = routeNewNode(p, cluster);
    for (int i = 0; i < 8; i++) {
        Point3 dir = route_dirs[i];
        dir *= radius;
        if (mode == 1) {
            float t = worldHitscanWithObjects(world, p, dir, 1.0f, 0, 0, 0, 0);
            if (t > 0.0f)
                dir *= t;
        }
        Point3 at = p + dir;
        routeAddLink(centre, routeConnect(at, cluster), 0.0f, cluster);
    }
    return centre;
}

// The cluster of a place: a cached one that is near enough, or a new one. mode -1 = just the place itself, otherwise (what
// RouteQueue::f2C says) also 8 points in a circle of `radius` around it: 0 = any, 1 = no further than one can see (shoot),
// 2 = as 0.
inline int routeGetCluster(Point3 p, int mode, float radius)
{
    float nearest = ROUTE_FAR;
    int best = -1;
    for (int i = 0; i < 8; i++) {
        if (clustercache[i].state != mode)
            continue;
        float dist = fabs(clustercache[i].radius - radius) * 4.0 + routeDistance(clustercache[i].pos, p);
        if (dist < nearest) {
            nearest = dist;
            best = i;
        }
    }
    if (nearest < 24.0f) {
        clustercache[best].lastUsed = drawFrameNm;
        return best;
    }

    int c = routeNewCluster();
    clustercache[c].radius = radius;
    clustercache[c].pos = p;
    clustercache[c].lastUsed = drawFrameNm;
    clustercache[c].f1C = 0;
    if (mode == -1)
        clustercache[c].node = routeMakePoint(p, c);
    else
        clustercache[c].node = routeMakeCircle(p, radius, mode, c);
    clustercache[c].state = mode;
    return c;
}

inline void heapSwap(int a, int b)
{
    swap(heap[a], heap[b]);
    heap[a].node->heapIndex = a;
    heap[b].node->heapIndex = b;
}

inline int heapParent(int i) { return (i + 1) / 2 - 1; }

// Moves the entry `i` of the heap up until its parent is cheaper.
inline void heapUp(int i)
{
    while (i != 0 && heap[heapParent(i)].cost > heap[i].cost) {
        heapSwap(i, heapParent(i));
        i = heapParent(i);
    }
}

// Offers a way to node `n` that costs `cost` and comes from node `from`.
inline void routeReach(int n, int from, float cost)
{
    RouteLatticeNode *node = &nodes_00438F08[n];
    if (node->generation != route_generation) {
        node->generation = route_generation;
        node->heapIndex = -1;
    }
    if (node->heapIndex == -2)
        return;
    if (node->heapIndex == -1) {
        heap[heapcount].node = node;
        node->heapIndex = heapcount;
        heap[heapcount].cost = ROUTE_FAR;
        node->next = from;
        heapcount++;
    }
    if (cost < heap[node->heapIndex].cost) {
        heap[node->heapIndex].cost = cost;
        heapUp(nodes_00438F08[n].heapIndex);
    }
}

// Takes the cheapest node off the heap.
inline void routePop(int &n, float &cost)
{
    n = heap[0].node - nodes_00438F08;
    cost = heap[0].cost;
    heapcount--;
    heapSwap(0, heapcount);
    heap[heapcount].node->heapIndex = -2;
    int i = 0;
    int child = 1;
    while (child < heapcount - 1) {
        if (heap[child].cost > heap[child + 1].cost)
            child++;
        if (heap[i].cost > heap[child].cost) {
            heapSwap(i, child);
            i = child;
            child = i * 2 + 1;
        } else
            return;
    }
    if (child == heapcount - 1 && heap[i].cost > heap[child].cost)
        heapSwap(i, child);
}

inline void heapClear()
{
    route_generation++;
    heapcount = 0;
}

void routePlot(RouteQueue &q)
{
    int goal;
    q.from.z += 36.0f;
    q.to.z += 36.0f;
    int goalCluster = routeGetCluster(q.to, q.f2C, q.radius);
    int startCluster = routeGetCluster(q.from, -1, 0.0f);

    goal = clustercache[goalCluster].node;
    heapClear();
    routeReach(clustercache[startCluster].node, -1, 0.0f);
    while (heapcount) {
        int n;
        float cost;
        routePop(n, cost);
        RouteLatticeNode *node = &nodes_00438F08[n];
        if (n == goal) {
            int count = 0;
            for (int at = node->next; at != -1 && count < q.flag; at = nodes_00438F08[at].next) {
                q.buffer[count].x = (int)nodes_00438F08[at].pos.x;
                q.buffer[count].y = (int)nodes_00438F08[at].pos.y;
                count++;
            }
            for (int i = 0; i < count / 2; i++)
                swap(q.buffer[i], q.buffer[count - 1 - i]);
            if (count != q.flag)
            {
                q.buffer[count].x = -1;
                q.buffer[count].y = -1;
            }
            ((GameObject *)q.list.first->object)->msg_route(1);
            listRemove(q.list.first);
            return;
        }
        for (int i = 0; i < node->count; i++) {
            int to = node->neighbours[i].node();
            routeReach(to, n, cost + routeDistance(nodes_00438F08[n].pos, nodes_00438F08[to].pos));
        }
        int to = node->links[goalCluster];
        if (to != -1)
            routeReach(to, n, cost + routeDistance(nodes_00438F08[n].pos, nodes_00438F08[to].pos));
    }
    ((GameObject *)q.list.first->object)->msg_route(0);
    listRemove(q.list.first);
}
#endif
