/* main/lgKbdRead ..: the Logitech USB keyboard/mouse library, a C library linked into the game (-G0): reading, translation
   and set-up. The rest of the unit is in src/main/lgkbdopen.cpp. */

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
    unsigned short code;
    unsigned short p6;
    unsigned short leds;
    unsigned short mods;
    unsigned short type;
    unsigned short pE;
} LgKbdEvent;
typedef struct LgKbdQueue {
    unsigned short head;
    unsigned short count;
    LgKbdEvent ev[10];
} LgKbdQueue;
typedef struct LgKbdSlot {
    LgDevHdr h;                 /* 0x00 */
    int status;                 /* 0x10 */
    int handle;                 /* 0x14 */
    int id;                     /* 0x18 */
    int state;                  /* 0x1C: 1 plugged in, 2 enumerated, 4 open, 6 unplugged */
    unsigned char leds;         /* 0x20 */
    unsigned char mods;
    short p22;
    LgKbdQueue q;               /* 0x24 */
    LgKbdEvent last;            /* 0xC8: the key that repeats */
    unsigned long next;         /* 0xD8: when it does */
    unsigned char bits[0x20];   /* 0xE0 */
    int nkeys;                  /* 0x100 */
    unsigned char keys[8];
    int p10C;
} LgKbdSlot;
typedef struct LgMouseEvent {
    int w;
    unsigned char buttons;
    signed char dx, dy, dz;
} LgMouseEvent;
typedef struct LgMouseQueue {
    char p0[0x14];
    unsigned short count;       /* 0x14 */
    unsigned short p16;
    LgMouseEvent ev[5];         /* 0x18 */
} LgMouseQueue;
typedef struct LgMouseSlot {
    LgDevHdr h;                 /* 0x00 */
    int status;                 /* 0x10 */
    int handle;                 /* 0x14 */
    int id;                     /* 0x18 */
    int state;                  /* 0x1C */
    int tail;                   /* 0x20 */
    int head;                   /* 0x24 */
    LgMouseQueue q;             /* 0x28 */
} LgMouseSlot;
typedef struct LgTransEntry {   /* 10 bytes */
    unsigned short caps : 1;    /* the caps lock works on it */
    unsigned short num : 1;     /* only with the num lock */
    unsigned short pad : 6;
    unsigned short key : 8;
    unsigned short value[4];
} LgTransEntry;
typedef struct LgLib {
    char rpc[0x28];             /* 0x00 */
    int rpc_sema;               /* 0x28 */
    int device_sema;            /* 0x2C */
    int thread;                 /* 0x30 */
    int initialised;            /* 0x34 */
    int closing;                /* 0x38 */
    int suspend;                /* 0x3C */
    int nkbds;                  /* 0x40 */
    int nmice;                  /* 0x44 */
    char p48[0x10];
    int kbds_open;              /* 0x58 */
    int mice_open;              /* 0x5C */
    int repeat;                 /* 0x60 */
    int kbd_hint;               /* 0x64 */
    int mouse_hint;             /* 0x68 */
    int p6C;
    union { unsigned long l; int i; } period;
    int delay;                  /* 0x78 */
    LgTransEntry *table;        /* 0x7C */
    unsigned long (*time)(void);        /* 0x80 */
    int table_size;             /* 0x84 */
    LgKbdSlot kbd[4];           /* 0x88 */
    LgMouseSlot mouse[4];       /* 0x4C8 */
} LgLib;

typedef struct LgKbdData {
    unsigned short flags;
    unsigned short count;
    LgKbdEvent ev[10];
} LgKbdData;
typedef struct LgKeys {
    int count;
    union { unsigned int value; unsigned char b[4]; } key[5];
} LgKeys;
typedef struct LgMouseData {
    int p0;
    unsigned char changed;      /* 0x04 */
    char p5[3];
    int x, y, z;                /* 0x08 */
    unsigned short count;       /* 0x14 */
    LgMouseEvent ev[5];         /* 0x18 */
} LgMouseData;
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

