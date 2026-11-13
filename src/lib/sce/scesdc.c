/* main/sceSDC: Sony SDK libkernl, data cache flushing. _sceSDC, _sceIDC and the versions that mask
   interrupts are assembly (cache instructions, mfc0); these two are the interrupt-context entries. */

typedef unsigned int u_int;

extern void _sceSDC(u_int begin, u_int end);
extern void _sceIDC(u_int begin, u_int end);

/* by cache line (64 bytes) */
void iSyncDCache(void *begin, void *end)
{
    _sceSDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
}

void iInvalidDCache(void *begin, void *end)
{
    _sceIDC((u_int)begin & 0xffffffc0, (u_int)end & 0xffffffc0);
}
