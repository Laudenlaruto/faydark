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
// 17/79 aligned (0x13c vs 0x124): retail steps a byte offset (0x300 + 16 i) next to the index and reloads mgrg after each call;
// the cases are laid out as type 1, type < 2, type 2, type 3.
// Picks the first route condition that fits the current level (names compare against the level's name, numbers against its
// number in the name) and takes its start and exit.
void mtcInitialize()
{
    int i;
    for (i = 0; mgrg->cond[i].type;) {
        MegaCond *c = &mgrg->cond[i];
        if (c->type == 1) {
            if (strcmp(levelName + 0xA1, c->u.name) != 0) {
                i++;
                goto next;
            }
        } else if (c->type == 3) {
            if (!(_ctype_[(int)levelName[0xA1] + 1] & 4) || atoi(levelName + 0xA1) % c->u.m.mod != c->u.m.rem) {
                i++;
                goto next;
            }
        }
        mtcExit = c->exit;
        mtcStart = c->start;
        return;
    next:
        if (i >= 8)
            break;
    }
}
#endif
