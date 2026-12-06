// Unit main/lgKbdOpen: the Logitech USB keyboard/mouse driver (C names, no mangling).
extern "C" {

int lgIsBitSet(unsigned char *a, int b)
{
    int i = b / 8;
    int m = 1 << (b - i * 8);
    return (a[i] & m) != 0;
}

int lgIsKeyPressed(unsigned char *a, int b)
{
    unsigned char bit = b;
    int m = 1 << (bit & 7);
    return (a[bit >> 3] & m) != 0;
}

extern char GLibData[];

int lgKbdEnumHint(int *p)
{
    if (!p)
        return 0x80000004;
    char *g = GLibData;
    *p = *(int *)(g + 0x64);
    *(int *)(g + 0x64) = 0;
    return 0;
}

int lgMouseEnumHint(int *p)
{
    if (!p)
        return 0x80000004;
    char *g = GLibData;
    *p = *(int *)(g + 0x68);
    *(int *)(g + 0x68) = 0;
    return 0;
}

}

extern "C" {

extern char KbdMapTable[];
int qsort_translate_table(void *table, int lo, int hi);

int lgKbdSetupTranslationTable(void *table, int count)
{
    if (!table || !count)
        return 0x80000004;
    char *g = GLibData;
    *(void **)(g + 0x7C) = table;
    *(int *)(g + 0x84) = count;
    qsort_translate_table(table, 0, count - 1);
    return 0;
}

int lgKbdResetTranslationTable(void)
{
    char *p = KbdMapTable;
    int n = 0x4B;
    if (p) {
        char *g = GLibData;
        *(int *)(g + 0x84) = n;
        *(void **)(g + 0x7C) = p;
        qsort_translate_table(p, 0, n - 1);
    }
    return 0;
}

}

extern "C" {

int ChangeThreadPriority(int tid, int prio);
int ResumeThread(int tid);
int SuspendThread(int tid);

int lgKbMChangeThreadPriority(int prio)
{
    int tid = *(int *)(GLibData + 0x30);
    if (!tid)
        return 0x80000000;
    return ChangeThreadPriority(tid, prio);
}

int lgKbMResumeThread(void)
{
    volatile int *p = (volatile int *)GLibData;
    int tid = p[12];
    if (!tid)
        return 0x80000000;
    return ResumeThread(tid) == p[12] ? 0 : 0x80000000;
}

int lgKbMSuspendThread(void)
{
    volatile int *p = (volatile int *)GLibData;
    int tid = p[12];
    if (!tid)
        return 0x80000000;
    if (SuspendThread(tid) == p[12]) {
        p[15] = 1;
        return 0;
    }
    return 0x80000000;
}

}

extern "C" {

struct LgRepeat {
    char p0[0x60];
    volatile int enable;
    char p1[0x70 - 0x64];
    volatile unsigned long long period;
    volatile unsigned int delay;
};
extern LgRepeat GLibDataRepeat asm("GLibData");
extern int GLibDataWords[] asm("GLibData");

int lgKbdSetRepeatRate(unsigned int a, unsigned int b)
{
    if (a == 0 || b == 0) {
        GLibDataWords[24] = 0;
        return 0;
    }
    if (b < 0x14)
        b = 0x14;
    if (a < 0x64)
        a = 0x64;
    if (b > 0x7D0)
        b = 0x7D0;
    if (a > 0xBB8)
        a = 0xBB8;
    LgRepeat *g = &GLibDataRepeat;
    g->delay = a;
    g->enable = 1;
    g->period = b;
    return 0;
}

}

extern "C" {

int WaitSema(int sema);
int SignalSema(int sema);

struct LgDevice {
    char p0[0x1C];
    int state;
    char p1[0x68 - 0x20];
};
struct LgGlib {
    char p0[0x2C];
    int sema;
    char p1[0x44 - 0x30];
    int deviceCount;
    char p2[0x5C - 0x48];
    int openCount;
    char p3[0x4C8 - 0x60];
    LgDevice devices[1];
};
extern LgGlib GLibDataFull asm("GLibData");

int lgMouseClose(int handle)
{
    LgGlib *g = &GLibDataFull;
    int idx = handle - 1;
    if (g->deviceCount < idx || idx < 0)
        return 0x80000004;
    char *b = (char *)g + 0x4C8;
    LgDevice *d = (LgDevice *)(b + idx * 0x68);
    WaitSema(g->sema);
    g->openCount--;
    if (d->state == 4)
        d->state = 1;
    SignalSema(g->sema);
    return 0;
}

}

