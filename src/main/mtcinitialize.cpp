// Unit main/mtcInitialize: mtcInitialize.
extern "C" int strcmp(const char *, const char *);
extern "C" int atoi(const char *);
extern "C" char _ctype_[];

extern char levelName[];

// One route condition (16 bytes): which level it applies to and the start and exit it selects.
struct MegaCond {
    signed char type;           // 0 ends the list; 1: level name, 2: always, 3: level number modulo, other: always
    char pad01[3];
    union {
        const char *name;       // type 1
        struct {
            short mod;          // type 3
            short rem;
        } m;
    } u;
    const char *start;          // 0x08
    const char *exit;           // 0x0C
};

struct MegaRoute {
    char pad000[0x38];
    int mode;                   // 0x38: 1 weighs against start/exit names, 2 against a grid of names
    char pad03C[8];
    float exponent;            // 0x44
    float threshold;           // 0x48
    float range;               // 0x4C
    int count;                 // 0x50
    union {
        int names;              // 0x54: mode 2, number of entries in name[]
        const char *start;      // mode 1
    } u54;
    const char *name[24];       // 0x58
    char grid[24][24];          // 0xB8: mode 2
    char pad0[0x310 - 0xB8 - 24 * 24];
    MegaCond cond[8];           // 0x310
};

extern MegaRoute *mgrg;
extern const char *mtcStart;
extern const char *mtcExit;
extern "C" double pow(double, double);

static inline double absd(float x)
{
    double d = x;
    return d < 0 ? -d : d;
}

#ifdef NONMATCHING
// NONMATCHING: every instruction is right but the split of the conditions' offset: retail runs 0x300 + 16 * i and reads the
// fields at +16..+28, ours 0x310 + 16 * i and +0..+12 (8 loads and the start value).
// 43/79 aligned (0x12c vs 0x13c): retail steps a byte offset (0x300 + 16 i) next to the index, does not hoist the _ctype_ base
// into a saved register, and reloads mgrg after each call; the cases are laid out as type 1, type < 2, type 2, type 3.
// Picks the first route condition that fits the current level (names compare against the level's name, numbers against its
// number in the name) and takes its start and exit.
void mtcInitialize()
{
    for (int i = 0; i < 8 && mgrg->cond[i].type; i++) {
        switch (mgrg->cond[i].type) {
        case 1:
            if (strcmp(levelName + 0xA1, mgrg->cond[i].u.name) != 0)
                continue;
            break;
        case 0:
        case 2:
            break;
        case 3:
            if (!((_ctype_ + 1)[(int)levelName[0xA1]] & 4) || atoi(levelName + 0xA1) % mgrg->cond[i].u.m.mod != mgrg->cond[i].u.m.rem)
                continue;
            break;
        }
        mtcStart = mgrg->cond[i].start;
        mtcExit = mgrg->cond[i].exit;
        return;
    }
}
#endif

extern const char D_00485C70[]; // "norm"
extern const char D_00475878[]; // "terminator"

#ifdef NONMATCHING
// Weight of route piece i (at distance f) for the caller's start/exit name b (mode 1) or a/b pair (mode 2).
// Past the first piece, "norm" ramps in and "terminator" ramps out around the threshold.
// 373/389 aligned (0x618 vs 0x62c): retail keeps the mode 1 and mode 2 ramp tails as separate copies sharing only their end,
// and its name loops step from base 0x40 (+0x18) where this steps from 0x50 (+8). A helper inlined twice was worse (368).
float mtcGetweight2(int i, float f, const char *a, const char *b)
{
    float norm, term;
    switch (mgrg->mode) {
    case 1:
        if (i < mgrg->count) {
            if (i == 0) {
                if ((mgrg->threshold < 0 || (double)f > absd(mgrg->threshold)) && strcmp(mtcExit, b) == 0)
                    return 1.0f;
                if ((mgrg->threshold < 0 || !((double)f > absd(mgrg->threshold))) && strcmp(mgrg->u54.start, b) == 0)
                    return 1.0f;
                return 0.0f;
            }
            float v = (float)((double)f * pow(i + 1, mgrg->exponent)) - absd(mgrg->threshold);
            v = mgrg->range == 0 ? v * 1000000000.0f : v / mgrg->range;
            if (v <= -1.0f) {
                norm = 1.0f;
                term = 0.0f;
            } else if (v <= 0.0f) {
                norm = 1.0f;
                term = v + 1.0f;
            } else {
                norm = v <= 1.0f ? v : 0.0f;
                term = 1.0f;
            }
            if (strcmp(D_00485C70, b) == 0)
                return norm;
            if (strcmp(D_00475878, b) == 0)
                return term;
            return 0.0f;
        }
        return 0.0f;
    case 2:
        if (i < mgrg->count) {
            if (i == 0) {
                int x, y;
                for (x = 0; x < mgrg->u54.names; x++)
                    if (strcmp(a, mgrg->name[x]) == 0)
                        break;
                for (y = 0; y < mgrg->u54.names; y++)
                    if (strcmp(b, mgrg->name[y]) == 0)
                        break;
                if (x == mgrg->u54.names || y == mgrg->u54.names)
                    return 0.0f;
                if ((mgrg->threshold < 0 || (double)f > absd(mgrg->threshold)) && mgrg->grid[x][y] && strcmp(mtcExit, b) == 0)
                    return 1.0f;
                return (mgrg->threshold < 0 || !((double)f > absd(mgrg->threshold))) && strcmp(mtcExit, b) != 0 && mgrg->grid[x][y] ? 1.0f : 0.0f;
            }
            float v = (float)((double)f * pow(i + 1, mgrg->exponent)) - absd(mgrg->threshold);
            v = mgrg->range == 0 ? v * 1000000000.0f : v / mgrg->range;
            if (v <= -1.0f) {
                norm = 1.0f;
                term = 0.0f;
            } else if (v <= 0.0f) {
                norm = 1.0f;
                term = v + 1.0f;
            } else {
                norm = v <= 1.0f ? v : 0.0f;
                term = 1.0f;
            }
            if (strcmp(D_00485C70, b) == 0)
                return norm;
            if (strcmp(D_00475878, b) == 0)
                return term;
            return 0.0f;
        }
        return 0.0f;
    }
}
#endif
