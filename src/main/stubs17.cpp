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

void fontPrint(int x, int y, char *text, int color)
{
    unsigned short buf[0x400];
    ustrcpy(buf, text);
    fontPrintu(x, y, buf, color);
}
