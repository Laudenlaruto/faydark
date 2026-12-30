/* main/set_sreg .. main/sceSifInitCmd: Sony SDK libkernl, SIF commands (sifcmd.c).
 * sceSifWriteBackDCache is cache instructions: it stays asm. */

typedef unsigned int u_int;
typedef unsigned char u_char;

typedef struct {
    u_int psize : 8;            /* 0x00: packet size */
    u_int dsize : 24;           /*       size of the data sent with it */
    void *daddr;                /* 0x04 */
    u_int fcode;                /* 0x08: command number */
    u_int opt;                  /* 0x0C */
} sceSifCmdHdr;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;                    /* 0x10 */
    u_int value;                /* 0x14 */
} sceSifCmdSRData;

typedef struct {
    sceSifCmdHdr chdr;
    void *newaddr;              /* 0x10 */
} sceSifCmdCSData;

typedef struct {
    void (*func)(void *pkt, void *data);
    void *data;
    void *gp;
} sceSifCmdData;

typedef struct {
    u_int data;                 /* 0x00 */
    u_int addr;                 /* 0x04 */
    u_int size;                 /* 0x08 */
    u_int mode;                 /* 0x0C */
} sceSifDmaData;

typedef struct {
    void *pktbuf;               /* 0x00 */
    void *sendbuf;              /* 0x04 */
    void *iopbuf;               /* 0x08: the IOP's receive buffer */
    sceSifCmdData *sys;         /* 0x0C */
    int nsys;                   /* 0x10 */
    sceSifCmdData *usr;         /* 0x14 */
    int nusr;                   /* 0x18 */
    u_int *sreg;                /* 0x1C */
} sif_cmd_data;

extern int DIntr(void);
extern int EIntr(void);
extern void FlushCache(int mode);
extern void sceSifSetDChain(void);
extern int AddDmacHandler(int channel, int (*handler)(int), int next);
extern int RemoveDmacHandler(int channel, int id);
extern int EnableDmac(int channel);
extern int DisableDmac(int channel);
extern u_int sceSifGetReg(u_int reg);
extern u_int sceSifSetReg(u_int reg, u_int value);
extern u_int sceSifSetDma(sceSifDmaData *dma, int n);
extern u_int isceSifSetDma(sceSifDmaData *dma, int n);
extern void sceSifWriteBackDCache(void *addr, int size);
extern int _sceSifCmdIntrHdlr(int channel);
extern void _change_addr(void *pkt, void *data);

extern int _cmd_init_check;
extern int sif0_handleid;
extern u_int soft_reg[32];
extern sceSifCmdData _sys_buffer[32];
extern u_char _pckt_buffer[];
extern u_char _send_buffer[];
extern sceSifCmdCSData _csdata;
extern sif_cmd_data _data_table_008DEA18;
#define cd _data_table_008DEA18

/* The caller's global pointer: C has no word for the register. */
static inline void *GetGp(void)
{
    void *gp;

    asm volatile("move %0,$28" : "=r"(gp) : : "memory");
    return gp;
}

u_int sceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size);

void _set_sreg(sceSifCmdSRData *pkt, sif_cmd_data *data)
{
    data->sreg[pkt->rno] = pkt->value;
}

u_int sceSifGetSreg(int no)
{
    return soft_reg[no];
}

u_int sceSifSetSreg(int no, u_int value)
{
    soft_reg[no] = value;
    return value;
}

void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (_cmd_init_check) {
        EIntr();
        return;
    }
    _cmd_init_check = 1;
    cd.pktbuf = (void *)((u_int)_pckt_buffer | 0x20000000);
    cd.sendbuf = (void *)((u_int)_send_buffer | 0x20000000);
    cd.iopbuf = 0;
    cd.sys = _sys_buffer;
    cd.nsys = 32;
    cd.usr = 0;
    cd.nusr = 0;
    cd.sreg = soft_reg;
    for (i = 0; i < 32; i++) {
        _sys_buffer[i].func = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++)
        soft_reg[i] = 0;
    _sys_buffer[0].func = _change_addr;
    _sys_buffer[0].data = &cd;
    _sys_buffer[1].func = (void (*)(void *, void *))_set_sreg;
    _sys_buffer[1].data = &cd;
    EIntr();
    FlushCache(0);
    if (*(volatile u_int *)0x1000E010 & 0x20)
        *(volatile u_int *)0x1000E010 = 0x20;
    if (!(*(volatile u_int *)0x1000C000 & 0x100))
        sceSifSetDChain();
    sif0_handleid = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    cd.iopbuf = (void *)sceSifGetReg(0x80000000);
    if (cd.iopbuf) {
        _csdata.newaddr = _pckt_buffer;
        sceSifSendCmd(0x80000000, &_csdata, sizeof(_csdata), 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000))
        ;
    cd.iopbuf = (void *)sceSifGetReg(2);
    sceSifSetReg(0x80000000, (u_int)cd.iopbuf);
    sceSifSetReg(0x80000001, (u_int)&cd);
    _csdata.chdr.opt = 0;
    _csdata.newaddr = _pckt_buffer;
    sceSifSendCmd(0x80000002, &_csdata, sizeof(_csdata), 0, 0, 0);
}

