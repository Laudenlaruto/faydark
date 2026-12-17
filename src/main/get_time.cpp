// Unit main/get_time.
extern unsigned long long rollover_counter[];  // 0x447F50

extern "C" int AddIntcHandler(int cause, int (*handler)(int), int next);
extern "C" int EnableIntc(int cause);
extern "C" int counter_overflow_handler(int cause);
extern int timer_handle[];  // 0x447F58

// Hooks the timer 0 overflow interrupt (INTC 9) and starts the counter.
extern "C" int init_ee_timer()
{
    timer_handle[0] = AddIntcHandler(9, counter_overflow_handler, 0);
    *(volatile unsigned int *)0x10000000 = 0;
    *(volatile unsigned int *)0x10000010 = 0x282;
    return EnableIntc(9);
}

// The system clock in timer units: the rollover count above the timer's 16 bits, scaled down by 0x240.
extern "C" unsigned long long get_time()
{
    return ((rollover_counter[0] << 16) | (*(volatile unsigned int *)0x10000000 & 0xFFFF)) / 0x240;
}

#ifdef NONMATCHING
// Draft, 5/13 aligned, same size (0x34): retail keeps the rollover address in a0 and the timer register in a1 and does the
// ld/daddiu/sd before the lw/sw; ours takes v1/a0 and loads the flags first. (sync and ei are inline asm.)
// Timer 0 overflow: counts a rollover and acknowledges the interrupt (writes the compare flags back), then re-enables.
extern "C" int counter_overflow_handler(int)
{
    unsigned long long *c = rollover_counter;
    volatile unsigned int *flags = (volatile unsigned int *)0x10000010;
    *c += 1;
    unsigned int f = *flags;
    *flags = f;
    __asm__("sync; ei");
    return 0;
}
#endif
