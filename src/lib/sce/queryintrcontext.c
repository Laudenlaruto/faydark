/* main/QueryIntrContext: Sony SDK libkernl, the interrupt masks: each change is made with interrupts off and
   followed by a sync. */

static inline unsigned int get_status(void)
{
    unsigned int status;

    asm volatile("mfc0 %0,$12" : "=r"(status));
    return status;
}

static inline void sync(void) { asm volatile("sync"); }

extern int DIntr(void);
extern int EIntr(void);
extern int _DisableIntc(int cause);
extern int _EnableIntc(int cause);
extern int _DisableDmac(int channel);
extern int _EnableDmac(int channel);
extern int _iEnableIntc(int cause);
extern int _iDisableIntc(int cause);
extern int _iEnableDmac(int channel);
extern int _iDisableDmac(int channel);

int QueryIntrContext(void) { return (get_status() ^ 1) & 1; }

int DisableIntc(int cause)
{
    unsigned int on;
    int result;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    result = _DisableIntc(cause);
    sync();
    if (on)
        EIntr();
    return result;
}

int EnableIntc(int cause)
{
    unsigned int on;
    int result;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    result = _EnableIntc(cause);
    sync();
    if (on)
        EIntr();
    return result;
}

int DisableDmac(int channel)
{
    unsigned int on;
    int result;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    result = _DisableDmac(channel);
    sync();
    if (on)
        EIntr();
    return result;
}

int EnableDmac(int channel)
{
    unsigned int on;
    int result;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    result = _EnableDmac(channel);
    sync();
    if (on)
        EIntr();
    return result;
}

int iEnableIntc(int cause)
{
    int result = _iEnableIntc(cause);

    sync();
    return result;
}

int iDisableIntc(int cause)
{
    int result = _iDisableIntc(cause);

    sync();
    return result;
}

int iEnableDmac(int channel)
{
    int result = _iEnableDmac(channel);

    sync();
    return result;
}

int iDisableDmac(int channel)
{
    int result = _iDisableDmac(channel);

    sync();
    return result;
}

