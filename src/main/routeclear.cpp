// Route lattice (unit main/routeClear).
#include "creature.h"
#include "route.h"

void routeClear()
{
    int free;
    int i;
    int j;
    nodecount = 0;
    nodeused = 0;
    for (i = 0; i < 512; i++) {
        nodes_00438F08[i].f3C = -1;
        if (i == 511)
            nodes_00438F08[i].next = -1;
        else
            nodes_00438F08[i].next = i + 1;
        nodes_00438F08[i].parent = -2;
        for (j = 7; j >= 0; j--)
            nodes_00438F08[i].links[j] = -1;
    }
    free = -2;
    for (j = 7; j >= 0; j--)
        clustercache[j].state = free;
    freeroot = 0;
}

#ifdef NONMATCHING
// NONMATCHING 48/143 aligned (0x234 vs 0x23c): the inlined routeUnrollVnode keeps the node base in a register
// across the recursive call, retail re-materializes it; frame 0x80 vs 0x70. Permuter best 8720.
extern int drawFrameNm;

// Frees node `n` and everything that was hanging off it.
inline void routeUnrollVnode(int n)
{
    RouteLatticeNode *e = &nodes_00438F08[n];
    int p = e->parent;
    int cnt;
    int i;
    if (p == -2)
        return;
    e->next = freeroot;
    e->parent = -2;
    freeroot = n;
    nodeused--;
    cnt = e->count;
    e->count = 0;
    for (i = 0; i < cnt; i++) {
        unsigned int c = e->neighbours[i] & 0x7FFF;
        nodes_00438F08[c].links[p] = -1;
        if (nodes_00438F08[c].parent == p)
            routeUnrollVnode(c);
    }
}

void routeAddNode(Point3 p)
{
    RouteLatticeNode *n;
    int best;
    int idx;
    int k;
    while (freeroot == -1) {
        best = -1;
        idx = -1;
        for (k = 0; k < 8; k++) {
            if (clustercache[k].state == -2)
                continue;
            int age = drawFrameNm - clustercache[k].lastUsed;
            if (age > best) {
                best = age;
                idx = k;
            }
        }
        routeUnrollVnode(clustercache[idx].node);
        clustercache[idx].state = -2;
    }
    n = &nodes_00438F08[freeroot];
    n->pos = p;
    nodeused++;
    freeroot = n->next;
    n->parent = -1;
    n->count = 0;
    n->pos.z = worldFindHeight(world, p, 6.0f) + 36.0f;
}
#endif

#ifdef NONMATCHING
// NONMATCHING 40/140 aligned (0x1ec vs 0x230): retail keeps the node pointers (node, node + 0x30, base) in
// s-registers and spills two induction pointers to sp+0x50/0x54; its Point3 temporaries sit at sp+0x10..0x40.
// Debug view of the lattice: a sprite on every node (node 9 bigger and yellow) and a line to each neighbour.
void routeDrawLattice()
{
    int i;
    int k;
    for (i = 0; i < nodecount; i++) {
        RouteLatticeNode *n = &nodes_00438F08[i];
        if (i == 9)
            P_FaceSprite(nodes_00438F08[9].pos, 2000.0f, 10000.0f, 255, 255, 64, 16, haloTexture1, 0, 2);
        else
            P_FaceSprite(n->pos, 1000.0f, 10000.0f, 64, 255, 64, 16, haloTexture1, 0, 2);
        for (k = 0; k < n->count; k++)
            P_Line(n->pos, nodes_00438F08[n->neighbours[k] & 0x7FFF].pos, 64, 255, 64, 32, 64, 255, 64, 0,
                   1000.0f);
    }
}
#endif
