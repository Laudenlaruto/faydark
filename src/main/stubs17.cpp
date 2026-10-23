// Monster visibility toggles and font helpers.
extern "C" void *memset(void *p, int c, unsigned int n);

struct GameObject {
    char pad000[0xC];
    int flags;                  // 0xC
    char pad010[0x23A - 0x10];
    signed char gridState;      // 0x23A: bit 2 removed, bit 3 hideable
};

void objectUpdateInGrid(GameObject *o);
void objectRemoveFromGrid(GameObject *o);
void ustrcpy(unsigned short *dst, char *src);
void fontPrintu(int x, int y, unsigned short *text, int color);

void showHiddenObjects(GameObject *o)
{
    if (o->flags & 0x20) {
        if ((unsigned char)o->gridState & 8)
            objectUpdateInGrid(o);
    }
}

void hideHiddenObjects(GameObject *o)
{
    if (o->flags & 0x20) {
        if ((unsigned char)o->gridState & 8)
            objectRemoveFromGrid(o);
    }
}

void removeMonster(GameObject *o)
{
    if (o->flags & 0x20) {
        if (o->gridState == 0) {
            o->gridState = (unsigned char)o->gridState | 4;
            o->flags |= 0x88000;
            objectRemoveFromGrid(o);
        }
    }
}

void unremoveMonster(GameObject *o)
{
    if (o->flags & 0x20) {
        if (o->gridState == 4) {
            o->gridState = (unsigned char)o->gridState & 0xFB;
            o->flags &= 0xFFF77FFF;
            objectUpdateInGrid(o);
        }
    }
}

struct UncompEntry {
    int owner;
    UncompEntry *next;
};

struct _texture {
    char pad000[0x14];
    char *data;                 // 0x14
};

extern char *uncompCache;
extern UncompEntry uncompMap[];

void textureFreeTexture(_texture *t)
{
    char *p = t->data;
    if (p) {
        UncompEntry *e = &uncompMap[(p - uncompCache) >> 12];
        t->data = 0;
        for (; e; e = e->next)
            e->owner = 0;
    }
}

struct Trail {
    char pad000[0x400];
    short id;                   // 0x400
    char pad402[6];
    short lifetime;             // 0x408
    char pad40A[0x410 - 0x40A];
};

extern Trail trails[] asm("trail_00780B00");

#ifdef NONMATCHING
// register allocation differs (retail copies the id to a1 and reuses a0 for the masked index)
void P_SetTrailLifetime(int fullId, float t)
{
    int id = fullId;
    if (id) {
        id &= 0xFF;
        Trail *tr = &trails[id];
        if (tr->id == fullId)
            tr->lifetime = (int)(t * 60.0f);
    }
}
#endif

void fontPrint(int x, int y, char *text, int color)
{
    unsigned short buf[0x400];
    ustrcpy(buf, text);
    fontPrintu(x, y, buf, color);
}
