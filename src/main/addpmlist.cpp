// Unit main/addpmlist.
extern "C" int strcasecmp(const char *a, const char *b);

extern const char D_00475BE0[];     // "scorpion"
extern const char D_00475AC8[];     // "firebeetle"
extern const char D_00485DB8[];     // "bbeetle"
extern const char D_00485DC0[];     // "ant"
extern const char D_00485D78[];     // "lbeetle"

// Whether a monster of this name spawns with a variable radius: the scorpion, the beetles and the ant.
int getVariableradius(const char *name)
{
    int variable = 0;
    if (!strcasecmp(name, D_00475BE0) || !strcasecmp(name, D_00475AC8) || !strcasecmp(name, D_00485DB8)
        || !strcasecmp(name, D_00485DC0) || !strcasecmp(name, D_00485D78))
        variable = 1;
    return variable;
}

#ifdef NONMATCHING
// 45/60 aligned, size 0xec vs 0xf0: retail increments j before the compare, reloads s[j] there and resets j in a bnel delay slot
// (this makes a movn of it); found sits in a3.
extern char pmlistchars[];
extern int pmlistcharsused;
extern "C" char *strcpy(char *d, const char *s);
extern "C" unsigned strlen(const char *s);

// Returns s in the pool of monster-list strings, appending it when it is not there yet.
char *addpmlist(char *s)
{
    int found = 0;
    int i = 0;
    int j = 0;
    while (i < pmlistcharsused) {
        if (s[j] == 0 && pmlistchars[i] == 0) {
            i -= strlen(s);
            found = 1;
            break;
        }
        if (s[j] == pmlistchars[i])
            j++;
        else
            j = 0;
        i++;
    }
    if (found)
        return pmlistchars + i;
    strcpy(pmlistchars + pmlistcharsused, s);
    int at = pmlistcharsused;
    pmlistcharsused = pmlistcharsused + strlen(s) + 1;
    return pmlistchars + at;
}
#endif

#ifdef NONMATCHING
extern int *pmlistptrs[];
extern int pmlistptrsused;

// 28/91 aligned, size 0x154 vs 0x18c: retail keeps separate walking pointers and unrolls the scan-back differently.
// Closes the list just written to the pool of pointers, and reuses an identical earlier one when there is.
int *addpmlistptrscap()
{
    int *pool = (int *)pmlistptrs;
    pool[pmlistptrsused++] = 0;
    int used = pmlistptrsused;
    int *start = pool + used - 2;
    while (start >= pool && *start != 0)
        start--;
    start++;
    int found = 0;
    int j = 0;
    int i = 0;
    if (used > 0) {
        int *pb = pool;
        int off = 0;
        do {
            int *a = start + j;
            j++;
            int *b = (int *)((char *)pool + off);
            if (*a == 0 && *b == 0 && a != b) {
                int *p = b - 1;
                found = 1;
                while (p >= pool && *p != 0)
                    p--;
                start = p + 1;
                break;
            }
            if (*a != *pb)
                j = 0;
            i++;
            pb++;
            off += 4;
        } while (i < used);
    }
    if (found) {
        int *q = start;
        if (*q != 0) {
            do {
                used--;
                q++;
                pmlistptrsused = used;
            } while (*q != 0);
        }
        pmlistptrsused = used - 1;
    }
    return start;
}
#endif

#ifdef NONMATCHING
struct Point3 {
    float x, y, z;
};
extern "C" int sscanf(const char *, const char *, ...);
extern "C" char *strncpy(char *, const char *, unsigned);
extern "C" char *strstr(const char *, const char *);
extern const char D_00485DE8[];
extern const char D_00485DF0[];
extern int (*userFilterFunction)(char *);
extern unsigned int eRandState;
extern int *pmlistptrs[];
extern int pmlistptrsused;
char *addpmlist(char *s);
int *addpmlistptrscap();
int getClearradius(const char *name);
Point3 objectFindEmptySpotMonsterspawn(Point3 pos, int a, int b, int heading, int radius, char *out);
void *objectCreateByName(char *name, Point3 pos, short heading, char **tags);

