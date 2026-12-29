/* main/sceSDC: Sony SDK libkernl, data cache flushing. _sceSDC and _sceIDC are assembly (cache
   instructions); these are the versions that switch interrupts off, and the interrupt-context entries. */

typedef unsigned int u_int;

extern void _sceSDC(u_int begin, u_int end);
extern void _sceIDC(u_int begin, u_int end);

extern int DIntr(void);
extern int EIntr(void);

static inline unsigned int get_status(void)
{
    unsigned int status;

    asm volatile("mfc0 %0,$12" : "=r"(status));
    return status;
}

/* by cache line (64 bytes) */
void SyncDCache(void *begin, void *end)
{
    unsigned int on;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    _sceSDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
    if (on)
        EIntr();
}

void iSyncDCache(void *begin, void *end)
{
    _sceSDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
}

void InvalidDCache(void *begin, void *end)
{
    unsigned int on;

    on = get_status();
    on &= 0x10000;
    if (on)
        DIntr();
    _sceIDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
    if (on)
        EIntr();
}

void iInvalidDCache(void *begin, void *end)
{
    _sceIDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
}
