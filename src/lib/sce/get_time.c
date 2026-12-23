/* main/get_time: the timer 0 overflow handler; the unit's other functions are in src/main/get_time.cpp. */

extern unsigned long rollover_counter;

#ifdef NONMATCHING
/* NONMATCHING: ends with `sync; ei` (inline asm in the original). */
int counter_overflow_handler(void) {
    rollover_counter++;
    *(volatile unsigned int *)0x10000010 = *(volatile unsigned int *)0x10000010;
    return 0;
}
#endif
