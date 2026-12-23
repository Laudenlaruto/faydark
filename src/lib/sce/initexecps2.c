/* main/setup: Sony SDK libkernl, the ExecPS2 kernel patch (PatchIsNeeded, InitExecPS2). */

extern void FlushCache(int mode);
extern void GetOsdConfigParam(unsigned int *param);
extern void SetOsdConfigParam(unsigned int *param);
extern void setup_002DD940(int a, int b);
extern void Copy_002DD950(int dst, void *src, int size);
extern int GetEntryAddress_002DD998(int n);
extern int SysExecPS2Entry[];
extern char osdsrc[];

static int PatchIsNeeded(void)
{
    unsigned int old;
    unsigned int test;

    GetOsdConfigParam(&old);
    test = (old & 0xFFFF1FFF) | 0x2000;
    SetOsdConfigParam(&test);
    GetOsdConfigParam(&test);
    SetOsdConfigParam(&old);
    return ((test >> 13) & 7) == 0;
}

void InitExecPS2(void)
{
    unsigned int i;

    if (PatchIsNeeded()) {
        setup_002DD940(SysExecPS2Entry[0], SysExecPS2Entry[1]);
        Copy_002DD950(0x80074000, osdsrc, 0x7A8);
        FlushCache(0);
        FlushCache(2);
        setup_002DD940(SysExecPS2Entry[2], SysExecPS2Entry[3]);
        for (i = 2; i < 3; i++)
            setup_002DD940(SysExecPS2Entry[i * 2], GetEntryAddress_002DD998(SysExecPS2Entry[i * 2]));
    }
}

int kCopy_002DD960(unsigned int *dst, unsigned int *src, unsigned int size)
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
