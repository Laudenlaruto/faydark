/* main/DIntr: Sony SDK libkernl, interrupt enable and disable. The processor's own instructions are asm statements:
   C has no word for them. */

static inline unsigned int get_status(void)
{
    unsigned int status;

    asm volatile("mfc0 %0,$12" : "=r"(status));
    return status;
}

/* Switches interrupts off and reads the status register: one insert of three instructions. Retail pads the loop round it
   to eight instructions with two nops, and the compiler counts an asm statement as one instruction. */
static inline unsigned int disable_interrupts(void)
{
    unsigned int status;

    asm volatile("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(status));
    return status;
}

/* Switches interrupts off; returns whether they were on. */
int DIntr(void)
{
    unsigned int on = get_status();

    on &= 0x10000;
    if (on) {
        while (disable_interrupts() & 0x10000)
            ;
    }
    return on != 0;
}

/* Switches interrupts on; returns whether they already were. */
int EIntr(void)
{
    unsigned int on = get_status() & 0x10000;

    asm volatile("ei");
    return on != 0;
}
