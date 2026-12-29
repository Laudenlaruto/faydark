/* main/VSync: Sony SDK libkernl, waiting for the vertical blank. */

#define I_STAT (*(volatile unsigned int *)0x1000F000)

static inline void sync(void) { asm volatile("sync"); }

extern int DIntr(void);
extern int EIntr(void);
extern void SetVSyncFlag(volatile int *flag, volatile unsigned long *csr);

void VSync(void)
{
    int on;

    on = DIntr();
    I_STAT = 4;
    sync();
    if (on)
        EIntr();
    while (!(I_STAT & 4))
        ;
    on = DIntr();
    I_STAT = 4;
    sync();
    if (on)
        EIntr();
}

unsigned long VSync2(void)
{
    int on;
    volatile int flag;              /* both are written by the kernel's vertical blank interrupt */
    volatile unsigned long csr;

    flag = 0;
    SetVSyncFlag(&flag, &csr);
    on = DIntr();
    I_STAT = 4;
    sync();
    if (on)
        EIntr();
    while (!(I_STAT & 4) && !flag)
        ;
    on = DIntr();
    I_STAT = 4;
    sync();
    if (on)
        EIntr();
    return csr;
}
