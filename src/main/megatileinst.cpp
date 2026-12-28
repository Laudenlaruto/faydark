// Unit main/MegatileInst.
#include "megatileinst.h"
#include "swap.h"
#include "vehicle.h"
#include "vec.h"

struct MegatileInstBank {
    int unk0;
    void *unk4;
    int unk8;
};

// (test is defined before the lookups it calls, as in the original: below them its delay slots come out filled.)
extern "C" void *memset(void *, int, unsigned int);
void megatileBankInit(MegatileInstBank *bank, void *base);

// get and getEdge as test has them inlined: only the retry goes through the real function.
static inline int *cellAt(MGWorldmap *g, int x, int y)
{
    if (x >= g->x0 && x < g->x1 && y >= g->y0 && y < g->y1)
        return &g->cell[(x + 64) % 32][(y + 64) % 32];
    if (g->spanTo(x, y))
        return &g->dummy;
    return g->get(x, y);
}

static inline unsigned char *edgeAt(MGWorldmap *g, int layer, int x, int y)
{
    if (x >= g->x0 && x < g->x1 && y >= g->y0 && y < g->y1)
        return &g->edge[layer][(x + 64) % 32][(y + 64) % 32];
    if (g->spanTo(x, y))
        return &g->edgeDummy;
    return g->getEdge(layer, x, y);
}

extern int mt_dx[4];
extern int mt_dy[4];

extern MGGlobals *mgg;

struct LevelSeed {
    char name[16];                      // 0x00
    char tag[8];                        // 0x10
    signed char flag;                   // 0x18
    char pad19[3];
    int seed;                           // 0x1C
};

extern LevelSeed levelSeeds[128];
extern "C" int sprintf(char *, const char *, ...);
extern "C" unsigned int strlen(const char *);
extern "C" void scePrintf(const char *, ...);

extern unsigned int eRandState;

struct Point2 {
    float x, y;
    Point2() {}
    ~Point2() {}
};

struct MegatileDef {
    signed char a0, a1, a2, a3, a4, a5, a6, a7, a8, a9;
};

extern MegatileDef mt_tiledata[];

extern "C" double pow(double, double);

static inline float randomFraction()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return (int)(eRandState >> 16) * (1.0f / 65536.0f);
}

static inline float quality(MegatileInst *m, int x, int y, double a, double b)
{
    int n;
    if (y == -1)
        a = 0;
    n = m->getExitCount();
    if (n == 1)
        n = 2;
    double f = 1.0 - 2.0 / pow(2.0, n - 2);
    return pow(2.0, a * m->calcCurvi(x, y) + b * f);
}

extern "C" void longjmp(int *, int);

struct Megatile;
void megatileItemInit(Megatile *m, void *off);

struct EdgeTable {
    int pad00[2];
    struct Row {
        int count;
        int data;                   // an offset until megatileInit
    } a[33], b[33];                 // 0x08, 0x110
};

// The megatile data file's root: banks, tiles and the route conditions, all stored as file offsets.
struct MegatileRoot {
    char pad000[0x1C];
    int bankCount;                  // 0x1C
    MegatileInstBank *banks;        // 0x20
    int itemCount;                  // 0x24
    char *items;                    // 0x28: itemCount megatiles of 0xCC bytes
    char pad02C[4];
    short hasTable;                 // 0x30
    char pad032[2];
    EdgeTable *table;               // 0x34
    int mode;                       // 0x38
    char pad03C[0x18];
    int count;                      // 0x54
    int list[1];                    // 0x58
    char pad05C[0x29C];
    struct Extra {                  // 0x2F8
        int mode;
        int count;
        int list[4];
        struct Cond {
            signed char type;
            char pad01[3];
            int name;
            int start;
            int exit;
        } cond[8];                  // 0x310
    } extra;
};

extern MegatileRoot *mgrg;
void mtcInitialize();

extern int mt_reverse[4];
extern int mtcExit;
float mtcGetCurvi(int b, float w, const char *name);
float mtcGetBranchi(int b, float w, const char *name);
float mtcGetweight(int b, float w, const char *name, const char *bank);

