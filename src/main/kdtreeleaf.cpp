// Unit main/kdtreeGo: kdtreeLeaf, checkKDTree (whole tree).
struct PolysetHeader;

// A k-d tree bounding box: low and high bound for each axis.
struct mgkdbbox {
    struct Axis {
        int lo, hi;
    } axis[3];
};

extern short *kdtree;
extern int curw;
extern int deathproblem;
extern int dispatchcount;

#ifdef NONMATCHING
// 36/40 aligned, 35/40 identical (size matches): only register names differ (retail takes &curw in $a2 and copies it to $t0 for the
// loop; here it stays in $t0). The loop is `if (n > 0) do { k--; ... } while (k != 0)` with a separate counter k.
// Appends a leaf (its triangle count and indices) to the tree; 1 and deathproblem when the tree is full.
int kdtreeLeaf(short *tris, int n)
{
    if (n > 30000 || curw + n + 1 > 0x10000) {
        deathproblem = 1;
        return 1;
    }
    kdtree[curw++] = n;
    if (n > 0) {
        int k = n;
        do {
            k--;
            kdtree[curw++] = *tris++;
            dispatchcount++;
        } while (k != 0);
    }
    return 0;
}
#endif

int checkKDTree(short *tree, PolysetHeader *ph, mgkdbbox box, int n);

extern "C" double ceil(double);
extern "C" double floor(double);

extern mgkdbbox *boxen;
extern char *watern;
int kdtreeGo(short *tris, int n, mgkdbbox box);

#ifdef NONMATCHING
// 39/219 aligned (0x2a4 vs 0x36c). Builds the megatile's k-d tree: a bounding box (ceil of the low corner, floor of the high corner, in
// quarter units) and a water flag per triangle, then kdtreeGo splits them. 1 when the tree can't be built.
int megatileKDTreeGenerate(PolysetHeader *ph, int n, short *out, int *used, short *tris, int limit, mgkdbbox *boxes, char *water)
{
    if (limit < n)
        return 1;
    curw = 0;
    kdtree = out;
    kdtree[curw++] = 0x4567;
    dispatchcount = 0;
    deathproblem = 0;
    boxen = boxes;
    watern = water;
    for (int i = 0; i < n; i++) {
        float *v = (float *)((char *)ph + i * 0x3C + 0x14);
        tris[i] = i;
        for (int k = 0; k < 3; k++) {
            float f = v[k] * 0.25f;
            if (f > 2000000000.0f || f < -2000000000.0f)
                deathproblem = 1;
            boxes[i].axis[k].lo = (int)ceil(f);
        }
        for (int k = 0; k < 3; k++) {
            float f = v[k - 3] * 0.25f;
            if (f > 2000000000.0f || f < -2000000000.0f)
                deathproblem = 1;
            boxes[i].axis[k].hi = (int)floor(f);
        }
        water[i] = *((unsigned char *)v + 0x10) >> 7;
    }
    if (deathproblem == 0) {
        mgkdbbox box;
        for (int i = 0; i < 3; i++) {
            box.axis[i].lo = 0x77359400;
            box.axis[i].hi = 0x88CA6C00;
        }
        *used = curw;
        if (kdtreeGo(tris, n, box) != 0 || deathproblem != 0)
            return 1;
        return 0;
    }
    return 1;
}
#endif

#ifdef NONMATCHING
// 52/253 aligned (0x2c8 vs 0x3f4). Walks the tree (the box is passed by value, so each child gets its own copy with one bound moved) and
// at the leaves checks every triangle's bounds against +-2e9, setting deathproblem when one is out of range.
int checkKDTree(short *tree, PolysetHeader *ph, mgkdbbox box, int n)
{
    short h = tree[0];
    if (h & 0x8000) {
        int axis = h & 0xFFF;
        int lo = (unsigned short)tree[1] | (tree[2] << 16);
        int hi = (unsigned short)tree[3] | (tree[4] << 16);
        short *left = tree + 10;
        mgkdbbox b = box;
        b.axis[axis].lo = lo;
        checkKDTree(left, ph, b, n);
        b = box;
        b.axis[axis].hi = hi;
        return checkKDTree(left + left[-1], ph, b, n);
    }
    for (int i = 0; i < h; i++) {
        float *v = (float *)((char *)ph + tree[1 + i] * 0x3C);
        int lo[3], hi[3];
        for (int k = 0; k < 3; k++) {
            float f = v[5 + k] * 0.25f;
            if (f > 2000000000.0f || f < -2000000000.0f)
                deathproblem = 1;
            lo[k] = (int)ceil(f);
        }
        for (int k = 0; k < 3; k++) {
            float f = v[2 + k] * 0.25f;
            if (f > 2000000000.0f || f < -2000000000.0f)
                deathproblem = 1;
            hi[k] = (int)floor(f);
        }
    }
    return 0;
}
#endif

// Checks a whole tree: starts from a box that spans everything.
int checkKDTree(short *tree, PolysetHeader *ph, int n)
{
    mgkdbbox box;
    mgkdbbox *b = &box;
    for (int i = 0; i < 3; i++) {
        b->axis[i].lo = 0x77359400;
        b->axis[i].hi = 0x88CA6C00;
    }
    return checkKDTree(tree, ph, box, n);
}
