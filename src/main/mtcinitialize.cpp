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
    int start;                  // 0x08
    int exit;                   // 0x0C
};

struct MegaRoute {
    char pad000[0x310];
    MegaCond cond[8];           // 0x310
};

extern MegaRoute *mgrg;
extern int mtcStart;
extern int mtcExit;

#ifdef NONMATCHING
// 43/79 aligned (0x12c vs 0x13c): retail steps a byte offset (0x300 + 16 i) next to the index, does not hoist the _ctype_ base
// into a saved register, and reloads mgrg after each call; the cases are laid out as type 1, type < 2, type 2, type 3.
// Picks the first route condition that fits the current level (names compare against the level's name, numbers against its
// number in the name) and takes its start and exit.
void mtcInitialize()
{
    int i = 0;
    while (mgrg->cond[i].type) {
        switch (mgrg->cond[i].type) {
        case 1:
            if (strcmp(levelName + 0xA1, mgrg->cond[i].u.name) == 0)
                goto found;
            break;
        case 3:
            if ((_ctype_[(int)levelName[0xA1] + 1] & 4) && atoi(levelName + 0xA1) % mgrg->cond[i].u.m.mod == mgrg->cond[i].u.m.rem)
                goto found;
            break;
        default:
        found:
            mtcExit = mgrg->cond[i].exit;
            mtcStart = mgrg->cond[i].start;
            return;
        }
        if (++i >= 8)
            break;
    }
}
#endif
