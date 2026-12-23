/* main/SetT2: Sony SDK libkernl, timer counters. */

typedef unsigned int u_int;
typedef unsigned long u_long;

typedef struct Counter {
    struct Counter *next;       /* 0x00: free list, or the queue ordered by deadline */
    struct Counter *prev;       /* 0x04 */
    int id;                     /* 0x08: low bits of its id, 0 while free */
    u_int flags;                /* 0x0C: 1 running, 2 has a handler */
    u_long base;                /* 0x10: bus time it was started at */
    u_long count;               /* 0x18: ticks counted before that */
    u_long compare;             /* 0x20 */
    u_long (*handler)(int id, u_long compare, u_long count, void *arg, void *addr);   /* 0x28 */
    void *gp;                   /* 0x2C */
    void *arg;                  /* 0x30 */
    u_int pad34[3];
} Counter;

typedef struct Timer {
    u_long rollover;            /* 0x00: overflows of the hardware counter */
    int handlerId;              /* 0x08: of cbTimerHandler, negative while not initialised */
    int serial;                 /* 0x0C: counters allocated so far */
    int used;                   /* 0x10 */
    Counter *free;              /* 0x14 */
    Counter *queue;             /* 0x18 */
    int current;                /* 0x1C: id of the counter whose handler runs */
} Timer;

#define T2_COUNT (*(volatile u_int *)0x10001000)
#define T2_MODE (*(volatile u_int *)0x10001010)

#define COUNTER_ID(c) (((u_int)(c) << 4) | (c)->id)
#define COUNTER_OF(id) ((Counter *)(((u_int)(id) >> 10) << 6))

/* shared with the interrupt handler */
extern Timer g_Timer;
extern Counter g_CounterBuf[128];

extern int DIntr(void);
extern int EIntr(void);
extern int _InitAlarm(void);
extern void *memset(void *, int, u_int);
extern int AddIntcHandler2(int cause, void *handler, int next, void *arg);
extern int RemoveIntcHandler(int cause, int id);
extern int EnableIntc(int cause);
extern int DisableIntc(int cause);
extern void SetT2_COUNT(u_int count);
extern void SetT2_MODE(u_int mode);
extern void SetT2_COMP(u_int comp);
extern float __floatdisf(long);
extern u_long __fixunssfdi(float);

int cbTimerHandler(int cause);
u_long iGetTimerSystemTime(void);
int iAllocTimerCounter(void);
int iFreeTimerCounter(int id);
int iGetTimerUsedUnusedCounters(int *used, int *unused);
int iStartTimerCounter(int id);
int iStopTimerCounter(int id);
int iSetTimerHandler(int id, u_long compare, void *handler, void *arg);

/* the registers are written from kernel mode, through their uncached mirror */
extern void SetT2(u_int reg, u_int value);

void SetT2_COUNT(u_int count)
{
    SetT2(0xb0001000, count);
}

void SetT2_MODE(u_int mode)
{
    SetT2(0xb0001010, mode);
}

void SetT2_COMP(u_int comp)
{
    SetT2(0xb0001020, comp);
}

int InitTimer(u_int mode)
{
    int i;
    int ret;
    int intr;
    u_int m;

    if (g_Timer.handlerId >= 0)
        return 0x80008001;
    g_Timer.rollover = 0;
    g_Timer.used = 0;
    memset(g_CounterBuf, 0, sizeof(g_CounterBuf));
    g_Timer.free = g_CounterBuf;
    for (i = 127; i >= 0; i--)
        g_CounterBuf[i].next = &g_CounterBuf[i + 1];
    g_CounterBuf[127].next = 0;
    _InitAlarm();
    ret = AddIntcHandler2(11, cbTimerHandler, 0, 0);
    if (ret < 0)
        return 0x80009021;
    g_Timer.handlerId = ret;
    intr = DIntr();
    m = T2_MODE;
    m = (m & ~3) | mode;
    m |= 0x300;
    if (!(m & 0x80)) {
        SetT2_COUNT(0);
        m |= 0xc80;
        SetT2_COMP(0xffff);
    }
    SetT2_MODE(m);
    EnableIntc(11);
    if (intr)
        EIntr();
    return 0;
}

