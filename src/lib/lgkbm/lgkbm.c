// The Logitech USB keyboard/mouse library (unit main/setup_kbd_device), a C library linked into the game (-G0).
// Built with -fno-strict-aliasing: retail loads the library's numbers again after every store to a device or a key (0x2E8A20, 0x2E8A28; the order of the
// stores at 0x2E7F30, 0x2E7FD0, 0x2E81B0), whatever their types are.

typedef struct LgDevHdr {
    int w0;
    short id;
    short p6;
    int w8;
    short wC;
    unsigned short flags;
} LgDevHdr;
typedef struct LgKbdEvent {
    int w;
    short code;
    short p6;
    short leds;
    short mods;
    short type;
    short pE;
} LgKbdEvent;
typedef struct LgKbdQueue {
    short head;
    unsigned short count;
    LgKbdEvent ev[10];
} LgKbdQueue;
typedef struct LgKbdMsg {
    int w;
    short p4;
    short id;
    unsigned char p8[2];
    unsigned char leds;
    unsigned char mods;
    int status;
    int count;
    unsigned char keys[8];
} LgKbdMsg;
typedef struct LgKbdSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    unsigned char leds;
    unsigned char mods;
    short f22;
    LgKbdQueue q;
    char pC8[0x18];
    unsigned char bufE0[0x20];
    int f100;
    unsigned char buf104[8];
    char p10C[4];
} LgKbdSlot;
typedef struct LgMouseEvent {
    int w;
    unsigned char b[4];
} LgMouseEvent;
typedef struct LgMouseSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    int tail;
    int head;
    char p28[0x14];
    short cnt;
    char p3E[2];
    LgMouseEvent ev[5];
} LgMouseSlot;
typedef struct LgKbdTable {
    char p0[0x24];
    int f24;
    int f28;
    int f2C;
    int f30;
    char p34[0x38 - 0x34];
    int f38;
    int f3C;
    int count;
    int mcount;
    char p48[8];
    union {
        struct { int kbd, mouse; } n;
        long both;
    } seen;                     /* 0x50: the driver's change counters, as last seen */
    char p58[0xC];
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
        e->q.count = 0;
        e->q.head = 0;
        memset(e->bufE0, 0, 0x20);
        e->f10 = 0;
        e->f1C = 1;
        GLibData.f64 = 1;
        return 0;
    }
    return 1;
}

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
        m->tail = 0;
        m->head = 0;
        m->cnt = 0;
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

void initialise_keyboard(LgKbdSlot *slot)
{
    slot->f100 = 0;
    memset(slot->buf104, 0, 8);
    slot->q.count = 0;
    slot->q.head = 0;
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

static inline int key_in_list(unsigned char key, unsigned char *keys, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (key == keys[i])
            return 1;
    }
    return 0;
}

static inline void set_key_bit(LgKbdSlot *slot, unsigned char code, int type)
{
    int n = code >> 3;
    unsigned char bit = 1 << (code & 7);
    unsigned char bits = slot->bufE0[n];

    switch (type) {
    case 1:
    case 3:
        bits |= bit;
        break;
    case 2:
        bits &= ~bit;
        break;
    }
    slot->bufE0[n] = bits;
}

static inline int add_key_event(LgKbdSlot *slot, LgKbdMsg *msg, unsigned char code, int type)
{
    LgKbdQueue *q = &slot->q;
    int n = q->count;

    set_key_bit(slot, code, type);
    if (q->count >= 10U)
        return 0x8000000D;
    q->ev[n].w = msg->w;
    q->ev[n].code = code;
    q->ev[n].leds = msg->leds;
    q->ev[n].mods = msg->mods;
    q->ev[n].type = type;
    q->count++;
    return 0;
}

int generate_key_release_events(LgKbdSlot *slot, LgKbdMsg *msg)
{
    int i;
    int count = (short)msg->count;
    int ret = 0;
    unsigned char *keys = msg->keys;

    for (i = 0; i < slot->f100; i++) {
        unsigned char key = slot->buf104[i];

        if (!key_in_list(key, keys, count))
            ret = add_key_event(slot, msg, key, 2);
    }
    return ret;
}

int generate_key_press_events(LgKbdSlot *slot, LgKbdMsg *msg)
{
    int i;
    int count = (short)msg->count;
    int ret = 0;
    unsigned char *keys = msg->keys;

    for (i = 0; i < count; i++) {
        unsigned char key = keys[i];

        if (!key_in_list(key, slot->buf104, slot->f100))
            ret = add_key_event(slot, msg, key, 1);
    }
    return ret;
}

