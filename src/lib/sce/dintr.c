/* main/DIntr: Sony SDK libkernl, interrupt enable and disable. The processor's own instructions are asm statements:
   C has no word for them. */

static inline unsigned int get_status(void)
{
    unsigned int status;

    asm volatile("mfc0 %0,$12" : "=r"(status));
    return status;
}

#ifdef NONMATCHING
/* Not matching: retail loads the constant 0x10000 again in each round of the loop. */
/* Switches interrupts off; returns whether they were on. */
int DIntr(void)
{
    unsigned int on = get_status() & 0x10000;
    int was_on = on != 0;

    if (on) {
        do {
            asm volatile("di");
            asm volatile("sync.p");
        } while (get_status() & 0x10000);
    }
    return was_on;
}
#endif

/* Switches interrupts on; returns whether they already were. */
int EIntr(void)
{
    unsigned int on = get_status() & 0x10000;

    asm volatile("ei");
    return on != 0;
}
