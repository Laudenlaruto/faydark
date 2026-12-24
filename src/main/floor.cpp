// Unit main/floorGetSaveInfo: the floor sprites (blood, scorch marks) drawn under everything else.
#include "math3d.h"

void *memset(void *, int, unsigned int);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void floorDraw(void);

struct FloorEntry {
    short r, g, b, a;       // 0x00: the light colour and 0x80
    short x, y, z;          // 0x08: the position times four
    short big;              // 0x0E
    short cs, sn;           // 0x10: the facing times the size
    short tex;              // 0x14
    short pad16;
};

struct FloorSprite {
    FloorEntry e[31];
    unsigned tag;           // 0x2E8: the DMA tag
    int pad2EC;
    FloorSprite *next;      // 0x2F0
    short minZ, maxZ;       // 0x2F4
    int count;              // 0x2F8
    int bigCount;           // 0x2FC
};

struct ExpandEntry {
    char kind;              // 0x00
    char pad01[3];
    FloorEntry *target;     // 0x04
    short heading;          // 0x08
    int pad0C;              // 0x0C
    float size;             // 0x10
};

extern FloorSprite sprPacket[128];
extern FloorSprite *sprGrid[];
extern ExpandEntry expandList[16];
extern int g_BloodLevel;
float icos(int a);
float isin(int a);
unsigned lightFloorSprite(Point3 pos);
extern char vu1floorstart[];
extern char vu1floorend[];
extern int spriteCount;
extern int fadePacket;
extern FloorSprite *freeList;
extern char D_00464400[];       // "drawFloorSprites (must be before drawworld)"

// Empties the floor: every sprite goes back on the free list, each with the tag that skips the floor program.
void floorClear(void)
{
    int i;
    spriteCount = 0;
    memset(sprPacket, 0, sizeof(sprPacket));
    for (i = 0; i < 127; i++)
        sprPacket[i].next = &sprPacket[i + 1];
    sprPacket[127].next = 0;
    freeList = sprPacket;
    memset(sprGrid, 0, 0xE10);
    int n = (vu1floorend - vu1floorstart + 15) >> 4;
    unsigned val = ((0x4000 - (n << 4)) >> 3) + 2;
    val |= 0x14000000;
    for (i = 0; i < 128; i++)
        sprPacket[i].tag = val;
    fadePacket = 0;
}

void floorAdd(Point3 at, short heading, float size, int kind, int expand);

#ifdef NONMATCHING
// 87/236 aligned, 0x324 bytes against 0x3bc: retail keeps eight pointers into the packet (s3+2, +4, +0xE ...) and spills
// `expand` and the entry offset to the stack; the locals that give that allocation are not found.
// Puts a sprite (a stain of `kind`: 0 blood, otherwise scorch marks) at `at` into its grid cell (30 by 30 cells of 64 units),
// taking a spare packet for the cell when it has none; with `expand` it also joins the list of sprites that keep growing.
void floorAdd(Point3 at, short heading, float size, int kind, int expand)
{
    if (g_BloodLevel == 0 && kind == 0)
        return;
    if (kind == 1)
        return;
    if (kind == 2)
        return;
    int gx = ((int)at.x + 0xF00) >> 8;
    int gy = ((int)at.y + 0xF00) >> 8;
    if ((unsigned)gx >= 30 || gy < 0 || gy >= 30)
        return;
    FloorSprite **cell = &sprGrid[gy * 30 + gx];
    FloorSprite *s = *cell;
    if (!s) {
        s = freeList;
        if (!s)
            return;
        *cell = s;
        freeList = s->next;
        s->next = 0;
    }
    int n = s->count;
    if (n >= 31)
        return;
    unsigned col = lightFloorSprite(at);
    s->e[n].r = col & 0xFF;
    s->e[n].b = (col >> 16) & 0xFF;
    s->e[n].g = (col >> 8) & 0xFF;
    s->e[n].a = 0x80;
    s->e[n].x = (int)(at.x * 4.0f);
    s->e[n].y = (int)(at.y * 4.0f);
    s->e[n].z = (int)((at.z + 3.0f) * 4.0f);
    if ((unsigned)kind < 3)
        s->e[n].big = 1;
    else
        s->e[n].big = 0;
    s->e[n].tex = 0x3D3 + kind * 2;
    s->e[n].cs = (int)(icos(heading) * size * 4.0f);
    s->e[n].sn = (int)(isin(heading) * size * 4.0f);
    s->count++;
    s->bigCount += s->e[n].big;
    if (at.z < (float)s->minZ)
        s->minZ = (int)at.z;
    if ((float)s->maxZ < at.z)
        s->maxZ = (int)at.z;
    spriteCount++;
    if (expand) {
        int i;
        for (i = 0; i < 16; i++) {
            if (!expandList[i].target)
                break;
        }
        if (i < 16) {
            expandList[i].pad0C = 0;
            expandList[i].size = size;
            expandList[i].heading = heading;
            expandList[i].kind = expand;
            expandList[i].target = &s->e[n];
        }
    }
}
#endif

