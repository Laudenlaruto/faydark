/* srs/setD3_CHCR: Sony SDK libipu, DMA control and sync. */

typedef unsigned int u_int;

/* what sceIpuStopDMA saves and sceIpuRestartDMA puts back */
typedef struct {
    u_int d4madr;               /* 0x00 */
    u_int d4tadr;               /* 0x04 */
    u_int d4qwc;                /* 0x08 */
    u_int d4chcr;               /* 0x0C */
    u_int d3madr;               /* 0x10 */
    u_int d3qwc;                /* 0x14 */
    u_int d3chcr;               /* 0x18 */
    u_int ipubp;                /* 0x1C */
    u_int ipuctrl;              /* 0x20 */
} sceIpuDmaEnv;

extern int DIntr(void);
extern int EIntr(void);

#define REG(a) (*(volatile u_int *)(a))
#define D3_CHCR 0x1000B000
#define D3_MADR 0x1000B010
#define D3_QWC 0x1000B020
#define D4_CHCR 0x1000B400
#define D4_MADR 0x1000B410
#define D4_QWC 0x1000B420
#define D4_TADR 0x1000B430
#define D_ENABLER 0x1000F520
#define D_ENABLEW 0x1000F590
#define IPU_CMD 0x10002000
#define IPU_CTRL 0x10002010
#define IPU_BP 0x10002020

#define setD4_CHCR setD4_CHCR_01347EB8    /* a static of the same name is in both units */

#define IPU_WAIT() while (*(volatile int *)IPU_CTRL < 0)

static void setD3_CHCR(u_int val)
{
    int intr = DIntr();

    REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
    REG(D3_CHCR) = val;
    REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
    if (intr)
        EIntr();
}

static void setD4_CHCR(u_int val)
{
    int intr = DIntr();

    REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
    REG(D4_CHCR) = val;
    REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
    if (intr)
        EIntr();
}

void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    setD4_CHCR(1);
    env->d4madr = REG(D4_MADR);
    env->d4tadr = REG(D4_TADR);
    env->d4qwc = REG(D4_QWC);
    env->d4chcr = REG(D4_CHCR);
    while (REG(IPU_CTRL) & 0xf0)
        ;
    setD3_CHCR(0);
    env->d3madr = REG(D3_MADR);
    env->d3qwc = REG(D3_QWC);
    env->d3chcr = REG(D3_CHCR);
    env->ipubp = REG(IPU_BP);
    env->ipuctrl = REG(IPU_CTRL);
}

void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    u_int bp = env->ipubp;
    u_int cmd = bp & 0x7f;
    u_int n = ((bp >> 16) & 3) + ((bp >> 8) & 0xf);
    u_int madr = env->d4madr - n * 16;
    u_int qwc = env->d4qwc + n;

    if (env->d3madr && env->d3qwc) {
        REG(D3_MADR) = env->d3madr;
        REG(D3_QWC) = env->d3qwc;
        setD3_CHCR(env->d3chcr | 0x100);
    }
    IPU_WAIT();
    REG(IPU_CMD) = cmd;
    IPU_WAIT();
    if (madr && qwc) {
        REG(D4_MADR) = madr;
        REG(D4_TADR) = env->d4tadr;
        REG(D4_QWC) = qwc;
        setD4_CHCR(env->d4chcr | 0x100);
    }
}

int sceIpuSync(int mode, unsigned short timeout)
{
    int r = 0;

    switch (mode) {
    case 0:
        IPU_WAIT();
        r = 0;
        break;
    case 1:
        r = REG(IPU_CTRL) >> 31;
        break;
    }
    return r;
}
