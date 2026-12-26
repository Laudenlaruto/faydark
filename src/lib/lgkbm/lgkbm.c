// The Logitech USB keyboard/mouse library (unit main/setup_kbd_device), a C library linked into the game.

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
        m->cnt = 0;
        m->head = 0;
        m->tail = 0;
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

static inline int key_in_list(unsigned char *keys, int count, unsigned char key)
{
    int i;
    for (i = 0; i < count; i++) {
        if (keys[i] == key)
            return 1;
    }
    return 0;
}

static inline int add_key_event(LgKbdQueue *q, LgKbdMsg *msg, unsigned char code, int type)
{
    int n = q->count;
    if (q->count < 10U) {
        q->ev[n].w = msg->w;
        q->ev[n].code = code;
        q->ev[n].leds = msg->leds;
        q->ev[n].mods = msg->mods;
        q->ev[n].type = type;
        q->count++;
        return 0;
    }
    return 0x8000000D;
}

// NONMATCHING 29/67: register allocation of the result/key and loop setup order
#ifdef NONMATCHING
int generate_key_release_events(LgKbdSlot *slot, LgKbdMsg *msg)
{
    unsigned char *keys = msg->keys;
    int i;
    int count = (short)msg->count;
    int ret = 0;
    for (i = 0; i < slot->f100; i++) {
        unsigned char key = slot->buf104[i];
        if (!key_in_list(keys, count, key)) {
            slot->bufE0[key >> 3] &= ~(1 << (key & 7));
            ret = add_key_event(&slot->q, msg, key, 2);
        }
    }
    return ret;
}
#endif

// NONMATCHING same size, 28/65: result lives in t3 instead of a3 (retail reuses it for the queue index)
#ifdef NONMATCHING
int generate_key_press_events(LgKbdSlot *slot, LgKbdMsg *msg)
{
    int count = (short)msg->count;
    unsigned char *keys = msg->keys;
    int i;
    int ret = 0;
    for (i = 0; i < count; i++) {
        unsigned char key = keys[i];
        if (!key_in_list(slot->buf104, slot->f100, key)) {
            slot->bufE0[key >> 3] |= 1 << (key & 7);
            ret = add_key_event(&slot->q, msg, key, 1);
        }
    }
    return ret;
}
#endif

static inline void set_key_bit(LgKbdSlot *slot, unsigned char code, int type)
{
    switch (type) {
    case 1:
        slot->bufE0[code >> 3] |= 1 << (code & 7);
        break;
    case 2:
        slot->bufE0[code >> 3] &= ~(1 << (code & 7));
        break;
    case 3:
        slot->bufE0[code >> 3] |= 1 << (code & 7);
        break;
    }
}

// NONMATCHING retail spills s0-s3 in a different arrangement; inlined add_key_event not reproduced
#ifdef NONMATCHING
void CheckforModifierKeyEvents(LgKbdSlot *slot, LgKbdMsg *msg)
{
    int i;
    unsigned char changed = slot->mods ^ msg->mods;
    for (i = 0; i < 8; i++) {
        unsigned char bit = 1 << i;
        if (changed & bit) {
            unsigned char code = ModifierCodes[i];
            int type = (msg->mods & bit) ? 1 : 2;
            set_key_bit(slot, code, type);
            add_key_event(&slot->q, msg, code, type);
            set_key_bit(slot, code, type);
        }
    }
}
#endif

int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
void *memcpy(void *, const void *, unsigned int);
int WaitSema(int);
int SignalSema(int);
extern const char D_0047C030[]; // "%x "

// NONMATCHING 97/144: one extra saved register (address of tmp hoisted)
#ifdef NONMATCHING
int process_kbd_data(LgKbdMsg *msg)
{
    int i, m, n, x, y;
    unsigned int k;
    LgKbdSlot *slot;
    char str[200];
    char tmp[100];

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
    for (m = 0; m < 6; m++) {
        if (msg->keys[m + 2])
            msg->keys[n++] = msg->keys[m + 2];
    }
    msg->count = n;
    for (k = 0; k < msg->count; k++) {
    }
    slot->f10 = generate_key_release_events(slot, msg);
    slot->f10 = generate_key_press_events(slot, msg);
    memcpy(slot->buf104, msg->keys, msg->count);
    slot->f100 = msg->count;
    SignalSema(GLibData.f2C);
    str[0] = 0;
    for (y = 0; y < 32; y++) {
        for (x = 0; x < 8; x++) {
            if ((slot->bufE0[y] >> x) & 1) {
                sprintf(tmp, D_0047C030, y * 8 + x);
                strcat(str, tmp);
            }
        }
    }
    return slot->f10;
}
#endif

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

// NONMATCHING 56/60: only the store order of the thread parameter fields differs
#ifdef NONMATCHING
void CreateReaderThread(int priority)
{
    static LgThreadParam param;
    LgSemaParam sema;
    int thread;
    int current = GetThreadId();
    int old;

    param.entry = KbmReaderThread;
    param.stack = D_008E8F50;
    param.stackSize = 0x1800;
    param.initPriority = priority;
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
#endif

// NONMATCHING 75/95: retail ends both branches with a sibling call to SignalSema (`j`), ours with jal
#ifdef NONMATCHING
void mark_device_unplugged(int id)
{
    int i;
    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == id) {
            if (GLibData.ent[i].f1C == 6)
                return;
            WaitSema(GLibData.f2C);
            GLibData.ent[i].f10 = 0x80000006;
            GLibData.ent[i].h.id = -1;
            GLibData.ent[i].f1C = 6;
            GLibData.f64 = 1;
            SignalSema(GLibData.f2C);
            return;
        }
    }
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == id) {
            if (GLibData.mouse[i].f1C == 6)
                return;
            WaitSema(GLibData.f2C);
            GLibData.mouse[i].f10 = 0x80000006;
            GLibData.mouse[i].h.id = -1;
            GLibData.mouse[i].f1C = 6;
            GLibData.f68 = 1;
            SignalSema(GLibData.f2C);
            return;
        }
    }
}
#endif