#ifdef NONMATCHING
/* // FAKEMATCH: exact only with Timer.used declared volatile; 43/46 without. */
int EndTimer(void)
{
    int intr;

    if (g_Timer.handlerId < 0)
        return 0x80008001;
    if (g_Timer.used)
        return 0x80000010;
    intr = DIntr();
    if (RemoveIntcHandler(11, g_Timer.handlerId) == 0) {
        DisableIntc(11);
        SetT2_MODE(0xc00);
        SetT2_COUNT(0);
    }
    g_Timer.handlerId = -1;
    g_Timer.rollover = 0;
    if (intr)
        EIntr();
    return 0;
}
#endif

int GetTimerPreScaleFactor(void)
{
    if (g_Timer.handlerId < 0)
        return 0x80008001;
    return T2_MODE & 3;
}

void SetNextComp(u_long now);

int StartTimerSystemTime(void)
{
    int intr;
    u_int mode;

    intr = DIntr();
    mode = T2_MODE;
    if (mode & 0x80) {
        if (intr)
            EIntr();
        return 1;
    }
    SetT2_MODE((mode & ~0xc00) | 0x80);
    SetNextComp(iGetTimerSystemTime());
    if (intr)
        EIntr();
    return 0;
}

int StopTimerSystemTime(void)
{
    int intr;
    u_int mode;

    intr = DIntr();
    mode = T2_MODE;
    if (!(mode & 0x80)) {
        if (intr)
            EIntr();
        return 0;
    }
    SetT2_MODE(mode & ~0xc80);
    if (intr)
        EIntr();
    return 1;
}

#ifdef NONMATCHING
/* SetNextComp: 80/100 aligned, 0x170 vs 0x190: retail's 64-bit queue walk is laid out differently. */
void SetNextComp(u_long now)
{
    Counter *c = g_Timer.queue;
    u_long next;
    u_long t;
    u_int mode;
    int prescale;

    if (g_Timer.current >= 0)
        return;
    mode = T2_MODE;
    if (c == 0) {
        SetT2_COMP(0);
        SetT2_MODE(mode & ~0x800);
        return;
    }
    next = c->compare + c->base - c->count;
    for (c = c->next; c != 0; c = c->next) {
        t = c->compare + c->base - c->count;
        if (t >= next + 0x7333)
            break;
        next = t;
    }
    prescale = mode & 3;
    if ((long)(next - now) < 0x7333) {
        SetT2_COMP(T2_COUNT + (int)(0x7333UL >> (prescale * 4)));
        SetT2_MODE(mode & ~0x800);
    } else {
        SetT2_MODE(mode & ~0x800);
        SetT2_COMP(next >> (prescale * 4));
    }
}
#endif

void InsertAlarm(Counter *c)
{
    Counter *prev = 0;
    Counter *p;
    u_long t = c->compare + c->base - c->count;

    for (p = g_Timer.queue; p != 0; prev = p, p = p->next) {
        if (t < p->compare + p->base - p->count)
            break;
    }
    c->prev = prev;
    c->next = p;
    if (p)
        p->prev = c;
    if (prev)
        prev->next = c;
    else
        g_Timer.queue = c;
}

Counter *UnlinkAlarm(Counter *c)
{
    Counter *next = c->next;

    if (c->prev)
        c->prev->next = next;
    else
        g_Timer.queue = next;
    if (next)
        next->prev = c->prev;
    c->prev = 0;
    return next;
}

#ifdef NONMATCHING
/* cbTimerHandler: draft. Retail loads each counter's $gp before calling its handler (GetGp/SetGp stand for
   that) and ends with the SDK's ExitHandler macro (sync; ei), both assembly. */
extern void SetGp(void *);
extern void ExitHandler(void);

