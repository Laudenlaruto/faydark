/* srs/setD4_CHCR: Sony SDK libipu, sceIpuInit. */

typedef unsigned int u_int;
typedef unsigned int u_long128 __attribute__((mode(TI)));

extern int DIntr(void);
extern int EIntr(void);

extern u_long128 iqval[5];      /* intra matrix, then the flat non-intra row */
extern u_long128 vqval[2];      /* VQ colour table */

#define REG(a) (*(volatile u_int *)(a))
#define D4_CHCR 0x1000B400
#define D_ENABLER 0x1000F520
#define D_ENABLEW 0x1000F590
#define IPU_CMD 0x10002000
#define IPU_CTRL 0x10002010
#define IPU_IN_FIFO 0x10007010

#define setD4_CHCR setD4_CHCR_013481D0    /* a static of the same name is in both units */

#define IPU_WAIT() while (*(volatile int *)IPU_CTRL < 0)
#define FIFO(v) (*(volatile u_long128 *)IPU_IN_FIFO = (v))

static void setD4_CHCR(u_int val)
{
    int intr = DIntr();

    REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
    REG(D4_CHCR) = val;
    REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
    if (intr)
        EIntr();
}

#ifdef NONMATCHING
/* 103 of 110 aligned: retail reads iqval[4] again before each of its four FIFO stores; written as four
 * statements, a loop or through a cast, the compiler loads it once. */
void sceIpuInit(void)
{
    setD4_CHCR(1);
    REG(IPU_CTRL) = 0x40000000;
    IPU_WAIT();
    REG(IPU_CMD) = 0;
    IPU_WAIT();
    FIFO(iqval[0]);
    FIFO(iqval[1]);
    FIFO(iqval[2]);
    FIFO(iqval[3]);
    FIFO(iqval[4]);
    FIFO(iqval[4]);
    FIFO(iqval[4]);
    FIFO(iqval[4]);
    REG(IPU_CMD) = 0x50000000;
    IPU_WAIT();
    REG(IPU_CMD) = 0x58000000;
    IPU_WAIT();
    FIFO(vqval[0]);
    FIFO(vqval[1]);
    REG(IPU_CMD) = 0x60000000;
    IPU_WAIT();
    REG(IPU_CMD) = 0x90000000;
    IPU_WAIT();
    REG(IPU_CTRL) = 0x40000000;
    IPU_WAIT();
    REG(IPU_CMD) = 0;
    IPU_WAIT();
}
#endif
