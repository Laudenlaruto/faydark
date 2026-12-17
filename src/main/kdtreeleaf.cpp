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
// 17/41 aligned (0xa4 vs 0xa0): retail keeps n in a register, lays the die path out first and ends with a pointer-increment
// loop (blez guard, bnez back-branch); an index loop is worse (0xb0).
// Appends a leaf (its triangle count and indices) to the tree; 1 and deathproblem when the tree is full.
int kdtreeLeaf(short *tris, int n)
{
    if (n > 30000 || curw + n + 1 > 0x10000) {
        deathproblem = 1;
        return 1;
    }
    kdtree[curw++] = n;
    for (; n > 0; n--) {
        kdtree[curw++] = *tris++;
        dispatchcount++;
    }
    return 0;
}
#endif

int checkKDTree(short *tree, PolysetHeader *ph, mgkdbbox box, int n);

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
