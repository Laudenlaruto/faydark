/* main/topThread: Sony SDK libkernl, thread-queue helpers. */

/* the requests that interrupt handlers put to the top-priority thread */
typedef struct {
    unsigned char op;           /* 0 wake up, 1 rotate, 2 suspend */
    unsigned char id;
} TopRequest;

typedef struct {
    int read;                   /* 0x00 */
    int write;                  /* 0x04 */
    TopRequest queue[512];      /* 0x08 */
} TopArg;

extern TopArg topArg;
extern int topId;
extern int topSema;
extern int iSignalSema();

/* From an interrupt handler: puts a request for thread `id` into the queue. */
int iRotateThreadReadyQueue(unsigned int id)
{
    int n;

    if (id >= 0x80 || topId == 0)
        return -1;
    n = topArg.write & 0x1FF;
    topArg.write = n + 1;
    topArg.queue[n].op = 1;
    topArg.queue[n].id = id;
    iSignalSema(topSema);
    return id;
}
/* GetThreadId's system call, expanded (0x2D5F9C, 0x2D60B4: li v1,-47; syscall). */
static __inline__ int thisThread(void)
{
    int id;

    __asm__ volatile("addiu $3,$0,-0x2F\n\tsyscall 0\n\tmove %0,$2" : "=r"(id) : : "$2", "$3");
    return id;
}
extern int _iSuspendThread(unsigned int id);

/* The kernel suspends or wakes another thread at once; the thread that was interrupted has to wait for topThread. */
int iSuspendThread(unsigned int id)
{
    int n;

    if (thisThread() != id)
        return _iSuspendThread(id);
    if (id >= 0x100 || topId == 0)
        return -1;
    n = topArg.write & 0x1FF;
    topArg.write = n + 1;
    topArg.queue[n].op = 2;
    topArg.queue[n].id = id;
    iSignalSema(topSema);
    return id;
}
extern int _iWakeupThread(unsigned int id);

int iWakeupThread(unsigned int id)
{
    int n;

    if (thisThread() != id)
        return _iWakeupThread(id);
    if (id >= 0x100 || topId == 0)
        return -1;
    n = topArg.write & 0x1FF;
    topArg.write = n + 1;
    topArg.queue[n].op = 0;
    topArg.queue[n].id = id;
    iSignalSema(topSema);
    return id;
}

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

/* Timer alarm callback: signals the semaphore passed as the alarm argument (a3), re-enables interrupts and returns 0. */
unsigned long _DelayThreadHandler(int id, unsigned long a, unsigned long b, void *arg)
{
    iSignalSema(arg);
    __asm__ volatile("sync\n\tei");
    return 0;
}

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
    topArg.read = 0;
    topArg.write = 0;
    StartThread(topId, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

extern int WaitSema(int sema);
extern int WakeupThread(int id);
extern int RotateThreadReadyQueue(int id);
extern int SuspendThread(int id);
extern int kprintf(const char *fmt, ...);

/* Top-priority service thread: takes the requests out of the queue and does them. */
void topThread(TopArg *a)
{
    int n;

    for (;;) {
        WaitSema(topSema);
        n = a->read & 0x1FF;
        a->read = n + 1;
        switch (a->queue[n].op) {
        case 0:
            WakeupThread(a->queue[n].id);
            break;
        case 1:
            RotateThreadReadyQueue(a->queue[n].id);
            break;
        case 2:
            SuspendThread(a->queue[n].id);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}