// 173/209 aligned, size 0x354 vs 0x348: this keeps one more value in a saved register, so the first int and the heading are
// spilled to the stack where retail holds them in fp and s7.
// Reads the monster name (and a parenthesised ';' separated list of tags) out of name, finds a free spot near pos and creates
// the object there. A radius of -1 asks for the monster's own radius.
void spawn(Point3 pos, int a, int b, short heading, char *name, bool filter, char **tags, int radius)
{
    char buf[256];
    char list[256];
    char out[16];
    int variable;
    if (name[0] != '(') {
        sscanf(name, D_00485DE8, buf);
    } else {
        char *s = name + 1;
        sscanf(s, D_00485DF0, buf);
        while (*s != ';' && *s != ')')
            s++;
        if (*s != ')') {
            s++;
            do {
                char *e = s;
                int depth = 0;
                if (*e != ';') {
                    do {
                        if (*e == '(')
                            depth++;
                        if (*e == ')')
                            depth--;
                        e++;
                    } while (depth >= 0 && *e != ';');
                }
                if (~depth == 0)
                    e--;
                int n = e - s;
                strncpy(list, s, n);
                list[n] = 0;
                int *added = (int *)addpmlist(list);
                int k = pmlistptrsused;
                pmlistptrsused = k + 1;
                pmlistptrs[k] = added;
                s = e;
            } while (*s++ != ')');
        }
        tags = (char **)addpmlistptrscap();
        radius = radius;
    }
    variable = 0;
    if (radius == -1) {
        variable = 1;
        radius = getClearradius(buf);
    }
    Point3 spot = objectFindEmptySpotMonsterspawn(pos, a, b, heading, radius, out);
    if (out[0] && (!filter || (userFilterFunction && userFilterFunction(buf)))) {
        char *real = strstr(name, buf);
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        void *o = objectCreateByName(real, spot, (short)(eRandState >> 16), tags);
        if (o && *(float *)((char *)o + 0x1C) != (float)radius && variable) {
            if (strcasecmp(buf, D_00475BE0) && strcasecmp(buf, D_00475AC8) && strcasecmp(buf, D_00485DB8)
                && strcasecmp(buf, D_00485DC0))
                strcasecmp(buf, D_00485D78);
        }
    }
}
#endif

#ifdef NONMATCHING
struct _worldHeader;
struct GameObject {
    char pad00[0xC];
    unsigned flags;             // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0];
};
extern _worldHeader *world;
extern unsigned int syncRandState;
extern const float D_0048209C;
float isin(int a);
float icos(int a);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
float worldTestForbidden(_worldHeader *w, Point3 at, float radius);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
static inline Point3 mk3(float x, float y, float z)
{
    Point3 p;
    p.x = x;
    p.y = y;
    p.z = z;
    return p;
}

// 60/325 aligned, size 0x514 vs 0x440: retail builds the offsets with Point3 vector helpers (a fixed set of 12-byte stack
// temporaries copied with ldl/ldr) where this uses plain float expressions, and keeps the random constants in saved registers.
// Tries up to 50 random spots around pos (spread by b along the heading, then by a in a random direction) until one is
// allowed, close to the ground and clear of other objects; found says whether one was.
Point3 objectFindEmptySpotMonsterspawn(Point3 pos, int a, int b, int heading, int radius, char *found)
{
    float fa = a;
    float fb = b;
    float fr = radius;
    float h = D_0048209C;
    Point3 spot;
    int tries = 0;
    do {
        float s = isin(heading);
        float c = icos(heading);
        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
        float t = ((eRandState >> 16) * (1.0f / 65536.0f) * fb) * 2.0f - fb;
        Point3 off = mk3(s * t, c * t, 0);
        float vx, vy, vz;
        do {
            syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
            vx = (syncRandState >> 16) * (1.0f / 65536.0f) * 2.0f - 1.0f;
            syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
            vy = (syncRandState >> 16) * (1.0f / 65536.0f) * 2.0f - 1.0f;
            syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
            vz = (syncRandState >> 16) * (1.0f / 65536.0f) * 2.0f - 1.0f;
        } while (vx * vx + vy * vy + vz * vz > 1.0f);
        Point3 scaled = mk3(vx * fa, vy * fa, 0);
        spot = mk3(pos.x + off.x + scaled.x, pos.y + off.y + scaled.y, pos.z + off.z + scaled.z);
        if (worldTestForbidden(world, spot, fr) == 0 && worldFindHeight(world, spot, fr) - pos.z < 6.0f) {
            GameObject *list[128];
            objectFindInBox(mk3(spot.x - fr, spot.y - fr, spot.z - h), mk3(spot.x + fr, spot.y + fr, spot.z + h), list, 0x80);
            int i = 0;
            if (list[0] == 0)
                break;
            for (; list[i]; i++) {
                GameObject *o = list[i];
                float dx = o->pos.x - spot.x;
                float dy = o->pos.y - spot.y;
                float r = fr + *(float *)((char *)o + 0x1C);
                if (!(o->flags & 1) && dx * dx + dy * dy <= r * r)
                    break;
            }
            if (list[i] == 0)
                break;
        }
        tries++;
    } while (tries < 50);
    if (found)
        *found = tries != 50;
    return spot;
}
#endif