extern LgLib GLibData;
extern LgTransEntry KbdMapTable[];
extern int printf(const char *fmt, ...);
extern void *memset(void *p, int c, unsigned int n);
extern int WaitSema(int id);
extern int SignalSema(int id);
extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int SuspendThread(int id);
extern int TerminateThread(int id);
extern int DeleteThread(int id);
extern int IsEventModifier(LgKbdEvent *ev);
extern void initialise_event_list(LgKbdSlot *kbd);
extern void initialise_mouse(LgMouseSlot *mouse);
extern int lgKbdClose(int handle);
extern int lgMouseClose(int handle);
extern int connect_to_iop_server(void);
extern int init_ee_timer(void);
extern void CreateReaderThread(int priority);
extern unsigned long get_time(void);
int TranslateEvent(LgKbdEvent *ev, LgTransEntry *table, int size);
void qsort_translate_table(LgTransEntry *table, int lo, int hi);

/* what a device in this state answers to a request: 1 when it is open */
static inline int check_state(int state)
{
    switch (state) {
    case 4:
        return 1;
    case 1:
    case 2:
        return 0x8000000F;
    case 6:
        return 0x80000006;
    }
    return 0x80000000;
}

#ifdef NONMATCHING
/* Exact with the period in a union with an int, but nothing in the library uses those 8 bytes as anything but a 64-bit
   value (0x2E66E8, 0x2E6F7C, 0x2E7738): the original's form is open. */
int lgKbdRead(int handle, LgKbdData *out)
{
    LgKbdSlot *kbd;
    unsigned long now;
    int r;
    int i;

    handle--;
    if (handle > GLibData.nkbds || handle < 0 || !out)
        return 0x80000004;
    kbd = &GLibData.kbd[handle];
    r = check_state(kbd->state);
    if (r != 1)
        return r;
    if (kbd->status)
        return kbd->status;
    now = GLibData.time();
    WaitSema(GLibData.device_sema);
    out->count = kbd->q.count;
    if (kbd->q.count) {
        for (i = 0; i < kbd->q.count; i++)
            out->ev[i] = kbd->q.ev[i];
        kbd->last = kbd->q.ev[kbd->q.count - 1];
        kbd->next = now + GLibData.delay;
    } else if (GLibData.repeat && kbd->last.type == 1 && now >= kbd->next && !IsEventModifier(&kbd->last)) {
        out->ev[0] = kbd->last;
        out->count = 1;
        out->ev[0].type = 3;
        kbd->next = now + GLibData.period.l;
    }
    out->flags = 0;
    initialise_event_list(kbd);
    SignalSema(GLibData.device_sema);
    return 0;
}
#endif

int lgKbdTranslate(int handle, LgKbdData *data, LgKeys *out)
{
    LgKbdSlot *kbd;
    int r;
    int i;
    int n = 0;

    handle--;
    if (handle > GLibData.nkbds || handle < 0 || !data || !out)
        return 0x80000004;
    out->count = 0;
    kbd = &GLibData.kbd[handle];
    r = check_state(kbd->state);
    if (r != 1)
        return r;
    if (data->flags & 0x8000)
        return 0x8000000E;
    for (i = 0; i < data->count; i++) {
        switch (data->ev[i].type) {
        case 1:
        case 3:
            if (n >= 5)
                return 0x8000000D;
            out->key[n++].value = TranslateEvent(&data->ev[i], GLibData.table, GLibData.table_size);
            break;
        case 2:
            break;
        }
    }
    out->count = n;
    return 0;
}