// Relocates the megatile data after it is loaded: every offset in it becomes a pointer, then picks the route.
void megatileInit(MegatileRoot *root, void *world)
{
    int off = (int)world;
    int i;
    mgrg = root;
    root->banks = (MegatileInstBank *)((char *)root->banks + off);
    root->items += off;
    for (i = 0; i < root->bankCount; i++)
        megatileBankInit(&root->banks[i], world);
    for (i = 0; i < root->itemCount; i++)
        megatileItemInit((Megatile *)(root->items + i * 0xCC), world);
    if (root->table)
        root->table = (EdgeTable *)((char *)root->table + off);
    switch (root->hasTable) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        EdgeTable *t = root->table;
        for (i = 0; i < 0x21; i++) {
            t->a[i].data += off;
            t->b[i].data += off;
        }
        break;
    }
    switch (root->mode) {
    case 1:
        root->count += off;
        break;
    case 2:
        for (i = 0; i < root->count; i++)
            root->list[i] += off;
        for (i = 0; i < root->count; i++) {
            for (int j = 0; j < root->count; j++) {
            }
        }
        break;
    }
    switch (root->extra.mode) {
    case 0:
        break;
    case 1:
        for (i = 0; i < root->extra.count; i++)
            root->extra.list[i] += off;
        break;
    }
    for (i = 0; i < 8 && mgrg->extra.cond[i].type; i++) {
        if (mgrg->extra.cond[i].type == 1)
            mgrg->extra.cond[i].name += off;
        mgrg->extra.cond[i].start += off;
        mgrg->extra.cond[i].exit += off;
    }
    mtcInitialize();
}

// Frees the slot, then runs the first entry that can be (the selected one first) and destroys the instance when one does.
void MGInst::cycle(MGGlobals *g)
{
    int i;
    g->deactivate(this);
    if (selected != -1 && entries[selected].state == 0 && doEntry(selected, g)) {
        destroy(g);
        if (owner)
            owner->childKilled(this, g);
        return;
    }
    for (i = 0; i < mega->getExitCount(); i++) {
        if (entries[i].state == 0 && doEntry(i, g)) {
            destroy(g);
            if (owner)
                owner->childKilled(this, g);
            return;
        }
    }
}

