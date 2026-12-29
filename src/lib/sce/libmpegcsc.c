/* srs/_doCSC ..: Sony SDK libmpeg: colour conversion of a finished picture. */

#include "mpeg_local.inc"

extern int AddDmacHandler2(int ch, int (*func)(int ch, void *arg), int next, void *arg);
extern int RemoveDmacHandler(int ch, int id);
extern int EnableDmac(int ch);
extern int DisableDmac(int ch);

/* what is left of a conversion that needs more than one transfer */
typedef struct {
    volatile int count;         /* 0x00: transfers done; the interrupt handler counts, _doCSC2 waits for it */
    int error;                  /* 0x04 */
    int left;                   /* 0x08 */
    u_int out;                  /* 0x0C */
    int total;                  /* 0x10 */
} csc_env;

typedef struct {
    u_int left;                 /* 0x00 */
    u_int in;                   /* 0x04 */
} ch4_env;

/* The end of an interrupt handler: C has no word for these instructions. */
static inline void ExitHandler(void)
{
    asm volatile("sync\n\tei");
}

#define IPU_WAIT() while ((int)REG(IPU_CTRL) < 0)

void _doCSC(mpeg_sys *d, u_int out, int n)
{
    sceMpegCbData cb;
    int qwc = n * 64;
    int intr;

    IPU_WAIT();
    intr = DIntr();
    REG(D3_MADR) = out & 0x0fffffff;
    REG(D3_QWC) = qwc;
    REG(D3_CHCR) = 0x100;
    if (intr)
        EIntr();
    _sendIpuCommand(d, n | 0x70000000);
    cb.type = 4;
    _dispatchMpegCallback(d->mp, &cb);
    while ((REG(D3_CHCR) >> 8) & 1)
        ;
    IPU_WAIT();
}

int _ch3dmaCSC(int ch, void *arg)
{
    csc_env *e = arg;

    REG(D_STAT) = 8;
    e->count++;
    if (REG(D3_QWC) || (REG(D3_CHCR) & 0x100)) {
        e->error = 1;
        ExitHandler();
        return 0;
    }
    if (e->count < e->total - 1) {
        REG(D3_MADR) = e->out;
        REG(D3_QWC) = 0xffc0;
        REG(D3_CHCR) = 0x100;
        REG(IPU_CMD) = 0x700003ff;
        e->out = (e->out + 0xffc00) & 0x0fffffff;
    } else if (e->count == e->total - 1) {
        e->left -= e->count * 1023;
        REG(D3_MADR) = e->out;
        REG(D3_QWC) = e->left * 64;
        REG(D3_CHCR) = 0x100;
        REG(IPU_CMD) = e->left | 0x70000000;
    }
    ExitHandler();
    return 0;
}

void _doCSC2(mpeg_sys *d, u_int out, int n)
{
    sceMpegCbData cb;
    csc_env e;
    int id;
    int intr;
    int qwc = 1023 * 64;

    e.total = n / 1023 + 1;
    e.out = (out + 0xffc00) & 0x0fffffff;
    e.left = n;
    e.error = 0;
    e.count = 0;
    IPU_WAIT();
    id = AddDmacHandler2(3, _ch3dmaCSC, 0, &e);
    REG(D_STAT) = 8;
    EnableDmac(3);
    intr = DIntr();
    REG(D3_MADR) = out & 0x0fffffff;
    REG(D3_QWC) = qwc;
    REG(D3_CHCR) = 0x100;
    if (intr)
        EIntr();
    REG(IPU_CMD) = 0x700003ff;
    cb.type = 4;
    _dispatchMpegCallback(d->mp, &cb);
    while (e.count < e.total)
        ;
    if (e.error)
        _Error(d, "CSC handler error\n");
    IPU_WAIT();
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}

int _ch4dma(int ch, void *arg)
{
    ch4_env *e = arg;

    REG(D_STAT) = 0x10;
    if (e->left == 0) {
        ExitHandler();
        return 1;
    }
    if (e->left > 0xffff) {
        REG(D4_MADR) = e->in;
        REG(D4_QWC) = 0xffff;
        REG(D4_CHCR) = 0x101;
        e->in = (e->in + 0xffff0) & 0x0fffffff;
        e->left -= 0xffff;
    } else {
        REG(D4_MADR) = e->in;
        REG(D4_QWC) = e->left;
        REG(D4_CHCR) = 0x101;
        e->left = 0;
    }
    ExitHandler();
    return 0;
}

void _csc_storeRefImage(mpeg_sys *d, mpeg_img *img)
{
    sceMpegCbData cb;
    ch4_env e;
    int total = img->mbWidth * img->mbHeight;
    int intr;
    int id;

    cb.type = 2;
    _dispatchMpegCallback(d->mp, &cb);
    if (REG(IPU_CTRL) & 0x4000)
        REG(IPU_CTRL) = 0x40000000;
    IPU_WAIT();
    _sendIpuCommand(d, 0);
    IPU_WAIT();
    e.in = (u_int)img->data & 0x0fffffff;
    e.left = total * 24;
    if (e.left > 0xffff) {
        id = AddDmacHandler2(4, _ch4dma, 0, &e);
        REG(D_STAT) = 0x10;
        EnableDmac(4);
        intr = DIntr();
        REG(D4_MADR) = e.in;
        REG(D4_QWC) = 0xffff;
        REG(D4_CHCR) = 0x101;
        if (intr)
            EIntr();
        e.in = (e.in + 0xffff0) & 0x0fffffff;
        e.left -= 0xffff;
        if (total < 1024)
            _doCSC(d, (u_int)d->outbuf, total);
        else
            _doCSC2(d, (u_int)d->outbuf, total);
        DisableDmac(4);
        RemoveDmacHandler(4, id);
    } else {
        intr = DIntr();
        REG(D4_MADR) = (u_int)img->data & 0x0fffffff;
        REG(D4_QWC) = e.left;
        REG(D4_CHCR) = 0x101;
        if (intr)
            EIntr();
        e.left = 0;
        if (total < 1024)
            _doCSC(d, (u_int)d->outbuf, total);
        else
            _doCSC2(d, (u_int)d->outbuf, total);
    }
    cb.type = 3;
    _dispatchMpegCallback(d->mp, &cb);
}
