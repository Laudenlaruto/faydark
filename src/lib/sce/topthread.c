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
extern int iSignalSema(int sema, void *a1, int a2, int a3);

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
#endif