#ifdef NONMATCHING
// NONMATCHING: 463 of 467 instructions in place, same size: retail keeps the 1 that `joined` is compared with in v0, the
// register of the return value, ours in v1.
// 126/467 aligned (0x664 vs 0x74c). The addPossible arguments after the position (z, the neighbour's exit, the entry) are guesses.
// Works out, for every entry of the instance that is still free, which megatiles could be attached there (weighted by the
// route's curviness and branchiness); 1 when the instance can't be completed.
int MGInst::init(MGGlobals *g)
{
    int joined = 0;
    int ok = 1;
    for (int i = 0; i < mega->getExitCount(); i++) {
        MGInst *id = (MGInst *)*g->get(mega->getExitXpos(i) + x, mega->getExitYpos(i) + y);
        if (id == owner) {
            if (id == 0) {
                entries[i].state = 0;
            } else {
                entries[i].state = 1;
                joined++;
            }
        } else if (id) {
            entries[i].state = 0;
            ok = 0;
        } else {
            entries[i].state = 0;
        }
        entries[i].child = 0;
    }
    if (owner == 0 && joined != 0)
        return 1;
    if (owner != 0 && joined != 1)
        return 1;
    if (selected != -1 && entries[selected].state == 1)
        return 1;
    if (!ok)
        return 1;
    int i, k;
    for (i = 0; i < mega->getExitCount(); i++) {
        if (entries[i].state == 0) {
            if (i == selected) {
                exits[i].b = b;
                exits[i].weight = weight + mega->dist(c, i);
            } else {
                exits[i].b = b + 1;
                exits[i].weight = mega->dist(c, i);
            }
            exits[i].count = 0;
            exits[i].total = 0.0f;
            int nx = x + mega->getExitXpos(i) - mt_dx[mega->getExitDir(i)];
            int ny = y + mega->getExitYpos(i) - mt_dy[mega->getExitDir(i)];
            int nz = a + mega->getExitZpos(i);
            float curvi = mtcGetCurvi(exits[i].b, exits[i].weight, (const char *)mega->rot);
            float branchi = mtcGetBranchi(exits[i].b, exits[i].weight, (const char *)mega->rot);
            for (int n = 0; n < mgrg->bankCount; n++) {
                MegatileInstBank *bank = &mgrg->banks[n];
                float w = mtcGetweight(exits[i].b, exits[i].weight, (const char *)mega->rot, (const char *)bank->unk0);
                int isExit = bank->unk0 == mtcExit;
                if (w != 0.0f) {
                    for (k = 0; k < bank->unk8; k++) {
                        MegatileInst *cand = &((MegatileInst *)bank->unk4)[k];
                        if (cand->tile != mega->tile) {
                            for (int e = 0; e < cand->getExitCount(); e++) {
                                if (mega->getExitDir(i) == mt_reverse[cand->getExitDir(e)]) {
                                    int px = nx - cand->getExitXpos(e);
                                    int py = ny - cand->getExitYpos(e);
                                    int pz = nz - cand->getExitZpos(e);
                                    if (g->test(px, py, cand)) {
                                        if (cand->getExitCount() == 1 || isExit) {
                                            exits[i].addPossible(cand, px, py, pz, e, -1, w * quality(cand, e, -1, curvi, branchi));
                                        } else {
                                            for (int out = 0; out < cand->getExitCount(); out++) {
                                                if (e != out)
                                                    exits[i].addPossible(cand, px, py, pz, e, out, w * quality(cand, e, out, curvi, branchi));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (exits[i].count == 0)
                return 1;
            if (exits[i].count > 128)
                exits[i].count = 128;
        }
    }
    return 0;
}
#endif

// Tries the exits of entry `i` in a random order until one of the megatiles it offers fits and comes up; 0 when one did,
// 1 when none was left.
int MGInst::doEntry(int i, MGGlobals *g)
{
    while (exits[i].count) {
        int k = exits[i].pickRandom();
        if (g->test(exits[i].e[k].a, exits[i].e[k].b, exits[i].e[k].mega)) {
            MGInst *inst = g->createNewInstance(exits[i].e[k].mega, exits[i].e[k].a, exits[i].e[k].b, exits[i].e[k].c, exits[i].b, exits[i].weight, exits[i].e[k].d, exits[i].e[k].f, this);
            if (!inst->init(g)) {
                entries[i].state = 3;
                entries[i].child = inst;
                g->activate(inst);
                return 0;
            }
            for (int j = 0; j < inst->mega->getExitCount(); j++) {
                if (inst->entries[j].state == 3)
                    inst->entries[j].child->destroy(g);
            }
            g->removeInstance(inst);
        }
    }
    return 1;
}

// Picks an exit at random by weight and takes it out of the pool; 0 (and an emptied pool) when the roll runs off the end.
int MGInst::Exits::pickRandom()
{
    int i;
    float tot = total;
    float r;
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    r = (float)(int)(eRandState >> 16) * (1.0f / 65536.0f) * tot;
    for (i = 0; i < 128; i++) {
        r -= e[i].weight;
        if (r < 0.0f)
            break;
    }
    if (i == 128) {
        count = 0;
        return 0;
    }
    count--;
    total = tot - e[i].weight;
    e[i].weight = 0.0f;
    if (total <= e[i].weight && count != 0)
        count = 0;
    return i;
}

// Stamps the megatile into the map: its solid cells get `inst`, and the edge flags (layer 0 across the columns, layer 1
// across the rows) go on every cell next to a solid one.
void MGWorldmap::place(MegatileInst *m, int x, int y, MGInst *inst)
{
    int i, j;
    for (i = 0; i < m->getWidth(); i++)
        for (j = 0; j < m->getHeight(); j++)
            if (m->getSolidity(i, j))
                *cellAt(this, x + i, y + j) = (int)inst;
    for (i = 0; i < m->getWidth() + 1; i++)
        for (j = 0; j < m->getHeight(); j++) {
            int f = i != 0 && m->getSolidity(i - 1, j);
            if (i != m->getWidth() && m->getSolidity(i, j))
                f = 1;
            if (f) {
                unsigned char *edge = edgeAt(this, 0, x + i, y + j);
                *edge = m->getEdgeflag(0, i, j);
            }
        }
    for (i = 0; i < m->getWidth(); i++)
        for (j = 0; j < m->getHeight() + 1; j++) {
            int f = j != 0 && m->getSolidity(i, j - 1);
            if (j != m->getHeight() && m->getSolidity(i, j))
                f = 1;
            if (f) {
                unsigned char *edge = edgeAt(this, 1, x + i, y + j);
                *edge = m->getEdgeflag(1, i, j);
            }
        }
}

// 20/421 aligned (0x1c0 vs 0x694): retail inlines the window lookups (as in place) instead of calling get/getEdge.
// Takes a megatile off the map: its cells are cleared, and so are the edges that no longer have a placed cell on either side.
void MGWorldmap::remove(MegatileInst *m, int x, int y)
{
    int i, j;
    for (i = 0; i < m->getWidth(); i++)
        for (j = 0; j < m->getHeight(); j++)
            if (m->getSolidity(i, j))
                *cellAt(this, x + i, y + j) = 0;
    for (i = 0; i < m->getWidth() + 1; i++)
        for (j = 0; j < m->getHeight() + 1; j++) {
            if ((unsigned)*cellAt(this, x + i, y + j) < 2 && (unsigned)*cellAt(this, x + i - 1, y + j) < 2)
                *edgeAt(this, 0, x + i, y + j) = 0;
            if ((unsigned)*cellAt(this, x + i, y + j) < 2 && (unsigned)*cellAt(this, x + i, y + j - 1) < 2)
                *edgeAt(this, 1, x + i, y + j) = 0;
        }
}

// 1 when the megatile fits at (x, y): no solid cell is taken and every edge flag agrees with the one already there.
int MGWorldmap::test(int x, int y, MegatileInst *m)
{
    int i, j, l;
    for (i = 0; i < m->getWidth(); i++)
        for (j = 0; j < m->getHeight(); j++)
            if (m->getSolidity(i, j) && *cellAt(this, x + i, y + j))
                return 0;
    for (i = 0; i < m->getWidth(); i++)
        for (j = 0; j < m->getHeight(); j++)
            for (l = 0; l < 2; l++)
                if (m->getEdgeflag(l, i, j) && *edgeAt(this, l, x + i, y + j) &&
                    m->getEdgeflag(l, i, j) != *edgeAt(this, l, x + i, y + j))
                    return 0;
    l = 1;
    j = m->getHeight();
    for (i = 0; i < m->getWidth(); i++)
        if (m->getEdgeflag(l, i, j) && *edgeAt(this, l, x + i, y + j) &&
            m->getEdgeflag(l, i, j) != *edgeAt(this, l, x + i, y + j))
            return 0;
    l = 0;
    i = m->getWidth();
    for (j = 0; j < m->getHeight(); j++)
        if (m->getEdgeflag(l, i, j) && *edgeAt(this, l, x + i, y + j) &&
            m->getEdgeflag(l, i, j) != *edgeAt(this, l, x + i, y + j))
            return 0;
    return 1;
}

// The edge flag at cell (x, y) of the megatile for the direction `rot`, both turned by the megatile's orientation.
int MegatileInst::getEdgeflag(int rot, int x, int y) const
{
#define T ((MegatileTile *)tile)
    int d = rot - orient;
    while (d < 0)
        d += 4;
    switch (orient) {
    case 0:
        break;
    case 1:
        swap(x, y);
        y = T->height - y - 1;
        break;
    case 2:
        x = T->width - x - 1;
        y = T->height - y - 1;
        break;
    case 3:
        swap(x, y);
        x = T->width - x - 1;
        break;
    }
    if (d == 2) {
        x++;
        d = 0;
    }
    if (d == 3) {
        y++;
        d = 1;
    }
    return T->edge[d][x][y];
#undef T
}

// The x of exit `i` once the megatile is turned.
int MegatileInst::getExitXpos(int i) const
{
#define T ((MegatileTile *)tile)
    int adj;
    if (T->exits[i].wide &&
        (((T->exits[i].side == 2 || T->exits[i].side == 0) && orient == 1) ||
         ((T->exits[i].side == 1 || T->exits[i].side == 3) && orient == 2)))
        adj = 1;
    else
        adj = 0;
    switch (orient) {
    case 0:
        return T->exits[i].x - adj;
    case 1:
        return T->height - T->exits[i].y - adj - 1;
    case 2:
        return T->width - T->exits[i].x - adj - 1;
    case 3:
        return T->exits[i].y - adj;
    }
#undef T
    return 0;
}

// The y of exit `i` once the megatile is turned.
int MegatileInst::getExitYpos(int i) const
{
#define T ((MegatileTile *)tile)
    int adj;
    if (T->exits[i].wide &&
        (((T->exits[i].side == 2 || T->exits[i].side == 0) && orient == 2) ||
         ((T->exits[i].side == 1 || T->exits[i].side == 3) && orient == 3)))
        adj = 1;
    else
        adj = 0;
    switch (orient) {
    case 0:
        return T->exits[i].y - adj;
    case 1:
        return T->exits[i].x - adj;
    case 2:
        return T->height - T->exits[i].y - adj - 1;
    case 3:
        return T->width - T->exits[i].x - adj - 1;
    }
#undef T
    return 0;
}

#ifdef NONMATCHING
extern "C" double sqrt(double);

// 132/187 aligned (0x2ec vs 0x2b8): same blocker as calcCurvi, retail keeps (side + orient) % 4 as srl/sll/subu where this folds to andi.
// The distance from the megatile's exit `a` to its exit `b`, where a wide exit counts from the middle of its two cells and
// exit a's own step out of the megatile is taken off.
float MegatileInst::dist(int a, int b) const
{
#define S(i) ((unsigned)(((MegatileTile *)tile)->exits[i].side + orient))
#define ODD(i) (S(i) / 4 * 4 == S(i) - 1 || S(i) / 4 * 4 == S(i) - 3)
#define EVEN(i) (S(i) == S(i) / 4 * 4 || S(i) / 4 * 4 == S(i) - 2)
#define WIDE(i) (((MegatileTile *)tile)->exits[i].wide)
    float xa = getExitXpos(a);
    if (WIDE(a) && ODD(a))
        xa += 0.5;
    float ya = getExitYpos(a);
    if (WIDE(a) && EVEN(a))
        ya += 0.5;
    float xb = getExitXpos(b);
    if (WIDE(b) && ODD(b))
        xb += 0.5;
    float yb = getExitYpos(b);
    if (WIDE(b) && EVEN(b))
        yb += 0.5;
    int i = S(a) & 3;
    float dx = xa - xb - mt_dx[i];
    float dy = ya - yb - mt_dy[i];
    return sqrt(dx * dx + dy * dy);
#undef S
#undef WIDE
}
#endif

#ifdef NONMATCHING
extern "C" double sqrt(double);

// 99/138 aligned (0x218 vs 0x228): the second `(side + orient) % 4` is x - (x >> 2 << 2) in retail with the index in one register;
// every spelling tried (% 4, unsigned, s - s / 4 * 4) folds to andi. The rest is register numbering.
// How well the megatile's exit `a` lines up with the direction towards its exit `b`: 1 - 2 |cos| of the angle between them.
static inline int mod(int a, int b)
{
    return a - a / b * b;
}

float MegatileInst::calcCurvi(int a, int b) const
{
    if (b == -1)
        return 0.0f;
#define K ((((MegatileTile *)tile)->exits[a].side + orient) & 3)
    int dx = getExitXpos(a) - mt_dx[K];
    int dy = getExitYpos(a) - mt_dy[K];
    int ex = getExitXpos(b);
    int ey = getExitYpos(b);
    dx = ex - dx;
    dy = ey - dy;
    float nx = dx / sqrt(dx * dx + dy * dy);
    float ny = dy / sqrt(dx * dx + dy * dy);
    double d = nx * mt_dx[mod((((MegatileTile *)tile)->exits[a].side + orient), 4)] + ny * mt_dy[mod((((MegatileTile *)tile)->exits[a].side + orient), 4)];
#undef K
    if (d < 0)
        d = 0 - d;
    return 1.0 - (d + d);
}
#endif

// The centre of the megatile around `p` (in world units), `p` itself when there is none.
Point2 getMegatileCenter(Point2 p)
{
    int i;
    p.x = p.x * 0.00138888880611f;
    p.y = p.y * 0.00138888880611f;
    for (i = 0; mt_tiledata[i].a2 != -1;) {
        if (mt_tiledata[i].a7 <= p.x && mt_tiledata[i].a8 <= p.y && p.x <= mt_tiledata[i].a7 + mt_tiledata[i].a4 &&
            p.y <= mt_tiledata[i].a8 + mt_tiledata[i].a3) {
            Point2 r;
            r.x = (mt_tiledata[i].a7 * 2 + mt_tiledata[i].a4) * 360;
            r.y = (mt_tiledata[i].a8 * 2 + mt_tiledata[i].a3) * 360;
            return r;
        }
        i++;
        if (i >= 32)
            break;
    }
    return p;
}

// The same for the megatile's original position.
Point2 getMegatileOriginalCenter(Point2 p)
{
    int i;
    p.x = p.x * 0.00138888880611f;
    p.y = p.y * 0.00138888880611f;
    for (i = 0; mt_tiledata[i].a2 != -1;) {
        if (mt_tiledata[i].a7 <= p.x && mt_tiledata[i].a8 <= p.y && p.x <= mt_tiledata[i].a7 + mt_tiledata[i].a4 &&
            p.y <= mt_tiledata[i].a8 + mt_tiledata[i].a3) {
            Point2 r;
            r.x = (mt_tiledata[i].a0 * 2 + mt_tiledata[i].a6) * 360;
            r.y = (mt_tiledata[i].a1 * 2 + mt_tiledata[i].a5) * 360;
            return r;
        }
        i++;
        if (i >= 32)
            break;
    }
    return p;
}

// The position `p` had before its megatile was moved (and turned) to where it is now, `p` itself when there is none.
Point3 getMegatileOriginalPosition(Point3 p)
{
    int i;
    Point3 q(p.x * 0.00138888880611f, p.y * 0.00138888880611f, p.z * 0.00138888880611f);
    for (i = 0; mt_tiledata[i].a2 != -1;) {
        if (mt_tiledata[i].a7 <= q.x && mt_tiledata[i].a8 <= q.y && q.x <= mt_tiledata[i].a7 + mt_tiledata[i].a4 &&
            q.y <= mt_tiledata[i].a8 + mt_tiledata[i].a3) {
            Point3 c;
            Point3 d;
            Point3 r;
            c.x = (mt_tiledata[i].a7 * 2 + mt_tiledata[i].a4) * 360;
            c.y = (mt_tiledata[i].a8 * 2 + mt_tiledata[i].a3) * 360;
            c.z = 0;
            d = Point3(p.x - c.x, p.y - c.y, p.z);
            Matrix33 m;
            matIdent(&m);
            matRot(&m, 2, mt_tiledata[i].a2 * 0x4000);
            matUntransform(&r, &m, &d);
            r.x += (mt_tiledata[i].a0 * 2 + mt_tiledata[i].a6) * 360;
            r.y += (mt_tiledata[i].a1 * 2 + mt_tiledata[i].a5) * 360;
            return r;
        }
        i++;
        if (i >= 32)
            break;
    }
    return p;
}

// Clears the temporary bit of every cell connected to (x, y).
void floodclear(char (*grid)[216], int x, int y)
{
    if (grid[x][y] & 1) {
        grid[x][y] &= 0xFE;
        for (int i = 0; i < 4; i++)
            floodclear(grid, x + mt_dx[i], y + mt_dy[i]);
    }
}

// Clears the temporary edge bits over the whole window (6 cells a tile, 24 spare).
void clearEdgetemp(char (*grid)[216])
{
    for (int i = 0; i < (mgg->x1 - mgg->x0) * 6 + 24; i++) {
        for (int j = 0; j < (mgg->y1 - mgg->y0) * 6 + 24; j++) {
            if (grid[i][j] & 0x10)
                grid[i][j] &= ~0x12;
        }
    }
}

float getQuality(MegatileInst *m, int x, int y, double a, double b)
{
    int n;
    if (y == -1)
        a = 0;
    n = m->getExitCount();
    if (n == 1)
        n = 2;
    double f = 1.0 - 2.0 / pow(2.0, n - 2);
    return pow(2.0, a * m->calcCurvi(x, y) + b * f);
}

void megatileInstInit(MegatileInst *inst, void *base)
{
    inst->tile = inst->tile + (int)base;
    inst->rot = inst->rot + (int)base;
}

void megatileBankInit(MegatileInstBank *bank, void *base)
{
    int count;
    void *entries;
    int offset = (int)base;
    int start = bank->unk0;
    count = bank->unk8;
    entries = ((char *)bank->unk4) + offset;
    bank->unk0 = start + offset;
    bank->unk4 = entries;
    if (count > 0) {
        int *e = (int *)entries;
        do {
            count -= 1;
            e[1] = e[1] + offset;
            e[0] = e[0] + offset;
            e = (int *)((char *)e + 0xC);
        } while (count != 0);
    }
}

// Prints the cached level seeds.
void dispCache()
{
    char buf[112];
    scePrintf("BEGIN SEED LIST\n");
    for (int i = 0; i < 128 && strlen(levelSeeds[i].name); i++) {
        sprintf(buf, "%20s:%-5s %08x %d\n", levelSeeds[i].name, levelSeeds[i].tag, levelSeeds[i].seed, levelSeeds[i].flag);
        scePrintf("%s", buf);
    }
    scePrintf("END SEED LIST\n");
}

// Destroys the instances this one spawned, then the instance itself.
void MGInst::destroy(MGGlobals *g)
{
    for (int i = 0; i < mega->getExitCount(); i++) {
        if (entries[i].state == 3)
            entries[i].child->destroy(g);
    }
    g->removeInstance(this);
}

// Forgets `child` and runs this instance again.
void MGInst::childKilled(MGInst *child, MGGlobals *g)
{
    for (int i = 0; i < mega->getExitCount(); i++) {
        if (entries[i].child == child) {
            entries[i].state = 0;
            entries[i].child = 0;
        }
    }
    g->activate(this);
}

// Adds an exit to the pool; once it holds 128 the new one replaces a random slot with probability 128/count.
void MGInst::Exits::addPossible(MegatileInst *m, int a, int b, int c, int d, int f, float weight)
{
    int i;
    if (weight <= 0.0f)
        weight = 1.0f;
    i = count;
    count = i + 1;
    if (i >= 128) {
        if ((int)(randomFraction() * count) >= 128)
            return;
        i = (int)(randomFraction() * 128);
        total -= e[i].weight;
    }
    e[i].a = a;
    e[i].b = b;
    e[i].c = c;
    e[i].d = d;
    e[i].f = f;
    e[i].weight = weight;
    e[i].mega = m;
    total += weight;
}

// The cell id slot of (x, y), moving the window until it covers the position.
int *MGWorldmap::get(int x, int y)
{
retry:
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return &cell[(x + 64) % 32][(y + 64) % 32];
    if (spanTo(x, y))
        return &dummy;
    goto retry;
}

// The edge flag slot of (x, y) in `layer`, moving the window until it covers the position.
unsigned char *MGWorldmap::getEdge(int layer, int x, int y)
{
retry:
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return &edge[layer][(x + 64) % 32][(y + 64) % 32];
    if (spanTo(x, y))
        return &edgeDummy;
    goto retry;
}

// The edge flag of (x, y) in `layer`, 0 outside the window.
unsigned char MGWorldmap::getEdgeSafe(int layer, int x, int y) const
{
    if (x >= x0 && x < x1 && y >= y0 && y < y1)
        return edge[layer][(x + 64) % 32][(y + 64) % 32];
    return 0;
}

// Matched by the permuter farm (6 changed lines from the draft).
void MGWorldmap::init() {
    int new_var;
    memset(cell, 0, sizeof(cell));
    memset(edge, 0, sizeof(edge));
    y1 = 0;
    new_var = 1;
    dummy = new_var;
    y0 = 0;
    x1 = 0;
    x0 = 0;
    edgeDummy = -1;
}

// The index of instance `inst` in the map's instance array.
int MGWorldmap::getid(MGInst *inst) { return inst - insts; }

// Widens the window to cover (x, y) (it holds at most 32 cells a side); 1 when it can't.
int MGWorldmap::spanTo(int x, int y)
{
    while (x < x0) {
        if (x1 - x0 == 32)
            return 1;
        x0--;
    }
    while (x >= x1) {
        if (x1 - x0 == 32)
            return 1;
        x1++;
    }
    while (y < y0) {
        if (y1 - y0 == 32)
            return 1;
        y0--;
    }
    while (y >= y1) {
        if (y1 - y0 == 32)
            return 1;
        y1++;
    }
    return 0;
}

// Empties the map and the instance slots.
void MGGlobals::init()
{
    memset(cell, 0, sizeof(cell));
    memset(edge, 0, sizeof(edge));
    y1 = 0;
    dummy = 1;
    edgeDummy = -1;
    y0 = 0;
    x1 = 0;
    x0 = 0;
    memset(used, 0, 32);
    memset(active, 0, 32);
    pad_E34DC = 0;
    insts = &inst[0];
}

// Runs every active instance.
void MGGlobals::cycle()
{
    for (int i = 0; i < 32; i++) {
        if (active[i])
            inst[i].cycle(this);
    }
}

// Marks slot `i` in use.
void MGGlobals::activate(MGInst *i)
{
    if (!active[i - inst]) {
        active[i - inst] = 1;
        pad_E34DC++;
    }
}

// Marks slot `i` free.
void MGGlobals::deactivate(MGInst *i)
{
    if (active[i - inst]) {
        active[i - inst] = 0;
        pad_E34DC--;
    }
}

// Takes the first free instance slot (the generator bails out through longjmp when all 32 are used), fills it in and places it.
MGInst *MGGlobals::createNewInstance(MegatileInst *m, int x, int y, int a, int b, float weight, int c, int selected,
                                     MGInst *owner)
{
    int i;
    for (i = 0; i < 32 && used[i]; i++) {
    }
    if (i == 32)
        longjmp(jmp, 0);
    used[i] = 1;
    inst[i].x = x;
    inst[i].mega = m;
    inst[i].weight = weight;
    inst[i].y = y;
    inst[i].a = a;
    inst[i].b = b;
    inst[i].c = c;
    inst[i].owner = owner;
    inst[i].selected = selected;
    MGInst *in = &inst[i];
    place(m, x, y, in);
    return in;
}

// Frees the slot and takes the instance's megatile off the map.
void MGGlobals::removeInstance(MGInst *i)
{
    int n = i - inst;
    if (!used[n])
        return;
    used[n] = 0;
    if (active[n]) {
        active[n] = 0;
        int *count = &pad_E34DC;
        --*count;
    }
    return remove(i->mega, i->x, i->y);
}

// The size in cells; a quarter turn swaps the sides.
int MegatileInst::getWidth() const
{
    if ((unsigned char)(orient & 1))
        return ((MegatileTile *)tile)->height;
    return ((MegatileTile *)tile)->width;
}

int MegatileInst::getHeight() const
{
    if ((unsigned char)(orient & 1))
        return ((MegatileTile *)tile)->width;
    return ((MegatileTile *)tile)->height;
}

// The solidity of the (x, y) cell of the megatile, as turned by its orientation.
int MegatileInst::getSolidity(int x, int y) const
{
#define T ((MegatileTile *)tile)
    switch (orient) {
    case 0:
        return T->solid[x][y];
    case 3:
        return T->solid[T->width - y - 1][x];
    case 2:
        return T->solid[T->width - x - 1][T->height - y - 1];
    case 1:
        return T->solid[y][T->height - x - 1];
    }
    return 0;
#undef T
}

int MegatileInst::getExitCount() const
{
    return ((MegatileTile *)tile)->exitCount;
}

// The height of the first cell of an exit.
int MegatileInst::getExitZpos(int i) const
{
    return ((MegatileTile *)tile)->exits[i].z;
}

// The side an exit is on, with the megatile's own turn.
int MegatileInst::getExitDir(int i) const
{
    return (((MegatileTile *)tile)->exits[i].side + orient) & 3;
}

int MegatileInst::getExitShift(int i) const
{
    return ((MegatileTile *)tile)->exits[i].wide != 0;
}

#ifdef NONMATCHING
// NONMATCHING: exact with -finline-functions when the loop also calls getExitDir(i) and drops its result (the debug output that used it
// is gone in retail); without such a call the empty loop becomes a countdown.
// Debug display of the exits; the drawing is gone, only the walk is left.
void MegatileInst::displayExits() const
{
    for (int i = 0; i < getExitCount(); i++) {
    }
}
#endif

// Debug display of the solidity grid; the drawing is gone, only the walk is left.
void MegatileInst::displaySolidity() const
{
    for (int y = 0; y < getHeight(); y++) {
        for (int x = 0; x < getWidth(); x++) {
        }
    }
}

// Debug display of the edging; empty.
void MegatileInst::displayEdging() const
{
}
