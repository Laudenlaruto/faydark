// The Logitech USB keyboard/mouse library (unit main/setup_kbd_device), a C library linked into the game.

typedef struct LgDevHdr {
    int w0;
    short id;
    short p6;
    int w8;
    int wC;
} LgDevHdr;
typedef struct LgKbdSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    short f20;
    short f22;
    short f24;
    short f26;
    char p28[0xB8];
    char bufE0[0x20];
    int f100;
    char buf104[8];
    char p10C[4];
} LgKbdSlot;
typedef struct LgMouseSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    int f20;
    int f24;
    char p28[0x14];
    short f3C;
    char p3E[0x2A];
} LgMouseSlot;
typedef struct LgKbdTable {
    char p0[0x24];
    int f24;
    int f28;
    int f2C;
    char p30[0x38 - 0x30];
    int f38;
    char p3C[4];
    int count;
    int mcount;
    char p48[0x1C];
    int f64;
    int f68;
    char p6C[0x1C];
    LgKbdSlot ent[4];
    LgMouseSlot mouse[1];
} LgKbdTable;
extern LgKbdTable GLibData;
void *memset(void *, int, unsigned int);
int iSignalSema(int);

int setup_kbd_device(LgDevHdr *dev)
{
    int i;
    LgKbdSlot *e;
    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == dev->id)
            return 1;
    }
    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == -1)
            break;
    }
    if (i < GLibData.count) {
        e = &GLibData.ent[i];
        e->h = *dev;
        e->f100 = 0;
        memset(e->buf104, 0, 8);
        e->f26 = 0;
        e->f24 = 0;
        memset(e->bufE0, 0, 0x20);
        e->f10 = 0;
        e->f1C = 1;
        GLibData.f64 = 1;
        return 0;
    }
    return 1;
}

// NONMATCHING 64/66: only the store order of `sw 1, f68` / `sh 0, f3C` differs
#ifdef NONMATCHING
int setup_mouse_device(LgDevHdr *dev)
{
    int i;
    LgMouseSlot *m;
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == dev->id)
            return 1;
    }
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == -1)
            break;
    }
    if (i < GLibData.mcount) {
        m = &GLibData.mouse[i];
        m->h = *dev;
        m->f1C = 1;
        m->f10 = 0;
        GLibData.f68 = 1;
        m->f3C = 0;
        m->f24 = 0;
        m->f20 = 0;
        return 0;
    }
    return 1;
}
#endif

extern unsigned char ModifierCodes[];

int IsEventModifier(LgDevHdr *ev)
{
    unsigned int i;
    for (i = 0; i < 8; i++) {
        if ((unsigned short)ev->id == ModifierCodes[i])
            return 1;
    }
    return 0;
}

void initialise_keyboard(LgKbdSlot *slot)
{
    slot->f100 = 0;
    memset(slot->buf104, 0, 8);
    slot->f26 = 0;
    slot->f24 = 0;
    memset(slot->bufE0, 0, 0x20);
    slot->f1C = 1;
    slot->f10 = 0;
    GLibData.f64 = 1;
}

int kdm_rpccall_end(void)
{
    if (GLibData.f38 == 0)
        return iSignalSema(GLibData.f28);
}

int sceSifInitRpc(int);
int sceSifBindRpc(void *, int, int);

int connect_to_iop_server(void)
{
    LgKbdTable *p = &GLibData;
    unsigned int i;
    int end;
    sceSifInitRpc(0);
    memset(p, 0, 0x28);
    while (1) {
        if (sceSifBindRpc(&GLibData, 0x61766973, 0) < 0) {
            while (1) {
            }
        }
        if (p->f24 != 0)
            break;
        end = -1;
        for (i = 0xFFFF; i != end; i -= 4) {
        }
    }
    return 0;
}

void *initialise_keyboard_state(LgKbdSlot *slot)
{
    return memset(slot->bufE0, 0, 0x20);
}

void *initialise_key_press_buffer(LgKbdSlot *slot)
{
    slot->f100 = 0;
    return memset(slot->buf104, 0, 8);
}
