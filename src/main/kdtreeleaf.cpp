// Unit main/kdtreeGo: kdtreeLeaf, checkKDTree (whole tree).
struct PolysetHeader;

// A k-d tree bounding box: low and high bound for each axis.
struct mgkdbbox {
    int lo, hi;
} ;

struct mgkdbbox3 {
    mgkdbbox axis[3];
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
