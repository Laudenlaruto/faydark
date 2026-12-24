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

#ifdef NONMATCHING
extern "C" int strncmp(const char *, const char *, unsigned);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char _ctype_[];
extern const char D_004759C8[];
extern const char D_004759D8[];
extern const char D_00485C98[];
extern const char D_00485CB0[];
extern const char D_00485CF0[];
extern const char D_00485CF8[];
extern int kittencount;

// One 10-byte row of the megatile table: the tile's extent in cells, its rotation and the offsets applied to its objects.
struct MTTile {
    signed char x0, y0, rot, x1, y1, pad5, pad6, ox, oy, oz;
};
extern MTTile mt_tiledata[];

// An object placed in a megatile: its name, heading, position and the tags that follow it.
struct MTObjDef {
    const char *name;           // 0x00
    short size;                 // 0x04: bytes to the next object
    unsigned short heading;     // 0x06
    float x;                    // 0x08
    float y;                    // 0x0C
    float z;                    // 0x10
    char *tags[1];              // 0x14, null terminated
};

// An entity whose creation waits until the megatile is in place (0x1C bytes).
struct delayedEntity {
    Point3 pos;                 // 0x00
    const char *name;           // 0x0C
    short heading;              // 0x10
    short rot;                  // 0x12
    char **tags;                // 0x14
    char pad18[4];
};
char **specialparse(char **tags, int rot, int n, Point3 pos, char *name);
void monsterSpawn(char **tags, Point3 pos, short heading, bool filter);

// 208/359 aligned, size 0x588 vs 0x59c: the frame (0xe0 vs 0xb0) and the register split differ; the name comparison against
// D_00485CF8 and the pmlistptrs appends are written from the asm and not yet in retail's shape.
// Places the object o of a megatile with rotation row tile at its spot, spawning it (or the monsters it stands for) now, or
// queuing it in the delayed list when it needs more of the world around it first.
void doEntityDispatch(MTObjDef *o, int tile, delayedEntity *delayed, int *count, bool filter)
{
    float fx = o->x - (float)(mt_tiledata[tile].x0 * 0x2D0);
    float fy = o->y - (float)(mt_tiledata[tile].y0 * 0x2D0);
    Point3 pos;
    pos.x = fx;
    pos.y = fy;
    pos.z = o->z;
    if (mt_tiledata[tile].rot == 1) {
        pos.y = fx;
        pos.x = (float)(mt_tiledata[tile].y1 * 0x2D0) - fy;
    } else if (mt_tiledata[tile].rot == 2) {
        pos.x = (float)(mt_tiledata[tile].y1 * 0x2D0) - fx;
        pos.y = (float)(mt_tiledata[tile].x1 * 0x2D0) - fy;
    } else if (mt_tiledata[tile].rot == 3) {
        pos.x = fy;
        pos.y = (float)(mt_tiledata[tile].x1 * 0x2D0) - fx;
    }
    pos.x += (float)(mt_tiledata[tile].ox * 0x2D0);
    pos.y += (float)(mt_tiledata[tile].oy * 0x2D0);
    pos.z += (float)(mt_tiledata[tile].oz * 0x3C);
    if (strncmp(o->name, D_00485CF0, 6) == 0) {
        monsterSpawn(o->tags, pos, (short)(o->heading + (mt_tiledata[tile].rot << 14)), filter);
        return;
    }
    char **tags = o->tags;
    int special = 0;
    for (char **p = tags; *p; p++)
        if (strstr(*p, D_00485CB0))
            special = 1;
    if (strcasecmp(o->name, D_00485C98) == 0)
        special = 1;
    if (strcasecmp(o->name, D_004759C8) == 0)
        o->heading = 0;
    char **list = tags;
    if (special)
        list = specialparse(tags, mt_tiledata[tile].rot, 0, pos, (char *)o->name);
    const char *a = o->name;
    const char *b = D_00485CF8;
    unsigned int differs = 0;
    if (*b) {
        for (;;) {
            char cb = *b++;
            if ((_ctype_[(*a++) + 1] & 1 ? (*a++) + 0x20 : (*a++)) != (_ctype_[cb + 1] & 1 ? cb + 0x20 : cb)) {
                differs = 1;
                break;
            }
            if (*b == 0)
                break;
        }
    }
    if (!differs) {
        char buf[64];
        sprintf(buf, D_004759D8, kittencount++);
        pmlistptrs[pmlistptrsused++] = (int *)addpmlist(buf);
        for (char **q = list; *q; q++)
            pmlistptrs[pmlistptrsused++] = (int *)*q;
        list = (char **)addpmlistptrscap();
    }
    if (list == 0) {
        delayedEntity *d = &delayed[*count];
        d->pos = pos;
        d->heading = o->heading + (mt_tiledata[tile].rot << 14);
        d->name = o->name;
        d->tags = tags;
        (*count)++;
        d->rot = mt_tiledata[tile].rot;
    } else if (!filter || (userFilterFunction && userFilterFunction((char *)o->name))) {
        objectCreateByName((char *)o->name, pos, (short)(o->heading + (mt_tiledata[tile].rot << 14)), list);
    }
}
#endif