#ifdef NONMATCHING
/* Not matching: 52 of 71; retail reaches the library's data from the address of the first mouse. */
int lgMouseOpen(int id, int *handle)
{
    LgMouseSlot *mouse;
    int i;
    LgLib *g = &GLibData;

    *handle = -1;
    if (id > g->nmice || id < 0)
        return 0x80000004;
    for (i = 0; i < g->nmice; i++) {
        mouse = &g->mouse[i];
        if (mouse->id == id) {
            if (mouse->state == 4)
                return 0x80000005;
            if (mouse->state == 6)
                return 0x80000006;
            if (mouse->state == 2) {
                WaitSema(GLibData.device_sema);
                mouse->handle = i + 1;
                mouse->state = 4;
                GLibData.mice_open++;
                SignalSema(GLibData.device_sema);
                *handle = mouse->handle;
                return 0;
            }
        }
    }
    return 0x80000002;
}
#endif

#ifdef NONMATCHING
/* Not matching: 106 of 127; the address of the event is made in another way. */
int lgMouseRead(int handle, LgMouseData *out)
{
    LgMouseSlot *mouse;
    LgMouseQueue *q;
    LgMouseEvent *ev;
    int r;
    int i;
    int n;
    int buttons = 0;
    int changed = 0;

    handle--;
    if (handle > GLibData.nmice || handle < 0 || !out)
        return 0x80000004;
    mouse = &GLibData.mouse[handle];
    r = check_state(mouse->state);
    if (r != 1)
        return r;
    if (mouse->status)
        return mouse->status;
    memset(out, 0, 0x14);
    q = &mouse->q;
    WaitSema(GLibData.device_sema);
    for (i = 0; i < q->count; i++) {
        n = (mouse->tail + i) % 5;
        out->ev[i] = q->ev[n];
        out->x += q->ev[n].dx;
        out->y += q->ev[n].dy;
        out->z += q->ev[n].dz;
        if (buttons && buttons != q->ev[n].buttons)
            changed = 1;
        buttons = q->ev[n].buttons;
    }
    out->changed = changed;
    out->count = q->count;
    initialise_mouse(mouse);
    SignalSema(GLibData.device_sema);
    return 0;
}
#endif

int lgKbMPrepareForRebootIOP(void)
{
    LgKbdSlot *kbd;
    LgMouseSlot *mouse;
    int i;

    for (i = 0; i < GLibData.nkbds; i++) {
        kbd = &GLibData.kbd[i];
        if (kbd->state == 4)
            lgKbdClose(kbd->handle);
    }
    for (i = 0; i < GLibData.nmice; i++) {
        mouse = &GLibData.mouse[i];
        if (mouse->state == 4)
            lgMouseClose(mouse->handle);
    }
    GLibData.closing = 1;
    if (GLibData.thread) {
        SuspendThread(GLibData.thread);
        SignalSema(GLibData.rpc_sema);
        TerminateThread(GLibData.thread);
        DeleteThread(GLibData.thread);
        GLibData.thread = 0;
    }
    if (GLibData.device_sema) {
        DeleteSema(GLibData.device_sema);
        GLibData.device_sema = 0;
    }
    if (GLibData.rpc_sema) {
        DeleteSema(GLibData.rpc_sema);
        GLibData.rpc_sema = 0;
    }
    memset(GLibData.kbd, 0, sizeof(GLibData.kbd));
    memset(GLibData.mouse, 0, sizeof(GLibData.mouse));
    GLibData.initialised = 0;
    return 0;
}

static inline void set_table(LgTransEntry *table, int size)
{
    if (table) {
        GLibData.table = table;
        GLibData.table_size = size;
        qsort_translate_table(table, 0, size - 1);
    }
}

