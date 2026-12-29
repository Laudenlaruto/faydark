/* main/sceSifInitRebootNotify: Sony SDK libkernl, handlers called around an IOP reboot.
 * Each handler runs with the $gp of the code that added it. */

typedef unsigned int u_int;
typedef unsigned int size_t;

typedef struct {
    void (*func)(int mode, void *data);
    void *data;
    void *gp;
    int pad;
} sceSifRebootNotifyData;

extern int DIntr(void);
extern int EIntr(void);
extern void *memset(void *d, int c, size_t n);

extern sceSifRebootNotifyData g_SysRebootBuf[32];
extern sceSifRebootNotifyData *g_pUserRebootBuf;
extern int g_iUserRebootSize;

/* The caller's global pointer: C has no word for the register. */
static inline void *GetGp(void)
{
    void *gp;

    asm volatile("move %0,$28" : "=r"(gp) : : "memory");
    return gp;
}

/* Sets the global pointer; returns the one before. */
static inline void *SetGp(void *gp)
{
    void *old;

    asm volatile("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

void sceSifInitRebootNotify(void)
{
    g_pUserRebootBuf = 0;
    g_iUserRebootSize = 0;
    memset(g_SysRebootBuf, 0, sizeof(g_SysRebootBuf));
}

sceSifRebootNotifyData *sceSifSetRebootNotifyBuffer(sceSifRebootNotifyData *buf, int size)
{
    int intr = DIntr();
    sceSifRebootNotifyData *old = g_pUserRebootBuf;

    g_pUserRebootBuf = buf;
    g_iUserRebootSize = size;
    memset(buf, 0, size * sizeof(*buf));
    if (intr)
        EIntr();
    return old;
}

int sceSifAddRebootNotifyHandler(int pos, void (*func)(int mode, void *data), void *data)
{
    sceSifRebootNotifyData *buf;
    u_int n;
    int intr;

    if (pos < 0) {
        pos &= 0x7fffffff;
        buf = g_SysRebootBuf;
        n = 32;
    } else {
        buf = g_pUserRebootBuf;
        n = g_iUserRebootSize;
    }
    if ((u_int)pos >= n)
        return -0x7fffff97;
    intr = DIntr();
    buf[pos].func = func;
    buf[pos].data = data;
    buf[pos].gp = GetGp();
    if (intr)
        EIntr();
    return 0;
}

int sceSifRemoveRebootNotifyHandler(int pos)
{
    sceSifRebootNotifyData *buf;
    u_int n;

    if (pos < 0) {
        pos &= 0x7fffffff;
        buf = g_SysRebootBuf;
        n = 32;
    } else {
        buf = g_pUserRebootBuf;
        n = g_iUserRebootSize;
    }
    if ((u_int)pos >= n)
        return -0x69;
    buf[pos].func = 0;
    return 0;
}

/* Calls the system's (sys != 0) or the user's handlers, each with its own global pointer. */
void sceSifExecNotifyHandler(int sys, int mode)
{
    sceSifRebootNotifyData *buf;
    int n;
    void *gp;
    int i;

    if (sys) {
        buf = g_SysRebootBuf;
        n = 32;
    } else {
        buf = g_pUserRebootBuf;
        n = g_iUserRebootSize;
    }
    gp = GetGp();
    for (i = 0; i < n; i++) {
        if (buf[i].func) {
            SetGp(buf[i].gp);
            buf[i].func(mode, buf[i].data);
        }
    }
    SetGp(gp);
}
