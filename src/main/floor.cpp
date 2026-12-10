// Unit main/floorGetSaveInfo: the floor sprites (blood, scorch marks) drawn under everything else.
#include "math3d.h"

void *memset(void *, int, unsigned int);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void floorDraw(void);

struct FloorSprite {
    char pad[0x2E8];
    unsigned tag;           // 0x2E8: the DMA tag
    int pad2EC;
    FloorSprite *next;      // 0x2F0
    char pad2F4[0x300 - 0x2F4];
};

extern FloorSprite sprPacket[128];
extern char sprGrid[];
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

void floorAdd(Point3 at, short a, float b, int c, int d);

struct SavedFloor {
    short x, y, z, w, e;
    signed char f;
    char pad;
};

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
