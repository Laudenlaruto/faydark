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
    int *p = (int *)GLibData;
    int tid = p[12];
    if (!tid)
        return 0x80000000;
    return ResumeThread(tid) == p[12] ? 0 : 0x80000000;
}

int lgKbMSuspendThread(void)
{
    int *p = (int *)GLibData;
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
    int enable;
    char p1[0x70 - 0x64];
    unsigned long long period;
    unsigned int delay;
};

int lgKbdSetRepeatRate(unsigned int a, unsigned int b)
{
    if (a == 0 || b == 0) {
        ((LgRepeat *)GLibData)->enable = 0;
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
    LgRepeat *g = (LgRepeat *)GLibData;
    g->delay = a;
    g->period = b;
    g->enable = 1;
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

int lgMouseClose(int handle)
{
    LgGlib *g = (LgGlib *)GLibData;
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
    LgGlib *g = (LgGlib *)GLibData;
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
void initialise_keyboard(void *ent);

int lgKbdReInit(int index)
{
    int code, t;
    LgKbdEnt *p;
    index--;
    if (((LgKbdTab *)GLibData)->cnt < index || index < 0)
        return 0x80000004;
    p = &((LgKbdTab *)GLibData)->e[index];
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

int lgKbdReadState(int index, void *out)
{
    int code, t;
    LgKbdEntData *p;
    index--;
    if (((LgKbdTabData *)GLibData)->cnt < index || index < 0 || out == 0)
        return 0x80000004;
    p = &((LgKbdTabData *)GLibData)->e[index];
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
    WaitSema(((LgKbdTabData *)GLibData)->sem);
    *(LgKbdChunk *)out = *(LgKbdChunk *)p->data;
    SignalSema(((LgKbdTabData *)GLibData)->sem);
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
int IsEventModifier(void *ev);
void initialise_event_list(void *list);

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

int lgKbdEnumerate(int id, LgDevInfo *out)
{
    LgEnumEntry *e;
    int i;

    if (id < 0 || out == 0)
        return 0x80000004;
    if (id < ((LgEnumMgr *)GLibData)->min)
        ((LgEnumMgr *)GLibData)->min = id;
    for (i = 0; i < ((LgEnumMgr *)GLibData)->count; i++) {
        e = &((LgEnumMgr *)GLibData)->entries[i];
        if (e->state == 1) {
            WaitSema(((LgEnumMgr *)GLibData)->sema);
            e->state = 2;
            e->id = id;
            SignalSema(((LgEnumMgr *)GLibData)->sema);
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

int lgKbdOpen(int id, int *out)
{
    LgOpenEntry *e;
    int i;

    if (((LgOpenMgr *)GLibData)->count < id || id < 0 || out == 0)
        return 0x80000004;
    *out = -1;
    for (i = 0; i < ((LgOpenMgr *)GLibData)->count; i++) {
        e = &((LgOpenMgr *)GLibData)->entries[i];
        if (e->id == id) {
            if (e->state == 4)
                return 0x80000005;
            if (e->state == 6)
                return 0x80000006;
            if (e->state == 2) {
                WaitSema(((LgOpenMgr *)GLibData)->sema);
                e->handle = i + 1;
                e->state = 4;
                ((LgOpenMgr *)GLibData)->openCount++;
                SignalSema(((LgOpenMgr *)GLibData)->sema);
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

int lgMouseEnumerate(int id, LgMouseOutInfo *out)
{
    LgMouseEntry *e;
    int i;

    if (id < 0 || out == 0)
        return 0x80000004;
    if (id < ((LgMouseMgr *)GLibData)->min)
        ((LgMouseMgr *)GLibData)->min = id;
    for (i = 0; i < ((LgMouseMgr *)GLibData)->count; i++) {
        e = &((LgMouseMgr *)GLibData)->entries[i];
        if (e->state == 1) {
            WaitSema(((LgMouseMgr *)GLibData)->sema);
            e->state = 2;
            e->id = id;
            SignalSema(((LgMouseMgr *)GLibData)->sema);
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
void initialise_mouse(LgMouseRdEnt *e);

}