struct SavedFloor {
    short x, y, z, w, e;
    signed char f;
    char pad;
};

struct SavedFloorPacked {
    short x, y, z, w, e;
    signed char f;
    char pad;
} __attribute__((packed));

int iatan2(float y, float x);
inline float sqrtf(float x) { return __builtin_sqrtf(x); }

#ifdef NONMATCHING
// First draft, 30/128 aligned and 0x38 bytes smaller (0x1d0 against 0x208): the same loops and the same record, but retail keeps
// the count, the base and the size in $t1..$t3 and saves them with sq around the iatan2 call (and the loop counters in other
// registers); the locals that give that allocation are not found.
// Writes every sprite of the floor to `buf` (a count, then a 12-byte record each: position, size, heading, kind) while at
// least 0x100 bytes of `size` remain; returns the bytes written.
int floorGetSaveInfo(char *buf, int size)
{
    char *p = buf + 8;
    short count = 0;
    char *base = buf;
    if (size >= 0x15) {
        for (int k = 0; k < 31; k++) {
            for (int gy = 0; gy < 30; gy++) {
                for (int gx = 0; gx < 30; gx++) {
                    FloorSprite *s = sprGrid[gy * 30 + gx];
                    if (s && k < s->count) {
                        SavedFloorPacked r;
                        r.x = s->e[k].x;
                        r.y = s->e[k].y;
                        r.z = s->e[k].z;
                        count++;
                        r.f = (s->e[k].tex - 0x3D3) >> 1;
                        r.w = (int)(sqrtf((float)(s->e[k].cs * s->e[k].cs + s->e[k].sn * s->e[k].sn)) + 0.5f);
                        r.e = iatan2((float)s->e[k].cs, (float)s->e[k].sn);
                        p += 12;
                        *(SavedFloorPacked *)p = r;
                        if (size - 0x100 < p - base)
                            goto done;
                    }
                }
            }
        }
    }
done:
    *(int *)base = count;
    return p - base;
}
#endif

// Rebuilds the floor from the saved list at `p` (a count, then 12 bytes each); returns the bytes read.
int floorPutSaveInfo(char *pc)
{
    int *q = (int *)pc;
    int *base = q;
    floorClear();
    int t = q[0];
    q += 2;
    if (t > 0) {
        int n = t;
        do {
            SavedFloor *c = (SavedFloor *)q;
            q += 3;
            n--;
            Point3 v;
            v.x = c->x * 0.25f;
            v.y = c->y * 0.25f;
            v.z = c->z * 0.25f - 3.0f;
            floorAdd(v, c->e, c->w * 0.25f, c->f, 0);
        } while (n);
    }
    return (char *)q - (char *)base;
}

void floorInit(void)
{
    floorClear();
    engineAddTask(floorDraw, 0x1C, D_00464400, 1);
}
