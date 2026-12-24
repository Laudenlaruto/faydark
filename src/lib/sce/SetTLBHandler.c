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