#ifdef NONMATCHING
extern "C" char *strchr(const char *, int);
extern "C" char *strcpy(char *, const char *);
extern "C" int atoi(const char *);
extern const char D_00475888[], D_004758A0[], D_004758B0[], D_004758C0[], D_004758D0[], D_004758E8[], D_004758F8[];
extern const char D_00485CA0[], D_00485CA8[], D_00485CB8[], D_00485CC0[], D_00485CC8[], D_00485CD0[], D_00485CD8[], D_00485CE0[];
extern const float D_00482094;
extern char levelName[];
extern char *levsuffix;
extern int dynlevelcount;

// A level made up on the fly by a megatile tag: its name and where it was placed.
struct DynLevel {
    char name[0x10];
    Point3 pos;
};
extern DynLevel dynlevels[];
template <class T> void swap(T &a, T &b)
{
    T t = a;
    a = b;
    b = t;
}

// Turns the special tags of a megatile object (dynamic level names, level suffixes, nearest dynamic level, the two numbers
// of the named object) into entries of the pointer pool, passing the plain ones through; returns the closed list.
// 214/402 aligned (0x660 vs 0x630): retail frame is 1040 bytes with the line buffers at other offsets; branch layout of the tag chain differs.
char **specialparse(char **tags, int rot, int n, Point3 pos, char *name)
{
    char suffix[0x70], lineA[0x70], full[0x70], buf[0x70], lineB[0x70], num[0x70], nearName[0x70], tmp[0x70];
    int x = -1, y = -1;
    for (; *tags; tags++) {
        if (strcasecmp(name, D_00485C98) == 0 && (strncmp(*tags, D_00485CA0, 2) == 0 || strncmp(*tags, D_00485CA8, 2) == 0)) {
            if (strncmp(*tags, D_00485CA0, 2) == 0)
                x = atoi(*tags + 2);
            else
                y = atoi(*tags + 2);
            continue;
        }
        if (!strstr(*tags, D_00485CB0)) {
            pmlistptrs[pmlistptrsused++] = (int *)*tags;
            continue;
        }
        if (strstr(*tags, D_00475888)) {
            int len;
            sscanf(strchr(*tags, '(') + 1, D_004758A0, suffix, &len);
            sprintf(full, D_00485CB8, suffix, levsuffix);
            sprintf(lineA, D_004758B0, full);
            levsuffix += len;
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist(lineA);
            strcpy(dynlevels[dynlevelcount].name, full);
            dynlevels[dynlevelcount++].pos = pos;
        } else if (strstr(*tags, D_004758C0)) {
            char *p = buf;
            sprintf(buf, D_00485CC0, levelName + 0x51, levelName + 0xA1);
            while (*p && *p != '_')
                p++;
            while (*p && !(_ctype_[*p + 1] & 4))
                p++;
            int v = atoi(p) + atoi(strchr(*tags, '(') + 1);
            sprintf(p, D_00485CC8, v);
            sprintf(lineB, D_004758B0, buf, D_004758B0);
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist(lineB);
            strcpy(dynlevels[dynlevelcount].name, buf);
            dynlevels[dynlevelcount++].pos = pos;
        } else if (strstr(*tags, D_004758D0)) {
            sprintf(num, D_004758E8, rot);
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist(num);
        } else if (strstr(*tags, D_004758F8)) {
            if (n > 0) {
                float best = D_00482094;
                DynLevel *nearest = 0;
                for (int i = 0; i < dynlevelcount; i++) {
                    float dx = dynlevels[i].pos.x - pos.x;
                    float dy = dynlevels[i].pos.y - pos.y;
                    float d = dx * dx + dy * dy;
                    if (d < best) {
                        best = d;
                        nearest = &dynlevels[i];
                    }
                }
                sprintf(nearName, D_00485CD0, nearest);
                pmlistptrs[pmlistptrsused++] = (int *)addpmlist(nearName);
            }
        }
    }
    if (strcasecmp(name, D_00485C98) == 0) {
        switch (rot) {
        case 3:
            swap(x, y);
            x = -x;
            break;
        case 2:
            x = -x;
            y = -y;
            break;
        case 1:
            swap(x, y);
            y = -y;
            break;
        }
        sprintf(tmp, D_00485CD8, x);
        pmlistptrs[pmlistptrsused++] = (int *)addpmlist(tmp);
        sprintf(tmp, D_00485CE0, y);
        pmlistptrs[pmlistptrsused++] = (int *)addpmlist(tmp);
    }
    return (char **)addpmlistptrscap();
}
#endif

