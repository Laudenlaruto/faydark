/* main/topThread: Sony SDK libkernl, thread-queue helpers. */

typedef struct {
    int pad0;
    unsigned int count;     /* 0x04 */
} TopArg;

extern TopArg topArg;
extern int topId;
extern int topSema;
extern int iSignalSema();

#ifdef NONMATCHING
// 18/32 aligned, size 0x80 vs 0x7c: retail keeps the byte index and the *2 in separate registers and stores the count after the sll.

int iRotateThreadReadyQueue(unsigned int id)
{
    int n, a2;
    char *p;

    if (id >= 0x80 || topId == 0)
        return -1;
    n = topArg.count & 0x1FF;
    a2 = n * 2;
    p = (char *)&topArg + a2;
    topArg.count = n + 1;
    p[8] = 1;
    p[9] = id;
    iSignalSema(topSema, p, a2, 1);
    return id;
}

extern int _iSuspendThread(unsigned int id);

// NONMATCHING 16/38 identical, 25 aligned (size 0x9c vs 0x98): the syscall prologue and the test chain match retail; the
// queue-append tail differs the same way as iRotateThreadReadyQueue (retail keeps n in v0 and a2 = n*2 separately, and
// reuses a3 for both the opcode byte and the fourth iSignalSema argument).
// Suspends thread `id`: the current thread id comes from an inline syscall (-0x2F); another thread is suspended directly,
// the current one is queued on the top-thread semaphore with the opcode 2.
int iSuspendThread(unsigned int id)
{
    int n, a2;
    char *p;
    unsigned int cur;
    int op;

    __asm__ volatile("addiu $3,$0,-0x2F\n\tsyscall 0\n\tmove %0,$2" : "=r"(cur) : : "$2", "$3");
    if (cur != id)
        return _iSuspendThread(id);
    if (cur >= 0x100 || topId == 0)
        return -1;
    {
        TopArg *t = &topArg;
        n = t->count & 0x1FF;
        a2 = n << 1;
        p = (char *)t + a2;
        t->count = n + 1;
    }
    op = 2;
    p[8] = op;
    p[9] = cur;
    iSignalSema(topSema, p, a2, op);
    return cur;
}

extern int _iWakeupThread(unsigned int id);

// NONMATCHING 24/37 identical, same size (0x94): same shape as iSuspendThread with opcode 0 and only three iSignalSema
// arguments (hence the unprototyped extern). Retail keeps the queue index n and the doubled offset a2 in separate registers
// (v0 / a2) with the topArg base in v1; ours folds them together. Wakes thread `id`; the current thread goes through the
// top-thread queue.
int iWakeupThread(unsigned int id)
{
    int n, a2;
    char *p;
    unsigned int cur;

    __asm__ volatile("addiu $3,$0,-0x2F\n\tsyscall 0\n\tmove %0,$2" : "=r"(cur) : : "$2", "$3");
    if (cur != id)
        return _iWakeupThread(id);
    if (cur >= 0x100 || topId == 0)
        return -1;
    n = topArg.count & 0x1FF;
    p = (char *)&topArg + (n << 1);
    topArg.count = n + 1;
    a2 = n << 1;
    p[8] = 0;
    p[9] = cur;
    iSignalSema(topSema, p, a2);
    return cur;
}
#endif

typedef struct {
    int count;
    int maxCount;
    int initCount;
    int waitThreads;
    int attr;
    const char *option;
} SemaParam;

extern int CreateSema(SemaParam *p);
extern int DeleteSema(int sema);
extern int WaitSema(int sema);
extern unsigned long TimerUSec2BusClock(int hi, int lo);
extern int SetTimerAlarm(unsigned long clock, unsigned long (*func)(int, unsigned long, unsigned long, void *), void *arg);
extern unsigned long _DelayThreadHandler(int id, unsigned long a, unsigned long b, void *arg);

#ifdef NONMATCHING
// FAKEMATCH: exact with `__asm__ volatile` on the mfc0 read (the Status register read must stay ahead of the s1 save); a
// plain `__asm__` gives 38/50 identical, 44 aligned because the read is scheduled first.
/* Sleeps `usec` microseconds: a one-shot semaphore signalled from a timer alarm (needs interrupts enabled, else 0x80008008). */
int DelayThread(int usec)
{
    SemaParam sp;
    int sema, ret;

    {
        unsigned int status;
        __asm__ volatile("mfc0 %0,$12" : "=r"(status));
        if ((status & 0x10000) == 0)
            return 0x80008008;
    }
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = "DelayThread";
    sema = CreateSema(&sp);
    if (sema < 0)
        return 0x80008003;
    ret = SetTimerAlarm(TimerUSec2BusClock(0, usec), _DelayThreadHandler, (void *)sema);
    if (ret < 0) {
        DeleteSema(sema);
        return ret;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return 0;
}
#endif

#ifdef NONMATCHING
// FAKEMATCH: exact, but the `sync; ei` tail is an inline-asm statement (the SDK's handwritten epilogue), which
// tools/fakematch.py flags as an asm string.
/* Timer alarm callback: signals the semaphore passed as the alarm argument (a3), re-enables interrupts and returns 0. */
unsigned long _DelayThreadHandler(int id, unsigned long a, unsigned long b, void *arg)
{
    iSignalSema(arg);
    __asm__("sync; ei");
    return 0;
}
#endif

struct TParam {
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int rest[6];
};
extern char D_004879F0[];
extern void topThread(TopArg *);
extern int GetThreadId(void);
extern int StartThread(int id, void *arg);
extern int ChangeThreadPriority(int id, int prio);
extern int CreateThread(struct TParam *p);

/* Creates the top-thread semaphore and thread once, starts it and drops the caller to priority 1; returns the thread id. */
int InitThread(void)
{
    static char stack[0x400];
    struct TParam tp;
    SemaParam sp;

    if (topId > 0)
        return -1;
    sp.initCount = 0;
    sp.maxCount = 0xFF;
    topSema = CreateSema(&sp);
    if (topSema < 0)
        return -1;
    tp.entry = topThread;
    tp.stack = stack;
    tp.stackSize = 0x400;
    tp.gpReg = D_004879F0;
    tp.initPriority = 0;
    topId = CreateThread(&tp);
    if (topId < 0) {
        DeleteSema(topSema);
        return -1;
    }
    topArg.pad0 = 0;
    topArg.count = 0;
    StartThread(topId, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

#ifdef NONMATCHING
extern int WaitSema(int sema);
extern int WakeupThread(int id);
extern int RotateThreadReadyQueue(int id);
extern int SuspendThread(int id);
extern int kprintf(const char *fmt, ...);

/* Top-priority service thread: pops queued requests (0 wakeup, 1 rotate, 2 suspend) and applies them to the thread id. */
void topThread(TopArg *a)
{
    unsigned char *ops = (unsigned char *)a + 8;
    unsigned char *ids = (unsigned char *)a + 9;

    for (;;) {
        int n;

        WaitSema(topSema);
        n = a->pad0 & 0x1FF;
        a->pad0 = n + 1;
        switch (ops[n * 2]) {
        case 0:
            WakeupThread(ids[n * 2]);
            break;
        case 1:
            RotateThreadReadyQueue(ids[n * 2]);
            break;
        case 2:
            SuspendThread(ids[n * 2]);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}
#endif