extern "C" {

int lgKbdClose(int handle)
{
    LgGlib *g = &GLibDataFull;
    int idx = handle - 1;
    if (*(int *)((char *)g + 0x40) < idx || idx < 0)
        return 0x80000004;
    char *b = (char *)g + 0x88;
    int *d = (int *)(b + idx * 0x110);
    WaitSema(g->sema);
    (*(int *)((char *)g + 0x58))--;
    if (d[7] == 4)
        d[7] = 1;
    SignalSema(g->sema);
    return 0;
}

int sceSifSearchModuleByName(const char *name);
int sceSifStopModule(int id, int argc, const char *args, int *result);
int sceSifUnloadModule(int id);
int printf(const char *fmt, ...);
int lgKbMPrepareForRebootIOP(void);

int lgKbMUnloadIopModule(void)
{
    int status;
    int id = sceSifSearchModuleByName("Lgkbm");
    if (id < 0)
        return 0x80000000;
    lgKbMPrepareForRebootIOP();
    if (sceSifStopModule(id, 0, 0, &status) < 0) {
        printf("Error stopping Module\n");
        return 0x80000000;
    }
    if (sceSifUnloadModule(id) < 0) {
        printf("Error Unloading the module\n");
        return 0x80000000;
    }
    return 0;
}

struct LgKbdEnt {
    int pad[4];
    int f10;
    int pad2[2];
    int st;
    char pad3[0xF0];
};
struct LgKbdTab {
    char pad[0x40];
    int cnt;
    char pad2[0x44];
    LgKbdEnt e[1];
};
extern LgKbdTab GLibDataKbd asm("GLibData");
void initialise_keyboard(void *ent);

int lgKbdReInit(int index)
{
    int code, t;
    LgKbdEnt *p;
    index--;
    if (GLibDataKbd.cnt < index || index < 0)
        return 0x80000004;
    p = &GLibDataKbd.e[index];
    switch (p->st) {
    case 4:
        code = 1;
        break;
    case 1:
    case 2:
        code = 0x8000000f;
        break;
    case 6:
        code = 0x80000006;
        break;
    default:
        code = 0x80000000;
        break;
    }
    if (code != 1)
        return code;
    t = p->f10;
    if (t)
        return t;
    initialise_keyboard(p);
    return 0;
}

struct LgKbdEntData {
    int pad[4];
    int f10;
    int pad2[2];
    int st;
    char pad3[0xC0];
    char data[32];
    char pad4[0x10];
};
struct LgKbdChunk {
    char b[32];
};
struct LgKbdTabData {
    char pad[0x2C];
    int sem;
    char pad1[0x10];
    int cnt;
    char pad2[0x38];
    int f7C;
    int pad80;
    int f84;
    LgKbdEntData e[1];
};
extern LgKbdTabData GLibDataKbdData asm("GLibData");

int lgKbdReadState(int index, void *out)
{
    int code, t;
    LgKbdEntData *p;
    index--;
    if (GLibDataKbdData.cnt < index || index < 0 || out == 0)
        return 0x80000004;
    p = &GLibDataKbdData.e[index];
    switch (p->st) {
    case 4:
        code = 1;
        break;
    case 1:
    case 2:
        code = 0x8000000f;
        break;
    case 6:
        code = 0x80000006;
        break;
    default:
        code = 0x80000000;
        break;
    }
    if (code != 1)
        return code;
    t = p->f10;
    if (t)
        return t;
    WaitSema(GLibDataKbdData.sem);
    *(LgKbdChunk *)out = *(LgKbdChunk *)p->data;
    SignalSema(GLibDataKbdData.sem);
    return 0;
}

struct LgTransEvent {
    char pad[0xC];
    unsigned short type;
    short pad2;
};
struct LgTransIn {
    unsigned short flags;
    unsigned short count;
    LgTransEvent ev[1];
};
int TranslateEvent(LgTransEvent *e, int a, int b);

#ifdef NONMATCHING
// 117/120: the loop-count lhu is scheduled before the output store/pointer increment instead of after.
int lgKbdTranslate(int index, LgTransIn *in, int *out)
{
    int code, i, n = 0;
    LgKbdEntData *p;
    index--;
    if (GLibDataKbdData.cnt < index || index < 0 || in == 0 || out == 0)
        return 0x80000004;
    *out = 0;
    p = &GLibDataKbdData.e[index];
    switch (p->st) {
    case 4:
        code = 1;
        break;
    case 1:
    case 2:
        code = 0x8000000f;
        break;
    case 6:
        code = 0x80000006;
        break;
    default:
        code = 0x80000000;
        break;
    }
    if (code != 1)
        return code;
    if (in->flags & 0x8000)
        return 0x8000000E;
    for (i = 0; i < in->count; i++) {
        switch (in->ev[i].type) {
        case 1:
        case 3:
            if (n >= 5)
                return 0x8000000D;
            out[1 + n++] = TranslateEvent(&in->ev[i], GLibDataKbdData.f7C, GLibDataKbdData.f84);
            break;
        case 2:
            break;
        }
    }
    *out = n;
    return 0;
}
#endif

struct LgRdEnt {
    char pad00[0x10];
    int f10;
    int pad14[2];
    int st;
    int pad20;
    unsigned short head;
    unsigned short tail;
    LgTransEvent ev[10];
    LgTransEvent last;
    unsigned long next;
    char padE0[0x30];
};
struct LgRdTab {
    char pad00[0x2C];
    int sem;
    char pad30[0x10];
    int cnt;
    char pad44[0x1C];
    int f60;
    char pad64[0xC];
    long f70;
    int f78;
    int pad7C;
    unsigned long (*timeFn)();
    LgRdEnt e[1];
};
extern LgRdTab GLibDataRd asm("GLibData");
int IsEventModifier(void *ev);
void initialise_event_list(void *list);

#ifdef NONMATCHING
// 144/146: the repeat path schedules li 3 / the f70 load differently (retail hoists li 3 above the event copy).
int lgKbdRead(int index, LgTransIn *out)
{
    int code, i;
    unsigned long now;
    LgRdEnt *p;
    index--;
    if (GLibDataRd.cnt < index || index < 0 || out == 0)
        return 0x80000004;
    p = &GLibDataRd.e[index];
    switch (p->st) {
    case 4:
        code = 1;
        break;
    case 1:
    case 2:
        code = 0x8000000f;
        break;
    case 6:
        code = 0x80000006;
        break;
    default:
        code = 0x80000000;
        break;
    }
    if (code != 1)
        return code;
    if (p->f10)
        return p->f10;
    now = GLibDataRd.timeFn();
    WaitSema(GLibDataRd.sem);
    out->count = p->tail;
    if (p->tail) {
        for (i = 0; i < p->tail; i++)
            out->ev[i] = p->ev[i];
        p->last = p->ev[p->tail - 1];
        p->next = now + GLibDataRd.f78;
    } else if (GLibDataRd.f60 && p->last.type == 1 && now >= p->next && !IsEventModifier(&p->last)) {
        out->ev[0] = p->last;
        out->count = 1;
        out->ev[0].type = 3;
        p->next = now + GLibDataRd.f70;
    }
    out->flags = 0;
    initialise_event_list(p);
    SignalSema(GLibDataRd.sem);
    return 0;
}
#endif

struct LgDevInfo {
    short a, b, c, d;
    unsigned char f0 : 4;
    unsigned short pad : 10;
    unsigned short f14 : 1;
    unsigned short pad2 : 1;
};
struct LgEnumEntry {
    char pad0[6];
    LgDevInfo info;
    char pad10[8];
    int id;
    int state;
    char pad20[0xF0];
};
struct LgEnumMgr {
    char pad0[0x2C];
    int sema;
    char pad30[0x10];
    int count;
    char pad48[4];
    int min;
    char pad50[0x3C];
    LgEnumEntry entries[1];
};
extern LgEnumMgr GLibDataEnum asm("GLibData");

int lgKbdEnumerate(int id, LgDevInfo *out)
{
    LgEnumEntry *e;
    int i;

    if (id < 0 || out == 0)
        return 0x80000004;
    if (id < GLibDataEnum.min)
        GLibDataEnum.min = id;
    for (i = 0; i < GLibDataEnum.count; i++) {
        e = &GLibDataEnum.entries[i];
        if (e->state == 1) {
            WaitSema(GLibDataEnum.sema);
            e->state = 2;
            e->id = id;
            SignalSema(GLibDataEnum.sema);
            *out = e->info;
            return 0;
        }
        if (e->id == id) {
            if (e->state == 4)
                return 0x80000005;
            if (e->state == 6)
                return 0x80000006;
            if (e->state == 2)
                return 0;
        }
    }
    return 0x80000002;
}

struct LgOpenEntry {
    char pad0[0x14];
    int handle;
    int id;
    int state;
    char pad20[0xF0];
};
struct LgOpenMgr {
    char pad0[0x2C];
    int sema;
    char pad30[0x10];
    int count;
    char pad44[0x14];
    int openCount;
    char pad5C[0x88 - 0x5C];
    LgOpenEntry entries[1];
};
extern LgOpenMgr GLibDataOpen asm("GLibData");

int lgKbdOpen(int id, int *out)
{
    LgOpenEntry *e;
    int i;

    if (GLibDataOpen.count < id || id < 0 || out == 0)
        return 0x80000004;
    *out = -1;
    for (i = 0; i < GLibDataOpen.count; i++) {
        e = &GLibDataOpen.entries[i];
        if (e->id == id) {
            if (e->state == 4)
                return 0x80000005;
            if (e->state == 6)
                return 0x80000006;
            if (e->state == 2) {
                WaitSema(GLibDataOpen.sema);
                e->handle = i + 1;
                e->state = 4;
                GLibDataOpen.openCount++;
                SignalSema(GLibDataOpen.sema);
                *out = e->handle;
                return 0;
            }
        }
    }
    return 0x80000002;
}

struct LgMouseEntry {
    char pad0[6];
    LgDevInfo info;
    char pad10[8];
    int id;
    int state;
    char pad20[0x48];
};
struct LgMouseOutInfo {
    LgDevInfo info;
    char lo;
    char bit;
};
struct LgMouseMgr {
    char pad0[0x2C];
    int sema;
    char pad30[0x14];
    int count;
    char pad48[4];
    int min;
    char pad50[0x478];
    LgMouseEntry entries[1];
};
extern LgMouseMgr GLibDataMouse asm("GLibData");

struct LgMouseOpenEntry {
    char pad0[0x14];
    int handle;
    int id;
    int state;
    char pad20[0x48];
};
struct LgMouseOpenMgr {
    char pad0[0x2C];
    int sema;
    char pad30[0x14];
    int count;
    char pad48[0x14];
    int openCount;
    char pad60[0x4C8 - 0x60];
    LgMouseOpenEntry entries[1];
};
extern LgMouseOpenMgr GLibDataMouseOpen asm("GLibData");

#ifdef NONMATCHING
// 52/71 aligned, same size: retail keeps &GLibData in v1 and, once the entry is found, rebuilds the manager as
// entries - 0x4C8 (s0); ours keeps the manager and the entries pointer in separate registers. The layout is as in
// lgKbdOpen but without the `out == 0` test and with the entries at 0x4C8 (stride 0x68).
int lgMouseOpen(int id, int *out)
{
    LgMouseOpenMgr *g = &GLibDataMouseOpen;
    LgMouseOpenEntry *e;
    int i;

    *out = -1;
    if (g->count < id || id < 0)
        return 0x80000004;
    for (i = 0; i < g->count; i++) {
        e = &g->entries[i];
        if (e->id == id) {
            if (e->state == 4)
                return 0x80000005;
            if (e->state == 6)
                return 0x80000006;
            if (e->state == 2) {
                WaitSema(GLibDataMouseOpen.sema);
                e->handle = i + 1;
                e->state = 4;
                GLibDataMouseOpen.openCount++;
                SignalSema(GLibDataMouseOpen.sema);
                *out = e->handle;
                return 0;
            }
        }
    }
    return 0x80000002;
}
#endif

int lgMouseEnumerate(int id, LgMouseOutInfo *out)
{
    LgMouseEntry *e;
    int i;

    if (id < 0 || out == 0)
        return 0x80000004;
    if (id < GLibDataMouse.min)
        GLibDataMouse.min = id;
    for (i = 0; i < GLibDataMouse.count; i++) {
        e = &GLibDataMouse.entries[i];
        if (e->state == 1) {
            WaitSema(GLibDataMouse.sema);
            e->state = 2;
            e->id = id;
            SignalSema(GLibDataMouse.sema);
            out->info = e->info;
            out->bit = out->info.f14;
            out->lo = out->info.f0;
            return 0;
        }
        if (e->id == id) {
            if (e->state == 4)
                return 0x80000005;
            if (e->state == 6)
                return 0x80000006;
            if (e->state == 2)
                return 0;
        }
    }
    return 0x80000002;
}

int SuspendThread(int tid);
int TerminateThread(int tid);
int DeleteThread(int tid);
int DeleteSema(int sema);
void *memset(void *, int, unsigned int);

#ifdef NONMATCHING
// 50/88 aligned, same size: retail keeps &GLibData in v1 for the count test and copies it to s2 for the loop, and the
// closing sweep re-takes the address into s0; ours puts the address straight into s2 and shares the loop guards.
int lgKbMPrepareForRebootIOP(void)
{
    char *g;
    int i;

    g = GLibData;
    if (*(int *)(g + 0x40) > 0) {
        char *h = g;
        char *d = h + 0x88;
        for (i = 0; i < *(int *)(h + 0x40); i++) {
            if (*(int *)(d + 0x1C) == 4)
                lgKbdClose(*(int *)(d + 0x14));
            d += 0x110;
        }
    }
    g = GLibData;
    if (*(int *)(g + 0x44) > 0) {
        char *h = g;
        char *d = h + 0x4C8;
        for (i = 0; i < *(int *)(h + 0x44); i++) {
            if (*(int *)(d + 0x1C) == 4)
                lgMouseClose(*(int *)(d + 0x14));
            d += 0x68;
        }
    }
    g = GLibData;
    *(int *)(g + 0x38) = 1;
    if (*(int *)(g + 0x30)) {
        SuspendThread(*(int *)(g + 0x30));
        SignalSema(*(int *)(g + 0x28));
        TerminateThread(*(int *)(g + 0x30));
        DeleteThread(*(int *)(g + 0x30));
        *(int *)(g + 0x30) = 0;
    }
    if (*(int *)(g + 0x2C)) {
        DeleteSema(*(int *)(g + 0x2C));
        *(int *)(g + 0x2C) = 0;
    }
    if (*(int *)(g + 0x28)) {
        DeleteSema(*(int *)(g + 0x28));
        *(int *)(g + 0x28) = 0;
    }
    memset(g + 0x88, 0, 0x440);
    memset(g + 0x4C8, 0, 0x1A0);
    *(int *)(g + 0x34) = 0;
    return 0;
}
#endif

struct LgSemaParam {
    int count;
    int max;
    int init;
    int waiting;
    int attr;
    int option;
};

int CreateSema(LgSemaParam *param);
int connect_to_iop_server(void);
void init_ee_timer(void);
void CreateReaderThread(int prio);
unsigned long long get_time(void);

#ifdef NONMATCHING
// 60/98 aligned: retail keeps the high half of &GLibData in s4 and re-forms the address with an addiu before each of the
// three later stores (0x80, 0x34, and the timeFn test lives in s5); ours folds the offset into the symbol (lui + sw sym+off).
int lgKbMInit(int kbdCount, int mouseCount, int prio, void *timeFn)
{
    char *g = GLibData;
    LgSemaParam sp;

    if (*(int *)(g + 0x34)) {
        printf("lgKbMInit:: Error!!! Init already done. Returning without any action\n");
        return 0x80000000;
    }
    printf("LgKbM library version %d.%02d.%03d (%s)(built on Sep  3 2003 at 18:00:50)\n\t* reader thread priority %d\n",
           1, 6, 1, "1.06.001", prio);
    if (mouseCount > 4)
        mouseCount = 4;
    if (kbdCount > 4)
        kbdCount = 4;
    *(int *)(g + 0x40) = kbdCount;
    *(int *)(g + 0x44) = mouseCount;
    *(long long *)(g + 0x70) = 100;
    *(int *)(g + 0x78) = 500;
    *(int *)(g + 0x60) = 1;
    if (KbdMapTable) {
        *(int *)(g + 0x84) = 0x4B;
        *(char **)(g + 0x7C) = KbdMapTable;
        qsort_translate_table(KbdMapTable, 0, 0x4A);
    }
    sp.max = 1;
    *(int *)(g + 0x38) = 0;
    *(int *)(g + 0x3C) = 0;
    sp.init = 1;
    *(int *)(g + 0x2C) = CreateSema(&sp);
    if (*(int *)(g + 0x2C) == -1) {
        printf("lgkbmlib::CreateSema Error creating device_sema\n");
        for (;;) {
            asm("nop");
            asm("nop");
            asm("nop");
            asm("nop");
            asm("nop");
        }
    }
    connect_to_iop_server();
    if (!timeFn) {
        init_ee_timer();
        *(void **)(GLibData + 0x80) = (void *)get_time;
    } else {
        *(void **)(GLibData + 0x80) = timeFn;
    }
    CreateReaderThread(prio);
    *(int *)(GLibData + 0x34) = 1;
    return 0;
}
#endif

struct LgMouseSlot {
    char pad[4];
    char buttons;
    signed char dx, dy, dz;
};
struct LgMouseRdEnt {
    char pad0[0x10];
    int f10;
    char pad14[8];
    int st;
    int head;
    char pad24[4];
    char pad28[0x14];
    unsigned short n;
    char pad3E[2];
    LgMouseSlot slot[5];
};
struct LgMouseRdOut {
    char pad0[4];
    char changed;
    char pad5[3];
    int x, y, z;
    short n;
    char pad16[2];
    LgMouseSlot slot[5];
};
struct LgMouseRdMgr {
    char pad0[0x2C];
    int sema;
    char pad30[0x14];
    int count;
    char pad48[0x480];
    LgMouseRdEnt e[1];
};
extern LgMouseRdMgr GLibDataMouseRd asm("GLibData");
void initialise_mouse(LgMouseRdEnt *e);

#ifdef NONMATCHING
// 81/127 aligned, 0x1f4 vs 0x1fc: retail keeps the slot pointer/offsets in more registers (frame 0x40 vs 0x30). Draft of the ring-buffer copy, in the shape of lgKbdRead.
int lgMouseRead(int index, LgMouseRdOut *out)
{
    int code, i, prev = 0, changed = 0;
    LgMouseRdEnt *p;
    index--;
    if (GLibDataMouseRd.count < index || index < 0 || out == 0)
        return 0x80000004;
    p = &GLibDataMouseRd.e[index];
    switch (p->st) {
    case 4:
        code = 1;
        break;
    case 1:
    case 2:
        code = 0x8000000f;
        break;
    case 6:
        code = 0x80000006;
        break;
    default:
        code = 0x80000000;
        break;
    }
    if (code != 1)
        return code;
    if (p->f10)
        return p->f10;
    memset(out, 0, 0x14);
    WaitSema(GLibDataMouseRd.sema);
    for (i = 0; i < p->n; i++) {
        LgMouseSlot *s = &p->slot[(p->head + i) % 5];
        out->slot[i] = *s;
        out->x += s->dx;
        out->y += s->dy;
        out->z += s->dz;
        if (prev && prev != s->buttons)
            changed = 1;
        prev = s->buttons;
    }
    out->changed = changed;
    out->n = p->n;
    initialise_mouse(p);
    SignalSema(GLibDataMouseRd.sema);
    return 0;
}
#endif

}