#ifdef NONMATCHING
extern "C" int strcmp(const char *, const char *);
extern "C" float floorf(float);
extern "C" void objectProcessDeleteList();
extern const char D_00475910[], D_00475920[], D_00475930[], D_00475948[], D_00475958[], D_00475968[];
extern const char D_00475978[], D_00475988[], D_00475998[], D_004759A8[], D_004759B8[], D_00485CE8[];
extern const float D_00482098;
extern int lightStart[9];
extern float mt_ebx[], mt_eby[];
struct InstBounds {
    int x, y;
};
extern InstBounds instmap_bounds;
struct MegaHdr {
    char pad00[0x32];
    short kind;                 // 0x32
};
extern MegaHdr *mgrg;

// 185/434 aligned, size 0x6d0 vs 0x684: written from the asm; the frame, the delayed-list size and the final extra-object block are the least
// certain parts.
// Creates the objects of a megatile image: plain ones at once, those that sit inside a tile row through doEntityDispatch, the
// delayed ones after the whole list has been seen, then the extra objects the route lays down.
void megatileEntitize(char *image, int filter)
{
    delayedEntity delayed[16];
    int count = 0;
    kittencount = 0;
    levsuffix = 0;
    pmlistptrsused = 0;
    pmlistcharsused = 0;
    dynlevelcount = 0;
    lightStart[0] = 0x20;
    lightStart[1] = 0x20;
    lightStart[2] = 0x20;
    lightStart[3] = 0x44;
    lightStart[4] = 0x44;
    lightStart[5] = 0x44;
    lightStart[6] = 0;
    ((float *)lightStart)[7] = -1.0f;
    ((float *)lightStart)[8] = 1.0f;
    MTObjDef *o = (MTObjDef *)(image + 8);
    unsigned short flags = *(unsigned short *)(image + 2);
    char *base = image + *(int *)(image + 4);
    *(unsigned short *)(image + 2) = flags | 2;
    for (int n = *(short *)image; n > 0; n--) {
        MTObjDef *cur = o;
        o = (MTObjDef *)((char *)o + cur->size);
        if (!(flags & 2)) {
            cur->name = base + (int)cur->name;
            for (char **t = cur->tags; *t; t++)
                *t += (int)base;
        }
        if (strstr(cur->name, D_00475910) || strstr(cur->name, D_00475920))
            continue;
        if (!strstr(cur->name, D_00475930) && !strstr(cur->name, D_00475948) && !strstr(cur->name, D_00475958) &&
            strcmp(cur->name, D_00475968) != 0) {
            int fx = (int)floorf(cur->x * D_00482098);
            int fy = (int)floorf(cur->y * D_00482098);
            for (int i = 0; i < 32 && mt_tiledata[i].rot != -1; i++)
                if (fx >= mt_tiledata[i].x0 && fy >= mt_tiledata[i].y0 && fx < mt_tiledata[i].x0 + mt_tiledata[i].x1 &&
                    fy < mt_tiledata[i].y0 + mt_tiledata[i].y1)
                    doEntityDispatch(cur, i, delayed, &count, filter);
        } else {
            Point3 pos = mk3(cur->x, cur->y, cur->z);
            if (!filter || (userFilterFunction && userFilterFunction((char *)cur->name)))
                objectCreateByName((char *)cur->name, pos, cur->heading, cur->tags);
        }
    }
    for (int i = 0; i < count; i++) {
        char **tags = specialparse(delayed[i].tags, delayed[i].rot, 1, delayed[i].pos, (char *)delayed[i].name);
        if (!filter || (userFilterFunction && userFilterFunction((char *)delayed[i].name)))
            objectCreateByName((char *)delayed[i].name, delayed[i].pos, delayed[i].heading, tags);
    }
    if (mgrg->kind == 1) {
        for (int i = 0; mt_ebx[i] != -2.0f; i++) {
            char buf[0x20];
            char *nm = addpmlist((char *)D_00485CE8);
            int j = i;
            while (mt_ebx[j] != -1.0f)
                j++;
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist((char *)D_00475978);
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist((char *)D_00475988);
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist((char *)D_00475998);
            sprintf(buf, D_004759A8, j - i);
            pmlistptrs[pmlistptrsused++] = (int *)addpmlist(buf);
            for (; i < j; i++) {
                sprintf(buf, D_004759B8, (double)((mt_ebx[i] - 12.0f + (float)(instmap_bounds.x * 6)) * 30.0f * 4.0f),
                        (double)((mt_eby[i] - 12.0f + (float)(instmap_bounds.y * 6)) * 30.0f * 4.0f));
                pmlistptrs[pmlistptrsused++] = (int *)addpmlist(buf);
            }
            objectCreateByName(nm, mk3(0, 0, 0), 0, (char **)addpmlistptrscap());
        }
    }
    objectProcessDeleteList();
}
#endif

