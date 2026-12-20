/* main/topThread: Sony SDK libkernl, thread-queue helpers. */

#ifdef NONMATCHING
// 18/32 aligned, size 0x80 vs 0x7c: retail keeps the byte index and the *2 in separate registers and stores the count after the sll.
typedef struct {
    int pad0;
    unsigned int count;     /* 0x04 */
} TopArg;

extern TopArg topArg;
extern int topId;
extern int topSema;
extern int iSignalSema();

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