int cbTimerHandler(int cause)
{
    Counter *c;
    Counter *next;
    u_int mode;
    u_int count;
    u_long now;
    u_long deadline;
    u_long ret;
    int prescale;

    if (T2_MODE & 0x400) {
        for (c = g_Timer.queue; c != 0; c = next) {
            count = T2_COUNT;
            mode = T2_MODE;
            deadline = c->compare + c->base - c->count;
            if (mode & 0x800) {
                g_Timer.rollover++;
                SetT2_MODE(mode & ~0x400);
                count = T2_COUNT;
            }
            now = ((g_Timer.rollover << 16) | count) << ((mode & 3) * 4);
            if (now < deadline)
                break;
            next = UnlinkAlarm(c);
            g_Timer.current = COUNTER_ID(c);
            SetGp(c->gp);
            ret = c->handler(COUNTER_ID(c), c->compare, c->count + now - c->base, c->arg, 0);
            if (ret == 0) {
                c->flags &= ~2;
            } else if (ret == (u_long)-1) {
                c->next = g_Timer.free;
                g_Timer.free = c;
                c->id = 0;
                c->flags = 0;
            } else {
                if (ret < 0x3999)
                    ret = 0x3999;
                c->compare += ret;
                InsertAlarm(c);
            }
        }
    }
    g_Timer.current = -1;
    count = T2_COUNT;
    mode = T2_MODE;
    if (mode & 0x800) {
        g_Timer.rollover++;
        SetT2_MODE(mode & ~0x400);
        count = T2_COUNT;
    }
    SetNextComp(((g_Timer.rollover << 16) | count) << ((mode & 3) * 4));
    if (T2_MODE & 0x800) {
        g_Timer.rollover++;
        SetT2_MODE(T2_MODE & ~0x400);
        T2_COUNT;
    }
    g_Timer.rollover;
    ExitHandler();
    return 0;
}
#endif

#ifdef NONMATCHING
/* iGetTimerSystemTime and GetTimerSystemTime: retail reads T2_COUNT with lwu; volatile reads here give lw and a zero extension. */
u_long iGetTimerSystemTime(void)
{
    u_long count;
    u_int mode;
    u_long rollover;

    count = T2_COUNT;
    mode = T2_MODE;
    rollover = g_Timer.rollover;
    if (mode & 0x800) {
        count = T2_COUNT;
        rollover++;
    }
    return (count | (rollover << 16)) << ((mode & 3) * 4);
}

u_long GetTimerSystemTime(void)
{
    int intr;
    u_long t;

    intr = DIntr();
    t = iGetTimerSystemTime();
    if (intr)
        EIntr();
    return t;
}
#endif

#ifdef NONMATCHING
/* // FAKEMATCH: exact only with Timer.serial and Counter.id declared volatile; 22/28 without. */
int iAllocTimerCounter(void)
{
    Counter *c = g_Timer.free;

    if (c == 0)
        return 0x80008005;
    g_Timer.used++;
    g_Timer.free = c->next;
    c->handler = 0;
    c->flags = 0;
    c->count = 0;
    g_Timer.serial++;
    c->id = ((g_Timer.serial << 1) & 0x3fe) | 1;
    return COUNTER_ID(c);
}
#endif

int AllocTimerCounter(void)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iAllocTimerCounter();
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* 38/40 aligned; exact with Timer.used volatile (FAKEMATCH). */
int iFreeTimerCounter(int id)
{
    Counter *c = COUNTER_OF(id);

    if (id < 0 || (id & 0x3ff) != c->id)
        return 0x80008002;
    if (g_Timer.current == id)
        return 0x80000010;
    if (c->flags & 2)
        UnlinkAlarm(c);
    c->id = 0;
    c->flags = 0;
    c->next = g_Timer.free;
    g_Timer.free = c;
    g_Timer.used--;
    return 0;
}
#endif

int FreeTimerCounter(int id)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iFreeTimerCounter(id);
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* // FAKEMATCH: exact only with Timer.used declared volatile; 18/20 without. */
int iGetTimerUsedUnusedCounters(int *used, int *unused)
{
    if (g_Timer.handlerId < 0)
        return 0x80008001;
    if (used)
        *used = g_Timer.used;
    if (unused)
        *unused = 128 - g_Timer.used;
    return 0;
}
#endif

int GetTimerUsedUnusedCounters(int *used, int *unused)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iGetTimerUsedUnusedCounters(used, unused);
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* // FAKEMATCH: exact only with Timer.current declared volatile; 41/43 without. */
int iStartTimerCounter(int id)
{
    Counter *c = COUNTER_OF(id);
    u_long now;

    if (id < 0 || (id & 0x3ff) != c->id)
        return 0x80008002;
    if (g_Timer.current == id)
        return 0x80000010;
    if (c->flags & 1)
        return 1;
    now = iGetTimerSystemTime();
    c->base = now;
    c->flags |= 1;
    if (c->flags & 2) {
        InsertAlarm(c);
        SetNextComp(now);
    }
    return 0;
}
#endif