#ifdef NONMATCHING
extern "C" char *strstr(const char *, const char *);
extern const char D_00485D00[], D_004759E8[], D_004759F8[], D_00475A08[], D_00475A18[], D_00475A28[], D_00485D08[], D_00485D10[];
extern const char D_00475A38[], D_00475A48[], D_00475A58[], D_00475A68[], D_00475A78[], D_00475A88[], D_00475A98[], D_00475AA8[];
extern const char D_00475AB8[], D_00485D18[], D_00485D20[], D_00475AD8[], D_00485D28[], D_00475AE8[], D_00475AF8[], D_00485D30[];
extern const char D_00485D38[], D_00485D40[], D_00485D48[], D_00485D50[], D_00475B08[], D_00475B18[], D_00475B28[], D_00485D58[];
extern const char D_00485D60[], D_00475B38[], D_00475B48[], D_00485D68[], D_00485D70[], D_00475B58[], D_00475B68[], D_00475B78[];
extern const char D_00475B88[], D_00475B98[], D_00475BA8[], D_00475BB8[], D_00475BC8[], D_00475BF0[], D_00475C00[], D_00475C10[];
extern const char D_00485D80[], D_00475C20[], D_00485D88[], D_00485D90[], D_00485D98[], D_00485DA0[], D_00485DA8[], D_00475C30[];
extern const char D_00475C40[], D_00485DB0[], D_00475C50[], D_00475C60[], D_00475C70[], D_00475C80[], D_00475C90[], D_00475CA0[];
extern const char D_00485DC8[], D_00485DD0[], D_00485DD8[], D_00475CB0[], D_00475CC0[], D_00485DE0[], D_00475CD0[];

#define IS(s) (!strcasecmp(name, s))

