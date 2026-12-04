// Unit main/get_time.
extern unsigned long long rollover_counter[];  // 0x447F50

// The system clock in timer units: the rollover count above the timer's 16 bits, scaled down by 0x240.
extern "C" unsigned long long get_time()
{
    return ((rollover_counter[0] << 16) | (*(volatile unsigned int *)0x10000000 & 0xFFFF)) / 0x240;
}
