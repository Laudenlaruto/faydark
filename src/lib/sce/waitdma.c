/* main/WaitDma: Sony SDK libdma, the EE DMA controller. */

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;

/* D_STADR, written plainly: sceDmaPutStallAddr matches without volatile */
#define D_STADR (*(u_int *)0x1000E060)

/* FAKEMATCH: these match (exact bytes) with the DMA controller's registers read and written as
   `volatile` (Sony's eeregs.h DGET_/DPUT_ macros: retail keeps every access, even the dead reads at the top
   of sceDmaPutEnv, and re-reads CHCR/MADR in the wait loops). tools/fakematch.py rejects volatile, so they
   stay drafts here. */
#ifdef NONMATCHING
#define DMAREG(a)   (*(volatile u_int *)(a))
#define D_CTRL      DMAREG(0x1000E000)
#define D_STAT      DMAREG(0x1000E010)
#define D_PCR       DMAREG(0x1000E020)
#define D_SQWC      DMAREG(0x1000E030)
#define D_RBSR      DMAREG(0x1000E040)
#define D_RBOR      DMAREG(0x1000E050)
#define D_ENABLER   DMAREG(0x1000F520)
#define D_ENABLEW   DMAREG(0x1000F590)
#endif

/* D_CHCR */
typedef struct {
    unsigned DIR : 1;
    unsigned p0 : 1;
    unsigned MOD : 2;
    unsigned ASP : 2;
    unsigned TTE : 1;
    unsigned TIE : 1;
    unsigned STR : 1;
    unsigned p1 : 7;
    unsigned TAG : 16;
} tD_CHCR;

/* a channel's registers, each in a quadword of its own */
typedef struct {
    tD_CHCR chcr;   u_int p0[3];    /* 0x00 */
    void *madr;     u_int p1[3];    /* 0x10 */
    u_int qwc;      u_int p2[3];    /* 0x20 */
    void *tadr;     u_int p3[3];    /* 0x30 */
    void *as0;      u_int p4[3];    /* 0x40 */
    void *as1;      u_int p5[3];    /* 0x50 */
    u_int p6[8];                    /* 0x60 */
    void *sadr;     u_int p8[3];    /* 0x80 */
} sceDmaChan;

typedef struct {
    u_char sts, std, mfd, rcycle;   /* 0x00 */
    u_short express, notify;        /* 0x04: D_PCR */
    u_short sqwc, tqwc;             /* 0x08: D_SQWC */
    void *rbadr;                    /* 0x0C: D_RBOR */
    u_int rbmsk;                    /* 0x10: D_RBSR */
} sceDmaEnv;

extern int scePrintf(const char *fmt, ...);
extern int DIntr(void);
extern int EIntr(void);
u_int sceDmaPause(sceDmaChan *d);
int sceDmaPutEnv(sceDmaEnv *env);
/* static in retail; drafts below (they need volatile) */
void WaitDma(sceDmaChan *d);
void WatchDma(sceDmaChan *d, u_int addr, int count);

sceDmaChan *dch[10] = {
    (sceDmaChan *)0x10008000, (sceDmaChan *)0x10009000, (sceDmaChan *)0x1000A000, (sceDmaChan *)0x1000B000,
    (sceDmaChan *)0x1000B400, (sceDmaChan *)0x1000C000, (sceDmaChan *)0x1000C400, (sceDmaChan *)0x1000C800,
    (sceDmaChan *)0x1000D000, (sceDmaChan *)0x1000D400,
};
/* the channels sceDmaReset clears */
static const int isclr[10] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
/* sceDmaEnv's channel numbers as D_CTRL field values */
static const u_char ststbl[10] = { 0, 0, 0, 3, 0, 1, 0, 0, 2, 0 };
static const u_char stdtbl[10] = { 0, 1, 2, 0, 0, 0, 3, 0, 0, 0 };
static const u_char mfdtbl[10] = { 0, 2, 3, 0, 0, 0, 0, 0, 0, 0 };
sceDmaEnv sceDmaCurrentEnv;

