/* main/WaitDma: Sony SDK (libdma) register helpers. */

#define D_STADR (*(unsigned *)0x1000E060)

unsigned sceDmaPutStallAddr(unsigned addr)
{
    unsigned old = D_STADR;
    D_STADR = addr;
    return old;
}

/* writes a channel's CHCR and returns its old STR (running) bit */
unsigned sceDmaRestart(unsigned *chcr, unsigned value)
{
    unsigned old = *chcr;
    *chcr = value;
    return (old >> 8) & 1;
}
