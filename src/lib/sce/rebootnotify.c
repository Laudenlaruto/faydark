/* main/sceSifInitRebootNotify: Sony SDK libkernl, handlers called around an IOP reboot.
 * sceSifAddRebootNotifyHandler and sceSifExecNotifyHandler read or switch $gp: they stay asm. */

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
