/* main/SetTLBHandler: Sony SDK (libkernel) TLB setup and exception handler registration. */

typedef struct {
    unsigned int num;
    unsigned int handler;
} SysEntry;

extern SysEntry SysEntry_00445D50[8];
extern char tlbsrc[];
extern void *_kTLBRefillHandler;
extern void *_kDebugHandler[];
extern char *_kExecArg;

extern void _kTLBException(void);
extern void _kDebugException(void);
extern void SetVTLBRefillHandler(int cause, void (*handler)(void));
extern void SetVCommonHandler(int cause, void (*handler)(void));
extern void setup_002DFBD0(unsigned int num, unsigned int handler);
extern int Copy_002DFB78(void *dst, const void *src, int size);
extern unsigned int GetEntryAddress_002DFBC0(unsigned int num);
extern void FlushCache(int mode);
extern int GetMemorySize(void);
extern int InitTLB32MB(void);
extern int _InitTLB(void);
extern int _SetTLBEntry(unsigned int index, unsigned int a, unsigned int b, unsigned int c, unsigned int d);

void *SetTLBHandler(void *handler)
{
    _kTLBRefillHandler = handler;
    SetVTLBRefillHandler(1, _kTLBException);
    SetVTLBRefillHandler(2, _kTLBException);
    SetVTLBRefillHandler(3, _kTLBException);
    return handler;
}

void *SetDebugHandler(int cause, void *handler)
{
    void *old;

    if ((unsigned int)(cause - 1) >= 13)
        return (void *)0xFFFFFFFF;
    old = _kDebugHandler[cause];
    _kDebugHandler[cause] = handler;
    if ((unsigned int)(cause - 1) < 3)
        SetVTLBRefillHandler(cause, _kDebugException);
    else
        SetVCommonHandler(cause, _kDebugException);
    return old;
}

int kCopy_002DFB88(unsigned int *dst, const unsigned int *src, unsigned int size)
{
    unsigned int i;

    size >>= 2;
    for (i = 0; i < size; i++)
        *dst++ = *src++;
    return 0;
}

void InitTLBFunctions(void)
{
    unsigned int i;

    setup_002DFBD0(SysEntry_00445D50[0].num, SysEntry_00445D50[0].handler);
    Copy_002DFB78((void *)0x80075000, tlbsrc, 0x330);
    FlushCache(0);
    FlushCache(2);
    setup_002DFBD0(SysEntry_00445D50[1].num, SysEntry_00445D50[1].handler);
    setup_002DFBD0(SysEntry_00445D50[2].num, SysEntry_00445D50[2].handler);
    for (i = 3; i < 8; i++)
        setup_002DFBD0(SysEntry_00445D50[i].num, GetEntryAddress_002DFBC0(SysEntry_00445D50[i].num));
    _kExecArg = (char *)GetEntryAddress_002DFBC0(3);
}

int SetTLBEntry(unsigned int index, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    if (index < 13 || index >= 48)
        return -1;
    return _SetTLBEntry(index, a, b, c, d);
}

int InitTLB(void)
{
    if (GetMemorySize() == 0x2000000)
        return InitTLB32MB();
    return _InitTLB();
}

/* Sets up the 48 entries of the TLB: the kernel's (which stay), the default ones, the extended ones, and the rest as unused.
   The counter stands in $25 by name, as in the original: it lives in $t9 across the calls of _SetTLBEntry (0x2DFE38 to 0x2DFE5C), a system
   call that keeps it, and the prologue does not save it; the compiler never chooses such a register for a value that lives across calls.
   The function returns $t9 after `sll t9,t9,13` (0x2DFF4C) has overwritten the counter, a mistake that only a named register allows. */
typedef struct {
    unsigned int mask, hi, lo0, lo1;
} TLBEntry;

typedef struct {
    int kernel;                 /* 0x00: entries of each table */
    int def;                    /* 0x04 */
    int extended;               /* 0x08 */
    int wired;                  /* 0x0C: entries that stay */
    TLBEntry *kernelTable;      /* 0x10 */
    TLBEntry *defTable;         /* 0x14 */
    TLBEntry *extendedTable;    /* 0x18 */
} TLBInfoData;

extern TLBInfoData TLBInfo;
extern const char D_0047B928[], D_0047B960[], D_0047B978[], D_0047B990[];
extern int kprintf(const char *fmt, ...);
extern void Exit(int status);

int InitTLB32MB(void)
{
    register int i asm("$25");
    TLBEntry *e;
    int j;
    int n;

    kprintf(D_0047B928, TLBInfo.kernel - 1, TLBInfo.kernel, TLBInfo.kernel + TLBInfo.def - 1, TLBInfo.kernel + TLBInfo.def,
            TLBInfo.kernel + TLBInfo.def + TLBInfo.extended - 1);
    asm volatile("mtc0 $0,$6\n\tsync.p");      /* the register `wired`: the entries below it are never replaced */
    n = TLBInfo.kernel;
    i = 0;
    if (n > 48) {
        kprintf(D_0047B960);
        Exit(1);
    }
    for (e = TLBInfo.kernelTable; i < n; i++, e++)
        _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
    n = i + TLBInfo.def;
    if (n > 48) {
        kprintf(D_0047B978);
        Exit(1);
    }
    for (e = TLBInfo.defTable; i < n; i++, e++)
        _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
    TLBInfo.wired = i;
    asm volatile("mtc0 %0,$6\n\tsync.p" : : "r"(i));
    if (TLBInfo.extended > 0) {
        n = i + TLBInfo.extended;
        if (n > 48) {
            kprintf(D_0047B990);
            Exit(1);
        }
        for (e = TLBInfo.extendedTable; i < n; i++, e++)
            _SetTLBEntry(i, e->mask, e->hi, e->lo0, e->lo1);
    }
    for (j = i; j < 48; j++)
        _SetTLBEntry(j, 0, 0xE0000000 + (j << 13), 0, 0);
    return i;
}
