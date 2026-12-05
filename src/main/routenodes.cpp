// Route lattice nodes: 512 records of 64 bytes.
//   0x0C  unsigned short neighbours[12]  (low 15 bits)
//   0x24  short links[]                   indexed by the other node
//   0x34  short count
//   0x38  unsigned short next             (free list)
//   0x3A  short parent                    (-2 when free)
struct RouteNode {
    short x[29];
    short parent;
    short rest[2];
};

extern unsigned char nodes_00438F08[];
extern int nodeused;
extern int freeroot;

// Frees node `n` and everything that was hanging off it.
void routeUnrollVnode(int n)
{
    unsigned char *b = nodes_00438F08;
    int o = n * 64;
    int off = o + 0x30;
    unsigned char *e = (unsigned char *)(off + (int)b);
    int p = *(short *)(e + 10);
    int cnt;
    int i;
    if (p == -2)
        return;
    *(unsigned short *)(e + 8) = freeroot;
    *(short *)(e + 10) = -2;
    freeroot = n;
    nodeused--;
    cnt = *(short *)(e + 4);
    *(short *)(e + 4) = 0;
    for (i = 0; i < cnt; i++) {
        unsigned int c = ((unsigned short *)(o + (nodes_00438F08 + 12)))[i] & 0x7FFF;
        RouteNode *nb = (RouteNode *)nodes_00438F08;
        short *q = (short *)((unsigned char *)nb + 4);
        q[16 + c * 32 + p] = -1;
        if (nb[c].parent == p)
            routeUnrollVnode(c);
    }
}
