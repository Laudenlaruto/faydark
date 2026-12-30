/* main/SetT2: Sony SDK libkernl, timer counters. */

typedef unsigned int u_int;
typedef unsigned long u_long;

typedef struct Counter {
    struct Counter *next;       /* 0x00: free list, or the queue ordered by deadline */
    struct Counter *prev;       /* 0x04 */
    volatile int id;                     /* 0x08: low bits of its id, 0 while free */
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
    volatile u_long rollover;   /* 0x00: overflows of the hardware counter */
    int handlerId;              /* 0x08: of cbTimerHandler, negative while not initialised */
    volatile int serial;                 /* 0x0C: counters allocated so far */
    volatile int used;                   /* 0x10 */
    Counter *free;              /* 0x14 */
    Counter *queue;             /* 0x18 */
    volatile int current;                /* 0x1C: id of the counter whose handler runs */
} Timer;

#define T2_COUNT (*(volatile u_int *)0x10001000)
#define T2_MODE (*(volatile u_int *)0x10001010)

#define COUNTER_ID(c) (((u_int)(c) << 4) | (c)->id)
#define COUNTER_OF(id) ((Counter *)(((u_int)(id) >> 10) << 6))

/* shared with the interrupt handler (cbTimerHandler): the fields it changes or tests are volatile, as retail's reads show */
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

int cbTimerHandler(int cause, void *arg, void *addr);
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

void SetNextComp(u_long now)
{
    Counter *c = g_Timer.queue;
    u_long next;
    u_long t;
    u_int mode;
    int prescale;

    if (g_Timer.current < 0) {
        mode = T2_MODE;
        if (c == 0) {
            SetT2_COMP(0);
            SetT2_MODE(mode & ~0x800);
        } else {
        next = c->compare + c->base - c->count;
        for (c = c->next; c; c = c->next) {
            t = c->compare + c->base - c->count;
            if (t < next + 0x7333)
                next = t;
            else
                break;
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
    }
}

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

/* The time on the bus clock; takes note of an overflow of the hardware counter. */
static inline u_long read_time(void)
{
    u_int count = T2_COUNT;
    u_int mode = T2_MODE;

    if (mode & 0x800) {
        g_Timer.rollover++;
        SetT2_MODE(mode & ~0x400);
        count = T2_COUNT;
    }
    return ((g_Timer.rollover << 16) | count) << ((mode & 3) * 4);
}

/* The interrupt handler of timer 2: calls the handlers that are due, each with its own global pointer. */
int cbTimerHandler(int cause, void *arg, void *addr)
{
    Counter *c;
    Counter *next;
    u_long now;
    u_long count;
    u_long deadline;
    u_long ret;

    if (T2_MODE & 0x400) {
        for (c = g_Timer.queue; c != 0; c = next) {
            deadline = c->compare + c->base - c->count;
            now = read_time();
            if (now < deadline)
                break;
            next = UnlinkAlarm(c);
            count = now + c->count - c->base;
            g_Timer.current = COUNTER_ID(c);
            asm volatile("lw $28,%0" : : "m"(c->gp) : "memory");
            ret = c->handler(COUNTER_ID(c), c->compare, count, c->arg, addr);
            if (ret == 0) {
                c->flags &= ~2;
            } else if (ret == (u_long)-1) {
                c->next = g_Timer.free;
                g_Timer.free = c;
                c->flags = 0;
                c->id = 0;
            } else {
                if (ret < 0x3999)
                    ret = 0x3999;
                c->compare += ret;
                InsertAlarm(c);
            }
        }
    }
    g_Timer.current = -1;
    SetNextComp(read_time());
    read_time();
    asm volatile("sync");
    asm volatile("ei");
    return 0;
}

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
        ret += now - c->base;
        c->base = now;
        c->count = count;
    } else {
        c->count = count;
    }
    if (intr)
        EIntr();
    return ret;
}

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
        asm volatile("sw $28,%0" : "=m"(c->gp) : : "memory");
        c->arg = arg;
        if (c->flags & 1)
            InsertAlarm(c);
    }
    SetNextComp(iGetTimerSystemTime());
    return 0;
}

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

float TimerBusClock2Freq(u_long clock)
{
    return 147456000.0f / clock;
}

u_long TimerFreq2BusClock(float freq)
{
    return 147456000.0f / freq;
}

/* The processor's own instructions are asm statements: C has no word for them. */
static inline u_int get_status(void)
{
    u_int status;

    asm volatile("mfc0 %0,$12" : "=r"(status));
    return status;
}

static inline void set_status(u_int status)
{
    asm volatile("mtc0 %0,$12" : : "r"(status));
}

static inline void sync_p(void)
{
    asm volatile("sync.p");
}

/* Switches interrupts off and reads the status register: one insert of three instructions. Retail pads the loop round it
   to eight instructions with three nops, and the compiler counts an asm statement as one instruction. */
static inline u_int disable_interrupts(void)
{
    u_int status;

    asm volatile("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(status));
    return status;
}

/* Writes a register of timer 2 at its kernel address: interrupts off, then the error level (ERL) on and the exception level
   (EXL) off for the store, and back to the caller by eret through ErrorEPC ($30). The eret must not go into the delay slot
   of the jr behind it; retail's is empty. */
void SetT2(u_int reg, u_int value)
{
    u_int on = get_status();
    u_int status;

    on &= 0x10000;
    if (on) {
        while (disable_interrupts() & 0x10000)
            ;
    }
    status = get_status();
    sync_p();
    status = ((status | 6) ^ 2) | on;
    set_status(status);
    sync_p();
    *(volatile u_int *)reg = value;
    asm volatile("mtc0 $31,$30");
    sync_p();
    asm volatile(".set noreorder\n\teret\n\t.set reorder");
}
