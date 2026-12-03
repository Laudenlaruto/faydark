/* main/sceSifResetIop: Sony SDK libkernl, resetting the IOP (iopreset.c). */

typedef unsigned int u_int;

typedef struct {
    u_int psize : 8;
    u_int dsize : 24;
    void *daddr;
    u_int fcode;
    u_int opt;
} sceSifCmdHdr;

typedef struct {
    u_int data;
    u_int addr;
    u_int size;
    u_int mode;
} sceSifDmaData;

typedef struct {
    sceSifCmdHdr chdr;
    int size;                   /* 0x10: length of arg */
    int flag;                   /* 0x14 */
    char arg[80];               /* 0x18 */
} sceSifCmdResetData __attribute__((aligned(16)));

extern void sceSifExecNotifyHandler(int sys, int mode);
extern void sceSifStopDma(void);
extern u_int sceSifGetReg(u_int reg);
extern u_int sceSifSetReg(u_int reg, u_int value);
extern u_int sceSifSetDma(sceSifDmaData *dma, int n);
extern void sceSifWriteBackDCache(void *addr, int size);
extern void sceSifInitRpc(int mode);
extern void sceSifExitRpc(void);
extern void sceResetttyinit(void);
extern int scePrintf(const char *fmt, ...);

extern sceSifCmdResetData rdata_008E20C0;
#define rdata rdata_008E20C0
extern const char D_0047B8F0[];         /* "rom0:UDNL " */
extern const char D_0047B900[];         /* the "too long" message */

#ifdef NONMATCHING
/* 48 of 85: the 64-bit header access is right (the packet type is 16-byte aligned), the order of the header and
 * DMA stores is not, and retail leaves the delay slot of the sceSifGetReg call empty. */
int sceSifResetIop(const char *arg, int flag)
{
    sceSifDmaData dma;
    u_int iopbuf;
    int i;

    sceSifExecNotifyHandler(0, 0);
    sceSifExecNotifyHandler(1, 0);
    sceSifStopDma();
    iopbuf = sceSifGetReg(0x80000000);
    rdata.flag = flag;
    for (i = 0; arg[i] != 0; i++)
        rdata.arg[i] = arg[i];
    rdata.size = i;
    rdata.chdr.dsize = 0;
    rdata.chdr.psize = sizeof(rdata);
    rdata.chdr.daddr = 0;
    rdata.chdr.fcode = 0x80000003;
    dma.data = (u_int)&rdata;
    dma.addr = iopbuf;
    dma.size = sizeof(rdata);
    dma.mode = 0x44;
    sceSifWriteBackDCache(&rdata, sizeof(rdata));
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dma, 1)) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
#endif

int sceSifIsAliveIop(void)
{
    if (sceSifGetReg(4) & 0x10000)
        return 1;
    return 0;
}

int sceSifSyncIop(void)
{
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        sceSifExecNotifyHandler(1, 1);
        sceSifExecNotifyHandler(0, 1);
        return 1;
    }
    return 0;
}

#ifdef NONMATCHING
/* 60 of 65 aligned: retail measures the name as p - (img - 11) with img - 11 computed before the loop. */
#endif

// Matched by the permuter farm (8 changed lines from the draft).
int sceSifRebootIop(const char * img) {
    char buf[80];
    const char * s = D_0047B8F0;
    const char * p;
    char * d;
    u_int n;
    const char * new_var;
    for (p = img; (* p) != 0; p++) {
        ;
    }
    new_var = img - 11;
    if (((u_int) (p - new_var)) > 80) {
        scePrintf(D_0047B900, img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while (* s != 0) * d++ = * s++;
    while (* img != 0) * d++ = * img++;
    * d = 0;
    return sceSifResetIop(buf, 0);
}