int StartTimerCounter(int id)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iStartTimerCounter(id);
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* // FAKEMATCH: exact only with Timer.current declared volatile; 47/49 without. */
int iStopTimerCounter(int id)
{
    Counter *c = COUNTER_OF(id);
    u_long now;
    u_int flags;

    if (id < 0 || (id & 0x3ff) != c->id)
        return 0x80008002;
    if (g_Timer.current == id)
        return 0x80000010;
    if (!(c->flags & 1))
        return 0;
    now = iGetTimerSystemTime();
    flags = c->flags;
    c->count += now - c->base;
    c->flags = flags & ~1;
    if (flags & 2) {
        UnlinkAlarm(c);
        SetNextComp(now);
    }
    return 1;
}
#endif

int StopTimerCounter(int id)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iStopTimerCounter(id);
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* SetTimerCount: 48/51 aligned, the order of the two stores after iGetTimerSystemTime. */
u_long SetTimerCount(int id, u_long count)
{
    Counter *c = COUNTER_OF(id);
    int intr;
    u_long ret;

    intr = DIntr();
    if (id < 0 || (id & 0x3ff) != c->id || g_Timer.current == id) {
        if (intr)
            EIntr();
        return -1;
    }
    ret = c->count;
    if (c->flags & 1) {
        u_long now = iGetTimerSystemTime();
        c->count = count;
        ret += now - c->base;
        c->base = now;
    } else {
        c->count = count;
    }
    if (intr)
        EIntr();
    return ret;
}
#endif

u_long iGetTimerBaseTime(int id)
{
    Counter *c = COUNTER_OF(id);

    if (id < 0 || (id & 0x3ff) != c->id)
        return -1;
    if (c->flags & 1)
        return c->base - c->count;
    return 0;
}

u_long GetTimerBaseTime(int id)
{
    int intr;
    u_long ret;

    intr = DIntr();
    ret = iGetTimerBaseTime(id);
    if (intr)
        EIntr();
    return ret;
}

u_long iGetTimerCount(int id)
{
    Counter *c = COUNTER_OF(id);
    u_long ret;

    if (id < 0 || (id & 0x3ff) != c->id)
        return -1;
    ret = c->count;
    if (c->flags & 1)
        ret += iGetTimerSystemTime() - c->base;
    return ret;
}

u_long GetTimerCount(int id)
{
    int intr;
    u_long ret;

    intr = DIntr();
    ret = iGetTimerCount(id);
    if (intr)
        EIntr();
    return ret;
}

#ifdef NONMATCHING
/* iSetTimerHandler: 54/61 aligned. Retail stores $gp, which plain C can't name (GetGp stands for it). */
extern void *GetGp(void);

int iSetTimerHandler(int id, u_long compare, void *handler, void *arg)
{
    Counter *c = COUNTER_OF(id);

    if (id < 0 || (id & 0x3ff) != c->id)
        return 0x80008002;
    if (g_Timer.current == id)
        return 0x80000010;
    if (c->flags & 2)
        UnlinkAlarm(c);
    c->handler = handler;
    if (handler == 0) {
        c->flags &= ~2;
    } else {
        c->compare = compare;
        c->flags |= 2;
        c->gp = GetGp();
        c->arg = arg;
        if (c->flags & 1)
            InsertAlarm(c);
    }
    SetNextComp(iGetTimerSystemTime());
    return 0;
}
#endif

int SetTimerHandler(int id, u_long compare, void *handler, void *arg)
{
    int intr;
    int ret;

    intr = DIntr();
    ret = iSetTimerHandler(id, compare, handler, arg);
    if (intr)
        EIntr();
    return ret;
}

void TimerBusClock2USec(u_long clock, u_int *sec, u_int *usec)
{
    u_int s;

    s = clock / 147456000;
    if (sec)
        *sec = s;
    if (usec)
        *usec = (clock - (u_long)s * 147456000) * 1000000 / 147456000;
}

u_long TimerUSec2BusClock(u_int sec, u_int usec)
{
    return (u_long)sec * 147456000 + (u_long)usec * 147456000 / 1000000;
}

#ifdef NONMATCHING
/* TimerBusClock2Freq: same code, but retail has two nops before div.s. */
float TimerBusClock2Freq(u_long clock)
{
    return 147456000.0f / clock;
}
#endif

#ifdef NONMATCHING
/* TimerFreq2BusClock: retail has two nops before div.s and calls after it. */
u_long TimerFreq2BusClock(float freq)
{
    return 147456000.0f / freq;
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written kernel-mode store (mfc0/mtc0, di, sync.p, mtc0 $30); no C form. */
void SetT2(unsigned int reg, unsigned int value)
{
}
#endif
