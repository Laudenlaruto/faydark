/* main/setup_2: Sony SDK libkernl, the boot-time kernel patch loader (the unit's InitAlarm). */

extern void FlushCache(int mode);
extern void setup_002DDD60(int a, int b);
extern void Copy_002DDD70(int dst, void *src, int size);
extern int GetEntryAddress_002DDDB8(int n);
extern int SysEntry_00445968[];
extern char srcfile[];
extern char eenull[];

void InitAlarm(void)
{
    unsigned int i;

    if (!(*(volatile int *)0x10001810 & 0x100)) {
        setup_002DDD60(SysEntry_00445968[0], SysEntry_00445968[1]);
        Copy_002DDD70(0x80076000, srcfile, 0x740);
        Copy_002DDD70(0x82000, eenull, 0x28);
        FlushCache(0);
        FlushCache(2);
        setup_002DDD60(SysEntry_00445968[2], SysEntry_00445968[3]);
        for (i = 2; i < 8; i++)
            setup_002DDD60(SysEntry_00445968[i * 2], GetEntryAddress_002DDDB8(SysEntry_00445968[i * 2]));
    }
}

int kCopy_002DDD80(unsigned int *dst, unsigned int *src, unsigned int size)
{
    unsigned int i;

    size >>= 2;
    for (i = 0; i < size; i++)
        *dst++ = *src++;
    return 0;
}

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x74); no C form. */
void setup(int a, int b)
{
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x5A); no C form. */
void Copy(int dst, void *src, int size)
{
}
#endif

#ifdef NONMATCHING
/* NONMATCHING: hand-written syscall stub (syscall 0x5B); no C form. */
int GetEntryAddress(int n) {
    return 0;
}
#endif