void CheckforModifierKeyEvents(LgKbdSlot *slot, LgKbdMsg *msg)
{
    int i;
    unsigned char old = slot->mods;
    unsigned char mods = msg->mods;
    unsigned char changed = old ^ mods;

    for (i = 0; i < 8; i++) {
        unsigned char bit = 1 << i;

        if (changed & bit) {
            int type = (mods & bit) ? 1 : 2;
            unsigned char code = ModifierCodes[i];

            add_key_event(slot, msg, code, type);
            set_key_bit(slot, code, type);
        }
    }
}

int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
void *memcpy(void *, const void *, unsigned int);
int WaitSema(int);
int SignalSema(int);
extern const char D_0047C030[]; // "%x "

static inline void print_keys(LgKbdSlot *slot)
{
    char str[200];
    char tmp[100];
    int x, y;

    str[0] = 0;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 8; x++) {
            if ((slot->bufE0[y] >> x) & 1) {
                sprintf(tmp, D_0047C030, y * 8 + x);
                strcat(str, tmp);
            }
        }
    }
}

int process_kbd_data(LgKbdMsg *msg)
{
    int i, n;
    LgKbdSlot *slot;

    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == msg->id)
            break;
    }
    if (i >= GLibData.count)
        return 0x80000000;
    slot = &GLibData.ent[i];
    if (msg->status) {
        slot->f10 = msg->status;
        return msg->status;
    }
    if (msg->keys[2] == 1) {
        msg->count = 0;
        slot->f10 = 0x8000000C;
        return 0x8000000C;
    }
    WaitSema(GLibData.f2C);
    CheckforModifierKeyEvents(slot, msg);
    slot->leds = msg->leds;
    slot->mods = msg->mods;
    n = 0;
    for (i = 0; i < 6; i++) {
        if (msg->keys[i + 2])
            msg->keys[n++] = msg->keys[i + 2];
    }
    msg->count = n;
    for (i = 0; i < (unsigned)msg->count; i++) {
    }
    slot->f10 = generate_key_release_events(slot, msg);
    slot->f10 = generate_key_press_events(slot, msg);
    memcpy(slot->buf104, msg->keys, msg->count);
    slot->f100 = msg->count;
    SignalSema(GLibData.f2C);
    print_keys(slot);
    return slot->f10;
}

typedef struct LgMouseMsg {
    int w;
    short p4;
    short id;
    int p8;
    int status;
    int p10;
    unsigned char data[8];
} LgMouseMsg;

void process_mouse_data(LgMouseMsg *msg)
{
    int i;
    unsigned char *d = msg->data;
    LgMouseSlot *m;
    LgMouseEvent *ev;

    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == msg->id)
            break;
    }
    if (i < GLibData.mcount) {
        m = &GLibData.mouse[i];
        ev = &m->ev[m->head];
        if (m->h.flags & 0x8000) {
            if (*d++ != 1)
                return;
        }
        if (msg->status) {
            m->f10 = msg->status;
            return;
        }
        WaitSema(GLibData.f2C);
        ev->w = msg->w;
        ev->b[0] = *d++;
        ev->b[1] = *d++;
        ev->b[2] = *d++;
        if (m->h.flags & 0x4000)
            ev->b[3] = *d;
        m->head++;
        m->head %= 5;
        if (m->head == m->tail) {
            m->tail = m->head + 1;
            m->tail %= 5;
        } else {
            m->cnt++;
        }
        SignalSema(GLibData.f2C);
    }
}

typedef struct LgSemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} LgSemaParam;
typedef struct LgThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
} LgThreadParam;

int GetThreadId(void);
int CreateSema(LgSemaParam *);
int CreateThread(LgThreadParam *);
int StartThread(int, void *);
int ChangeThreadPriority(int, int);
int printf(const char *, ...);
void KbmReaderThread(void *);
extern char D_008E8F50[];
extern char D_004879F0[];
extern const char D_0047C058[]; // "lgkbmlib::CreateSema Error creating rpc_sema\n"

void CreateReaderThread(int priority)
{
    static LgThreadParam param;
    LgSemaParam sema;
    int thread;
    int current = GetThreadId();
    int old;

    param.entry = KbmReaderThread;
    param.initPriority = priority;
    param.stackSize = 0x1800;
    param.stack = D_008E8F50;
    param.gpReg = D_004879F0;
    sema.maxCount = 1;
    sema.initCount = 0;
    GLibData.f28 = CreateSema(&sema);
    if (GLibData.f28 == -1) {
        printf(D_0047C058);
        while (1) {
        }
    }
    thread = CreateThread(&param);
    GLibData.f30 = thread;
    if (thread > 0)
        StartThread(thread, 0);
    old = ChangeThreadPriority(current, 30);
    ChangeThreadPriority(current, old);
}

