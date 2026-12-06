// Unit main/setup_kbd_device: the Logitech USB keyboard/mouse driver (C names, no mangling).
extern "C" {

struct LgDevHdr {
    int w0;
    short id;
    short p6;
    int w8;
    int wC;
};
struct LgKbdSlot {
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
};
struct LgKbdTable {
    char p0[0x24];
    int f24;
    char p28[0x40 - 0x28];
    int count;
    char p44[0x20];
    int f64;
    char p68[0x20];
    LgKbdSlot ent[1];
};
extern LgKbdTable GLibData;
void *memset(void *, int, unsigned int);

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

}