#ifdef NONMATCHING
void WaitDma(sceDmaChan *d)
{
    int n = 0x1000000;

    while (*(volatile u_int *)&d->chcr & 0x100) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

void WatchDma(sceDmaChan *d, u_int addr, int count)
{
    int n = count ? count : 0x1000000;

    while (*(volatile u_int *)&d->madr < addr) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}
#endif

/* a scratchpad address (0x7xxxxxxx) as the DMA controller wants it: bit 31 set */
static u_int CheckAddress(u_int addr)
{
    if (addr >> 28 == 7) {
        addr &= 0x0fffffff;
        addr |= 0x80000000;
    }
    return addr;
}

static void memclr(void *p, int n)
{
    u_char *q = p;

    while (n--)
        *q++ = 0;
}

sceDmaChan *sceDmaGetChan(int ch)
{
    if ((u_int)ch < 10)
        return dch[ch];
    return 0;
}

#ifdef NONMATCHING
int sceDmaReset(int mode)
{
    sceDmaEnv env;
    int old = D_CTRL & 1;
    int i;

    for (i = 0; i < 10; i++) {
        if (isclr[i]) {
            sceDmaChan *d = dch[i];
            *(u_int *)&d->chcr = 0;
            d->tadr = 0;
            d->madr = 0;
            d->as1 = 0;
            d->as0 = 0;
            d->sadr = 0;
        }
    }
    D_STAT = 0xff1f;
    D_STAT = D_STAT & 0xff1f0000;
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1)
        D_CTRL = D_CTRL | 1;
    return old;
}

int sceDmaPutEnv(sceDmaEnv *env)
{
    u_int ctrl = D_CTRL;
    u_int pcr = D_PCR;
    u_int sqwc = D_SQWC;
    u_int rbor = D_RBOR;
    u_int rbsr = D_RBSR;

    if (env->sts >= 10)
        return -1;
    if (env->std >= 10)
        return -2;
    if (env->mfd >= 10)
        return -3;
    if (env->rcycle >= 7)
        return -4;
    ctrl = (ctrl & ~0x30) | (ststbl[env->sts] << 4);
    ctrl = (ctrl & ~0xc0) | (stdtbl[env->std] << 6);
    ctrl = (ctrl & ~0xc) | (mfdtbl[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (u_int)env->rbadr;
    rbsr = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = rbor;
    D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}
#endif

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

u_int sceDmaPutStallAddr(u_int addr)
{
    u_int old = D_STADR;
    D_STADR = addr;
    return old;
}

void sceDmaSend(sceDmaChan *d, void *tag)
{
    void *t = (void *)CheckAddress((u_int)tag);

    WaitDma(d);
    if (d->tadr != (void *)-1)
        d->tadr = t;
    d->qwc = 0;
    d->chcr.MOD = 1;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaSendN(sceDmaChan *d, void *addr, int size)
{
    void *a = (void *)CheckAddress((u_int)addr);

    WaitDma(d);
    if (d->madr != (void *)-1)
        d->madr = a;
    d->qwc = size;
    d->chcr.MOD = 0;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaSendI(sceDmaChan *d, void *addr, int size)
{
    void *a = (void *)CheckAddress((u_int)addr);

    WaitDma(d);
    if (d->madr != (void *)-1)
        d->madr = a;
    d->qwc = size;
    d->chcr.MOD = 2;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

void sceDmaRecv(sceDmaChan *d)
{
    WaitDma(d);
    d->qwc = 0;
    d->chcr.MOD = 1;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

void sceDmaRecvN(sceDmaChan *d, void *addr, int size)
{
    void *a = (void *)CheckAddress((u_int)addr);

    WaitDma(d);
    if (d->madr != (void *)-1)
        d->madr = a;
    d->qwc = size;
    d->chcr.MOD = 0;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

void sceDmaRecvI(sceDmaChan *d, void *addr, int size)
{
    void *a = (void *)CheckAddress((u_int)addr);

    WaitDma(d);
    if (d->madr != (void *)-1)
        d->madr = a;
    d->qwc = size;
    d->chcr.MOD = 2;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

int sceDmaSync(sceDmaChan *d, int mode, int timeout)
{
    if (mode == 1)
        return d->chcr.STR;
    WaitDma(d);
    return 0;
}

int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int count)
{
    if (mode == 1)
        return (u_int)d->madr < (u_int)addr;
    WatchDma(d, (u_int)addr, count);
    return 0;
}

#ifdef NONMATCHING
/* stops a channel (clears STR with the DMA controller held); returns its old CHCR */
u_int sceDmaPause(sceDmaChan *d)
{
    int intr = DIntr();
    u_int enabler = D_ENABLER;
    u_int ctrl;
    u_int chcr;

    if (!(enabler & 0x10000))
        D_ENABLEW = enabler | 0x10000;
    ctrl = D_CTRL;
    chcr = *(volatile u_int *)&d->chcr;
    *(volatile u_int *)&d->chcr = chcr & ~0x100;
    D_ENABLEW = enabler;
    if (intr)
        EIntr();
    return chcr;
}
#endif

/* writes a channel's CHCR and returns its old STR (running) bit */
u_int sceDmaRestart(sceDmaChan *d, u_int chcr)
{
    u_int old = *(u_int *)&d->chcr;
    *(u_int *)&d->chcr = chcr;
    return (old >> 8) & 1;
}