// 436/477 aligned, size 0x714 vs 0x774: the name chain is read straight from the asm, in order, with its radius for each name;
// retail branches into shared tails and inlines the D_00475B08 compare, which this does not reproduce.
// How much room a monster of this name needs cleared around its spawn spot.
int getClearradius(const char *name)
{
    if (IS(D_00485D00))
        return 0x10;
    if (IS(D_004759E8) || IS(D_004759F8) || IS(D_00475A08) || IS(D_00475A18) || IS(D_00475A28) || IS(D_00485D08) ||
        IS(D_00485D10) || IS(D_00475A38) || IS(D_00475A48) || IS(D_00475A58) || IS(D_00475A68) || IS(D_00475A78))
        return 0x12;
    if (IS(D_00475A88))
        return 0xB;
    if (IS(D_00475A98) || IS(D_00475AA8) || IS(D_00475AB8))
        return 0x14;
    if (IS(D_00475AC8))
        return 0xE;
    if (IS(D_00485D18))
        return 0x14;
    if (IS(D_00485D20) || IS(D_00475AD8))
        return 0x16;
    if (IS(D_00485D28))
        return 0x18;
    if (IS(D_00475AE8))
        return 0xF;
    if (IS(D_00475AF8))
        return 0x16;
    if (IS(D_00485D30))
        return 0x12;
    if (IS(D_00485D38))
        return 0x23;
    if (IS(D_00485D40))
        return 0x18;
    if (IS(D_00485D48))
        return 0x16;
    if (IS(D_00485D50))
        return 0xC;
    if (IS(D_00475B08))
        return 0x12;
    if (IS(D_00475B18))
        return 0x14;
    if (IS(D_00475B28))
        return 0x11;
    if (IS(D_00485D58))
        return 0x12;
    if (strstr(name, D_00485D60))
        return 0xF;
    if (IS(D_00475B38))
        return 0x12;
    if (IS(D_00475B48))
        return 0x23;
    if (IS(D_00485D68))
        return 0x1C;
    if (IS(D_00485D70))
        return 0xF;
    if (IS(D_00475B58))
        return 0xC;
    if (IS(D_00475B68) || IS(D_00475B78) || IS(D_00475B88) || IS(D_00475B98) || IS(D_00475BA8) || IS(D_00475BB8) || IS(D_00475BC8))
        return 0xF;
    if (IS(D_00475BE0))
        return 0x1E;
    if (IS(D_00475BF0))
        return 0xF;
    if (IS(D_00475C00))
        return 0x1E;
    if (IS(D_00485D78))
        return 0xE;
    if (IS(D_00475C10) || IS(D_00485D80))
        return 0x12;
    if (IS(D_00475C20))
        return 0xC;
    if (IS(D_00485D88))
        return 0xF;
    if (IS(D_00485D90))
        return 0x12;
    if (IS(D_00485D98))
        return 0xC;
    if (IS(D_00485DA0))
        return 0x23;
    if (IS(D_00485DA8))
        return 0xC;
    if (IS(D_00475C30))
        return 0x19;
    if (IS(D_00475C40))
        return 0xC;
    if (IS(D_00485DB0) || IS(D_00475C50))
        return 0x23;
    if (IS(D_00475C60))
        return 0xF;
    if (IS(D_00485DB8))
        return 0xE;
    if (IS(D_00485DC0))
        return 0x14;
    if (IS(D_00475C70) || IS(D_00475C80))
        return 0xC;
    if (IS(D_00475C90))
        return 0x19;
    if (IS(D_00475CA0))
        return 0xC;
    if (IS(D_00485D80))
        return 0x12;
    if (IS(D_00485DC8) || IS(D_00485DD0) || IS(D_00485DD8))
        return 0;
    if (IS(D_00475CB0) || IS(D_00475CC0))
        return 0xC;
    if (IS(D_00485DE0))
        return 0x14;
    return IS(D_00475CD0) ? 0x23 : 0;
}
#undef IS
#endif

#ifdef NONMATCHING
extern "C" int strncmp(const char *a, const char *b, unsigned n);
extern "C" char *strstr(const char *a, const char *b);
extern "C" int atoi(const char *s);
extern "C" double atof(const char *s);
extern "C" int sscanf(const char *s, const char *f, ...);
extern "C" void *memset(void *p, int c, unsigned n);
extern const char D_00485DF8[];     // "type="
extern const char D_00485E00[];     // "line="
extern const char D_00485E08[];     // "chance="
extern const char D_00485E10[];     // "radius="
extern const char D_00475CE0[];     // "countmin="
extern const char D_00475CF0[];     // "countmax="
extern const char D_00475D00[];     // "multitype="
extern const char D_00475D10[];     // "clearradius="
extern const char D_00485CC8[];     // "%d"

extern unsigned int eRandState;
void spawn(Point3 pos, int a, int b, short heading, char *name, bool filter, char **tags, int radius);

static inline int isTypeSeparator(char c)
{
    return c == ',' || c == '-';
}

// A random number in [0, 1).
static inline float randomFraction()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return (int)(eRandState >> 16) * (1.0f / 65536.0f);
}