int lgKbMInit(int kbds, int mice, int priority, unsigned long (*time)(void))
{
    struct SemaParam sema;

    if (GLibData.initialised) {
        printf("lgKbMInit:: Error!!! Init already done. Returning without any action\n");
        return 0x80000000;
    }
    printf("LgKbM library version %d.%02d.%03d (%s)(built on Sep  3 2003 at 18:00:50)\n\t* reader thread priority %d\n", 1, 6,
           1, "1.06.001", priority);
    if (mice > 4)
        mice = 4;
    if (kbds > 4)
        kbds = 4;
    GLibData.nkbds = kbds;
    GLibData.nmice = mice;
    GLibData.period.l = 100;
    GLibData.delay = 500;
    GLibData.repeat = 1;
    set_table(KbdMapTable, 75);
    GLibData.closing = 0;
    GLibData.suspend = 0;
    sema.initCount = 1;
    sema.maxCount = 1;
    GLibData.device_sema = CreateSema(&sema);
    if (GLibData.device_sema == -1) {
        printf("lgkbmlib::CreateSema Error creating device_sema\n");
        while (1)
            ;
    }
    connect_to_iop_server();
    if (!time) {
        init_ee_timer();
        GLibData.time = get_time;
    } else {
        GLibData.time = time;
    }
    CreateReaderThread(priority);
    GLibData.initialised = 1;
    return 0;
}

/* the modifier keys and locks of an event */
typedef struct LgMods {
    unsigned int shift : 1;
    unsigned int caps : 1;
    unsigned int num : 1;
    unsigned int altgr : 1;
} LgMods;

/* looks the key up in the sorted table; 0xC0000000 or 0x80000000 with the key itself when it has no character */
#ifdef NONMATCHING
/* Not matching: 88 of 90; retail sets 1 and clears it without shift, ours the other way round. */
unsigned int GetAsciiCode(unsigned char key, LgMods mods, LgTransEntry *table, int size)
{
    unsigned int flag = 0x80000000;
    int lo = 0;
    int hi = size - 1;
    int mid;
    long col;

    while (lo <= hi) {
        mid = (lo + hi) / 2;
        if (table[mid].key > key) {
            hi = mid - 1;
        } else if (table[mid].key < key) {
            lo = mid + 1;
        } else {
            if (table[mid].num) {
                if (!mods.num) {
                    flag |= 0x40000000;
                    break;
                }
            }
            if (mods.altgr) {
                col = mods.shift ? 3 : 2;
            } else {
                col = 0;
                if (mods.shift)
                    col = 1;
                if (mods.caps)
                    col ^= table[mid].caps;
            }
            switch (col) {
            case 1:
                return table[mid].value[1];
            case 2:
                return table[mid].value[2];
            case 3:
                return table[mid].value[3];
            case 0:
            default:
                return table[mid].value[0];
            }
        }
    }
    return key | flag;
}
#endif

static inline void swap_entries(LgTransEntry *table, int a, int b)
{
    LgTransEntry t = table[a];

    table[a] = table[b];
    table[b] = t;
}

#ifdef NONMATCHING
/* Not matching: 102 of 118; the frame has one temporary entry more than retail's. */
void qsort_translate_table(LgTransEntry *table, int lo, int hi)
{
    int last;
    int i;

    if (lo >= hi)
        return;
    swap_entries(table, lo, (lo + hi) / 2);
    last = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (table[i].key < table[lo].key)
            swap_entries(table, ++last, i);
    }
    swap_entries(table, lo, last);
    qsort_translate_table(table, lo, last - 1);
    qsort_translate_table(table, last + 1, hi);
}
#endif

int TranslateEvent(LgKbdEvent *ev, LgTransEntry *table, int size)
{
    LgMods mods;
    unsigned int flag = 0;
    unsigned int c;
    unsigned char key;

    key = ev->code;
    mods.shift = (ev->mods & 0x22) != 0;
    mods.caps = (ev->leds & 2) != 0;
    mods.altgr = (ev->mods & 0x40) != 0;
    mods.num = (ev->leds & 1) != 0;
    if (ev->type == 3)
        flag = 0x20000000;
    if (ev->mods & 4)
        return key | flag | 0x80000000;
    c = GetAsciiCode(key, mods, table, size);
    if (c == 0) {
        c = key;
        flag |= 0x80000000;
    }
    return c | flag;
}