void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, sif0_handleid);
    _cmd_init_check = 0;
}

sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *db, int size)
{
    sceSifCmdData *old = cd.usr;

    cd.usr = db;
    cd.nusr = size;
    return old;
}

sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *db, int size)
{
    sceSifCmdData *old = cd.sys;

    cd.sys = db;
    cd.nsys = size;
    return old;
}

void sceSifRemoveCmdHandler(u_int fid)
{
    if (fid & 0x80000000)
        cd.sys[fid & 0x7fffffff].func = 0;
    else
        cd.usr[fid].func = 0;
}

u_int _sceSifSendCmd(u_int fid, int mode, void *pp, int ps, void *src, void *dst, int size)
{
    sceSifDmaData dma[2];
    sceSifCmdHdr *p = pp;
    int n;

    if ((u_int)(ps - 16) > 96)
        return 0;
    n = 0;
    if (size > 0) {
        n = 1;
        dma[0].data = (u_int)src;
        p->dsize = size;
        dma[0].addr = (u_int)dst;
        p->daddr = dst;
        dma[0].size = size;
        dma[0].mode = 0;
        if (mode & 4)
            sceSifWriteBackDCache(src, size);
    } else {
        p->dsize = 0;
        p->daddr = 0;
    }
    dma[n].data = (u_int)p;
    dma[n].addr = (u_int)cd.iopbuf;
    dma[n].size = ps;
    p->fcode = fid;
    p->psize = ps;
    dma[n].mode = 0x44;
    sceSifWriteBackDCache(p, ps);
    n++;
    if (mode & 1)
        return isceSifSetDma(dma, n);
    return sceSifSetDma(dma, n);
}

u_int sceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size)
{
    return _sceSifSendCmd(fid, 0, pp, ps, src, dst, size);
}

u_int isceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size)
{
    return _sceSifSendCmd(fid, 1, pp, ps, src, dst, size);
}

void sceSifAddCmdHandler(u_int fid, void (*func)(void *pkt, void *data), void *data)
{
    if ((int)fid < 0) {
        cd.sys[fid & 0x7fffffff].func = func;
        cd.sys[fid & 0x7fffffff].data = data;
        cd.sys[fid & 0x7fffffff].gp = GetGp();
    } else {
        cd.usr[fid].func = func;
        cd.usr[fid].data = data;
        cd.usr[fid].gp = GetGp();
    }
}

/* Sets the global pointer; returns the one before. */
static inline void *SetGp(void *gp)
{
    void *old;

    asm volatile("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

typedef int u_long128 __attribute__((mode(TI)));

extern int isceSifSetDChain(void);

/* The interrupt handler: copies the packet, switches to the handler's global pointer and calls it. */
int _sceSifCmdIntrHdlr(int channel)
{
    sif_cmd_data *data = &cd;
    u_long128 buf[7];
    u_long128 *src;
    sceSifCmdHdr *in;           /* the IOP writes it: its size is read and cleared in memory */
    int i;
    int n;                      /* the size of the packet, then the number of its command: one register ($a1) in retail */
    void (*func)(void *pkt, void *data);

    in = data->pktbuf;
    n = ((volatile sceSifCmdHdr *)in)->psize;
    if (n == 0)
        return 0;
    n = (n + 15) / 16;
    ((volatile sceSifCmdHdr *)in)->psize = 0;
    src = (u_long128 *)in;
    for (i = 0; i < n; i++)
        buf[i] = *src++;
    isceSifSetDChain();
    if ((int)((volatile sceSifCmdHdr *)buf)->fcode < 0) {
        n = ((volatile sceSifCmdHdr *)buf)->fcode & 0x7fffffff;
        if (n < data->nsys) {
            func = data->sys[n].func;
            if (func) {
                void *gp = SetGp(data->sys[n].gp);
                func(buf, data->sys[n].data);
                SetGp(gp);
            }
        }
    } else {
        n = ((volatile sceSifCmdHdr *)buf)->fcode;
        if (n < data->nusr) {
            func = data->usr[n].func;
            if (func) {
                void *gp = SetGp(data->usr[n].gp);
                func(buf, data->usr[n].data);
                SetGp(gp);
            }
        }
    }
    asm volatile("sync");
    asm volatile("ei");
    return 0;
}