static inline void unplug_kbd(LgKbdSlot *slot)
{
    if (slot->f1C == 6)
        return;
    WaitSema(GLibData.f2C);
    slot->f10 = 0x80000006;
    slot->f1C = 6;
    slot->h.id = -1;
    GLibData.f64 = 1;
    SignalSema(GLibData.f2C);
}

static inline void unplug_mouse(LgMouseSlot *slot)
{
    if (slot->f1C == 6)
        return;
    WaitSema(GLibData.f2C);
    slot->f10 = 0x80000006;
    slot->f1C = 6;
    slot->h.id = -1;
    GLibData.f68 = 1;
    SignalSema(GLibData.f2C);
}

void mark_device_unplugged(int id)
{
    int i;

    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == id) {
            unplug_kbd(&GLibData.ent[i]);
            return;
        }
    }
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == id) {
            unplug_mouse(&GLibData.mouse[i]);
            return;
        }
    }
}

typedef struct LgChange {       /* the driver's change counters */
    unsigned char kbd;
    unsigned char mouse;
    unsigned char count;
    unsigned char max;
} LgChange;

typedef struct LgPlug {         /* 16 bytes: a device that came or went */
    short w0;
    short type;                 /* 0 gone, 1 keyboard, 2 mouse */
    short id;
    short p6[5];
} LgPlug;
typedef struct LgDevices {      /* 144 bytes */
    LgChange change;
    LgPlug plug[8];
    char pad[12];
} LgDevices;
typedef struct LgInput {        /* 28 bytes */
    int w;
    short type;                 /* 1 keyboard, 2 mouse */
    short id;
    int p8[5];
} LgInput;
typedef struct LgDriverData {
    LgChange change;            /* 0x00 */
    LgInput input[16];          /* 0x04 */
    char pad[512 - 4 - 16 * 28];
    LgDevices dev;              /* 0x200 */
} LgDriverData;
extern LgDriverData LocalData;

extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *func, void *para);
extern void InitialiseIopDriver(void);
int setup_mouse_device(LgDevHdr *dev);
int process_kbd_data(LgKbdMsg *msg);
void mark_device_unplugged(int id);

static inline void note_changes(LgChange *c)
{
    if (GLibData.seen.n.kbd != c->kbd)
        GLibData.seen.n.kbd = c->kbd;
    if (GLibData.seen.n.mouse != c->mouse)
        GLibData.seen.n.mouse = c->mouse;
}

static inline void clear_devices(void)
{
    int i;

    for (i = 0; i < GLibData.count; i++)
        GLibData.ent[i].h.id = -1;
    for (i = 0; i < GLibData.mcount; i++)
        GLibData.mouse[i].h.id = -1;
}

/* asks the driver which devices came or went */
static inline void get_devices(LgDevices *dev)
{
    int i;
    int n;

    sceSifCallRpc(&GLibData, 1, 1, dev, 144, dev, 144, kdm_rpccall_end, dev);
    WaitSema(GLibData.f28);
    note_changes(&dev->change);
    n = GLibData.count + GLibData.mcount;
    for (i = 0; i < n; i++) {
        LgPlug *p = &dev->plug[i];

        if (p->type == 0)
            mark_device_unplugged(p->id);
        else if (p->type == 1)
            setup_kbd_device((LgDevHdr *)p);
        else if (p->type == 2)
            setup_mouse_device((LgDevHdr *)p);
    }
}

static inline void get_input(LgDriverData *data)
{
    int i;

    sceSifCallRpc(&GLibData, 2, 1, data, 464, data, 464, kdm_rpccall_end, data);
    WaitSema(GLibData.f28);
    if (GLibData.f3C) {
        if (sceSifCallRpc(&GLibData, 4, 1, 0, 0, 0, 0, kdm_rpccall_end, 0) >= 0)
            WaitSema(GLibData.f28);
        GLibData.f3C = 0;
        return;
    }
    note_changes(&data->change);
    for (i = 0; i < data->change.count; i++) {
        LgInput *in = &data->input[i];
        if (in->type == 1)
            process_kbd_data((LgKbdMsg *)in);
        else if (in->type == 2)
            process_mouse_data((LgMouseMsg *)in);
    }
}

void KbmReaderThread(void *arg)
{
    int i;

    LocalData.change.max = 16;
    LocalData.dev.change.count = GLibData.count + GLibData.mcount;
    LocalData.dev.change.mouse = 0;
    LocalData.dev.change.kbd = 0;
    clear_devices();
    InitialiseIopDriver();
    while (GLibData.seen.both == 0)
        get_devices(&LocalData.dev);
    while (1) {
        if (LocalData.dev.change.kbd != GLibData.seen.n.kbd || LocalData.dev.change.mouse != GLibData.seen.n.mouse)
            get_devices(&LocalData.dev);
        get_input(&LocalData);
    }
}
