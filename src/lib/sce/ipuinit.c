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
#endif

// Matched by the permuter farm (73 changed lines from the draft).
void sceIpuInit(void) {
    u_long128 * new_var;
    setD4_CHCR_013481D0(1);
    * ((volatile u_int *) 0x10002010) = 0x40000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_int *) 0x10002000) = 0;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    new_var = (volatile u_long128 *) 0x10007010;
    * new_var = iqval[0];
    * ((volatile u_long128 *) 0x10007010) = iqval[1];
    * new_var = iqval[2];
    * ((volatile u_long128 *) 0x10007010) = iqval[3];
    * ((volatile u_long128 *) 0x10007010) = iqval[4];
    * new_var = iqval[4];
    * new_var = iqval[4];
    * ((volatile u_long128 *) 0x10007010) = iqval[4];
    * ((volatile u_int *) 0x10002000) = 0x50000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_int *) 0x10002000) = 0x58000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_long128 *) 0x10007010) = vqval[0];
    new_var = & vqval[1];
    * ((volatile u_long128 *) 0x10007010) = * new_var;
    * ((volatile u_int *) 0x10002000) = 0x60000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_int *) 0x10002000) = 0x90000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_int *) 0x10002010) = 0x40000000;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
    * ((volatile u_int *) 0x10002000) = 0;
    while ((* ((volatile int *) 0x10002010)) < 0) {
        ;
    }
}