// 508/522 aligned, size 0x840 both: retail loads the delimiter byte with lbu and keeps the eRand multiplier inside the last
// loop (ours hoists it).
// Spawns the monsters a spawn point's tags describe: with probability "chance", between "countmin" and "countmax" of the types
// listed by "type=" (a count of types, then each with an optional ';' list in parentheses and, after '-', the letters 'o'
// (spawn once) and 'a' (always spawn)).
void monsterSpawn(char **tags, Point3 pos, short heading, bool filter)
{
    int radius = 2000;
    int clearRadius = -1;
    int multiType = 0;
    int line = 0;
    int countMin = 0;
    int countMax = 0;
    char *list = 0;
    float chance = 0.0f;
    for (char **t = tags; *t; t++) {
        if (strncmp(*t, D_00485DF8, 5) == 0)
            list = *t + 5;
        else if (strncmp(*t, D_00485E00, 5) == 0)
            line = atoi(*t + 5);
        else if (strncmp(*t, D_00485E08, 7) == 0)
            chance = atof(*t + 7);
        else if (strncmp(*t, D_00485E10, 7) == 0)
            radius = atoi(*t + 7);
        else if (strncmp(*t, D_00475CE0, 9) == 0)
            countMin = atoi(*t + 9);
        else if (strncmp(*t, D_00475CF0, 9) == 0)
            countMax = atoi(*t + 9);
        else if (strncmp(*t, D_00475D00, 10) == 0)
            multiType = 1;
        else if (strncmp(*t, D_00475D10, 12) == 0)
            clearRadius = atoi(*t + 12);
    }
    if (chance <= randomFraction())
        return;

    int count = (int)(countMin + randomFraction() * (countMax - countMin + 1));
    int num;
    sscanf(list, D_00485CC8, &num);
    char avail[16];
    char once[16];
    char always[16];
    int start[16];
    memset(avail, 1, 16);
    memset(once, 0, 16);
    memset(always, 0, 16);
    char *name = 0;

    int n = 0;
    int i = 0;
    while (list[i] != ',')
        i++;
    i++;
    for (; list[i]; n++) {
        start[n] = i;
        if (list[i] == '(') {
            while (list[++i] != ';' && list[i] != '-' && list[i] != ')')
                ;
            if (list[i] == '-') {
                i++;
                while (list[i] != ';' && list[i] != ')') {
                    switch (list[i]) {
                    case 'A':
                    case 'a':
                        always[n] = 1;
                        break;
                    case 'o':
                    case 'O':
                        once[n] = 1;
                        break;
                    }
                    i++;
                }
                i++;
            }
            int depth = 1;
            do {
                switch (list[i]) {
                case '(':
                    depth++;
                    break;
                case ')':
                    depth--;
                    break;
                }
                i++;
            } while (depth);
        } else {
            while (!isTypeSeparator(list[i]) && list[i])
                i++;
            if (list[i] == '-') {
                i++;
                while (list[i] != ',' && list[i]) {
                    switch (list[i]) {
                    case 'A':
                    case 'a':
                        always[n] = 1;
                        break;
                    case 'o':
                    case 'O':
                        once[n] = 1;
                        break;
                    }
                    i++;
                }
            }
            if (!list[i])
                i--;
        }
        if (!list[i])
            i--;
        i++;
    }

    int total = num;
    for (int k = 0; k < total; k++) {
        if (always[k]) {
            char *found = 0;
            for (char **t = tags; *t; t++) {
                found = strstr(*t, list + start[k]);
                if (found)
                    break;
            }
            spawn(pos, radius, line, heading, found, filter, tags, clearRadius);
            if (once[k]) {
                avail[k] = 0;
                num--;
            }
        }
    }

    if (!multiType) {
        int r = (int)(num * randomFraction());
        for (int j = 0; j <= r; j++)
            if (!avail[r])
                r++;
        name = list + start[r];
    }
    for (int m = 0; m < count; m++) {
        if (multiType) {
            int r = (int)(num * randomFraction());
            for (int j = 0; j <= r; j++)
                if (!avail[r])
                    r++;
            name = list + start[r];
            if (once[r]) {
                avail[r] = 0;
                num--;
            }
        }
        char *found = 0;
        for (char **t = tags; *t; t++) {
            found = strstr(*t, name);
            if (found)
                break;
        }
        spawn(pos, radius, line, heading, found, filter, tags, clearRadius);
    }
}
#endif
