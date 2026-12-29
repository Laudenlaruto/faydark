/* srs/sceMpegInit: Sony SDK libmpeg, the decoder object and picture loop. */

typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned long u_long;
typedef unsigned int size_t;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct sceMpeg {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int frameCount;             /* 0x08 */
    long pts;                   /* 0x10 */
    long dts;                   /* 0x18 */
    u_long flags;               /* 0x20 */
    long pts2;                  /* 0x28 */
    long dts2;                  /* 0x30 */
    u_long flags2;              /* 0x38 */
    void *sys;                  /* 0x40 */
} sceMpeg;

typedef struct {
    int type;
    long pts;
    long dts;
    long pad;
} sceMpegCbData;

typedef int (*sceMpegCallback)(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);

typedef struct {
    sceMpegCallback func;
    void *data;
    void *gp;
} mpeg_cb;

/* the work-area allocator */
typedef struct {
    u_char *base;               /* 0x00 */
    u_int size;                 /* 0x04 */
    u_char *cur;                /* 0x08 */
    u_char *dyn;                /* 0x0C: start of what _alalcFree gives back */
} mpeg_alalc;

typedef struct {
    int pad[10];
    int used;                   /* 0x28 */
    char pad2[0x68 - 0x2C];
} mpeg_img;

/* one prediction the block functions have to make */
typedef struct {
    u_char *out;                /* 0x00 */
    int x;                      /* 0x04 */
    int rows;                   /* 0x08: up to the end of the block, and in the next one */
    int rows2;                  /* 0x0C */
    int step;                   /* 0x10 */
    u_char *in;                 /* 0x14 */
    u_char *in2;                /* 0x18 */
} mpeg_block;

typedef struct {
#include "mpeg_struct.inc"
} mpeg_sys;

extern int DIntr(void);
extern int EIntr(void);
extern void *memset(void *d, int c, size_t n);
extern int scePrintf(const char *fmt, ...);
extern void sceIpuInit(void);
extern void _Error(mpeg_sys *d, const char *msg);
extern void _Error1(mpeg_sys *d, const char *fmt, ...);
extern int _sendDataToIPU(mpeg_sys *d, u_long128 *p, int size);
extern void _clearOnce(mpeg_sys *d);
extern void _clearEach(mpeg_sys *d);
extern void _initSeqAgain(mpeg_sys *d);
extern int _nextHeader(mpeg_sys *d);
extern int _decPicture(mpeg_sys *d);
extern int _updateRefImage(mpeg_sys *d, int field);
extern void _outputFrame(mpeg_sys *d, int frame, int count);
extern void _lastFrame(mpeg_sys *d);
extern int _defStopDMA(sceMpeg *mp, sceMpegCbData *cb, void *data);
extern int _defRestartDMA(sceMpeg *mp, sceMpegCbData *cb, void *data);
extern const char D_01346FE0[], D_01347008[], D_01347028[], D_01347068[], D_013470A8[];

#define REG(a) (*(volatile u_int *)(a))
#define SYS(mp) ((mpeg_sys *)(mp)->sys)
#define UNCACHED(p) ((void *)(((u_int)(p) & 0x0fffffff) | 0x20000000))

/* The caller's global pointer: C has no word for the register. */
static inline void *GetGp(void)
{
    void *gp;

    asm volatile("move %0,$28" : "=r"(gp) : : "memory");
    return gp;
}

/* Sets the global pointer; returns the one before. */
static inline void *SetGp(void *gp)
{
    void *old;

    asm volatile("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

/* Puts back what SetGp returned. */
static inline void RestoreGp(void *gp)
{
    asm volatile("move $28,%0" : : "r"(gp) : "memory");
}

int sceMpegReset(sceMpeg *mp);
int sceMpegClearRefBuff(sceMpeg *mp);
u_char *_alalcAlloc(mpeg_sys *d, mpeg_alalc *a, u_int size, u_int align);
void _alalcInit(mpeg_alalc *a, u_char *base, u_int size);
void _alalcSetDynamic(mpeg_alalc *a);
int _getpic(sceMpeg *mp);
int _decodeOrSkip(sceMpeg *mp, int cnt, int n);
int _decodeOrSkipFrame(sceMpeg *mp, int cnt, int n);
int _decodeOrSkipField(sceMpeg *mp, int cnt, int n);
int _sceMpegFlush(sceMpeg *mp);
int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cb);

int sceMpegInit(void)
{
    int intr = DIntr();

    REG(0x1000F590) = REG(0x1000F520) | 0x10000;
    REG(0x1000B000) &= ~0x100;
    REG(0x1000B400) &= ~0x100;
    REG(0x1000F590) = REG(0x1000F520) & ~0x10000;
    if (intr)
        EIntr();
    REG(0x1000B020) = 0;
    REG(0x1000B420) = 0;
    sceIpuInit();
    return 1;
}

int sceMpegCreate(sceMpeg *mp, u_char *work, int size)
{
    mpeg_sys *d;
    u_char *x;
    u_int n;

    memset(work, 0, size);
    d = (mpeg_sys *)((((u_int)work + 3) >> 2) << 2);
    n = size - ((u_char *)d - work);
    if (n < 0x10c0) {
        _Error(d, D_01346FE0);
        return 0;
    }
    mp->sys = d;
    _alalcInit(&d->heap, (u_char *)d + 0x10c0, n - 0x10c0);
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2 = -1;
    mp->dts2 = -1;
    mp->flags2 = 0;
    d->centerOff[0] = 0;
    d->centerOff[1] = 0;
    d->centerOff[2] = 0;
    d->centerOff[3] = 0;
    d->centerOff[4] = 0;
    d->centerOff[5] = 0;
    d->dispWidth = 0;
    d->dispHeight = 0;
    d->picStruct = 0;
    d->outbuf = 0;
    d->outx = 0;
    d->outy = 0;
    d->mbcount = 0;
    d->brokenLink = 0;
    d->ptmSet = 0;
    d->cb[0].func = 0;
    d->cb[1].func = 0;
    d->cb[4].func = 0;
    d->cb[5].func = 0;
    d->cb[6].func = 0;
    d->ptm = -1;
    d->cb[2].func = _defStopDMA;
    d->cb[3].func = _defRestartDMA;
    x = _alalcAlloc(d, &d->heap, 0x800, 8);
    d->strCount = 0;
    d->u114 = 0;
    d->u118 = 0;
    d->u11C = 0;
    d->ptsGapSet = 0;
    d->ptsGap = 0;
    d->u098 = -1;
    d->u0A0 = 0;
    d->u0A8 = 0;
    d->frameBase = 0;
    d->modeI = -1;
    d->modeP = -1;
    d->modeB = -1;
    d->mp = mp;
    d->strCb = x;
    d->rgb = 1;
    _clearOnce(d);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    d->ref[0][0] = &d->img[0];
    d->ref[0][1] = &d->img[1];
    d->ref[0][3] = &d->img[2];
    d->ref[1][0] = &d->img[3];
    d->ref[1][1] = &d->img[4];
    d->ref[1][3] = &d->img[5];
    d->ref[2][0] = &d->img[6];
    d->ref[2][1] = &d->img[7];
    d->ref[2][3] = &d->img[8];
    _alalcSetDynamic(&d->heap);
    d->u868 = -1;
    d->u864 = 0;
    d->sprPred = (u_char *)0x70003600;
    d->u86C = 0;
    return 1;
}

int sceMpegDelete(sceMpeg *mp)
{
    return 1;
}

int sceMpegAddBs(sceMpeg *mp, u_long128 *bs, int n)
{
    _sendDataToIPU(mp->sys, bs, (n + 19) / 16 * 16);
    return 1;
}

int sceMpegGetPicture(sceMpeg *mp, void *rgb32, int mbcount)
{
    mpeg_sys *d = SYS(mp);

    d->rgb = 1;
    d->outbuf = UNCACHED(rgb32);
    d->mbcount = mbcount;
    d->outy = 0;
    d->outx = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg *mp, void *raw8, int mbcount)
{
    mpeg_sys *d = SYS(mp);

    d->mbcount = mbcount;
    d->outbuf = UNCACHED(raw8);
    d->rgb = 0;
    d->outy = 0;
    d->outx = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8xy(sceMpeg *mp, void *raw8, int mbx, int mby)
{
    mpeg_sys *d = SYS(mp);

    d->outy = mby * 16;
    d->outbuf = UNCACHED(raw8);
    d->mbcount = mbx * mby;
    d->outx = mbx * 16;
    d->rgb = 0;
    return _getpic(mp);
}

void sceMpegGetPictureAbort(sceMpeg *mp)
{
    SYS(mp)->abort = 1;
}

void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    mpeg_sys *d = SYS(mp);

    d->modeI = ni;
    d->modeP = np;
    d->modeB = nb;
}

void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    mpeg_sys *d = SYS(mp);

    *ni = d->modeI;
    *np = d->modeP;
    *nb = d->modeB;
}

int sceMpegIsEnd(sceMpeg *mp)
{
    return SYS(mp)->isEnd;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    return SYS(mp)->refCount == 0;
}

int sceMpegReset(sceMpeg *mp)
{
    mpeg_sys *d = SYS(mp);

    d->abort = 0;
    d->isEnd = 0;
    d->refCount = 0;
    d->started = 0;
    mp->frameCount = 0;
    d->frameBase = 0;
    d->u098 = -1;
    _clearEach(d);
    d->frameNo = 0;
    _initSeqAgain(d);
    return 1;
}

int sceMpegClearRefBuff(sceMpeg *mp)
{
    mpeg_sys *d = SYS(mp);

    if (d->ref[0][0])
        d->ref[0][0]->used = 0;
    if (d->ref[1][0])
        d->ref[1][0]->used = 0;
    if (d->ref[2][0])
        d->ref[2][0]->used = 0;
    if (d->ref[0][1])
        d->ref[0][1]->used = 0;
    if (d->ref[1][1])
        d->ref[1][1]->used = 0;
    if (d->ref[2][1])
        d->ref[2][1]->used = 0;
    return 1;
}

sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *data)
{
    mpeg_sys *d = SYS(mp);
    sceMpegCallback old = d->cb[type].func;

    d->cb[type].func = func;
    d->cb[type].data = data;
    d->cb[type].gp = GetGp();
    return old;
}

int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cb)
{
    int r = 0;
    mpeg_sys *d;
    sceMpegCallback func;
    void *gp;

    if (mp && (d = SYS(mp)) && (func = d->cb[cb->type].func)) {
        gp = SetGp(d->cb[cb->type].gp);
        r = func(mp, cb, d->cb[cb->type].data);
        RestoreGp(gp);
    }
    return r;
}

int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cb;

    cb.type = 1;
    _dispatchMpegCallback(mp, &cb);
    return 1;
}

int sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap)
{
    mpeg_sys *d = SYS(mp);

    d->ptsGapSet = 1;
    d->ptsGap = gap;
    return 1;
}

int sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    mpeg_sys *d = SYS(mp);

    d->ptsGapSet = 0;
    d->ptsGap = 0;
    return 1;
}

int sceMpegSetImageBuff(sceMpeg *mp, void *buf)
{
    SYS(mp)->outbuf = buf;
    return 1;
}

int sceMpegDispWidth(sceMpeg *mp)
{
    return SYS(mp)->dispWidth;
}

int sceMpegDispHeight(sceMpeg *mp)
{
    return SYS(mp)->dispHeight;
}

int sceMpegDispCenterOffX(sceMpeg *mp)
{
    return (int)SYS(mp)->centerOff;
}

int sceMpegDispCenterOffY(sceMpeg *mp)
{
    return (int)SYS(mp)->centerOff;
}

int sceSetBrokenLink(sceMpeg *mp, int v)
{
    mpeg_sys *d = SYS(mp);
    int old = d->brokenLink;

    d->brokenLink = v;
    return old;
}

int sceSetPtm(sceMpeg *mp, long ptm)
{
    mpeg_sys *d = SYS(mp);

    d->ptm = ptm;
    d->ptmSet = 1;
    return 1;
}

void _alalcInit(mpeg_alalc *a, u_char *base, u_int size)
{
    a->base = base;
    a->size = size;
    a->cur = base;
    a->dyn = base;
}

void _alalcSetDynamic(mpeg_alalc *a)
{
    a->dyn = a->cur;
}

void _alalcFree(mpeg_alalc *a)
{
    a->cur = a->dyn;
}

u_char *_alalcAlloc(mpeg_sys *d, mpeg_alalc *a, u_int size, u_int align)
{
    u_char *p = (u_char *)(((u_int)a->cur + align - 1) / align * align);

    if (a->base + a->size >= p + size) {
        a->cur = p + size;
        return p;
    }
    _Error(d, D_01347008);
    return 0;
}

int _alalcRest(mpeg_alalc *a)
{
    return a->base + a->size - a->cur;
}

int _getpic(sceMpeg *mp)
{
    mpeg_sys *d = SYS(mp);
    int ret = 0, h = 1;

    d->isEnd = 0;
    if ((u_int)d->outbuf & 0x3f) {
        _Error1(d, D_01347028, d->outbuf);
        return -1;
    }
    if (d->abort) {
        scePrintf(D_01347068);
        return -1;
    }
    d->gotPic = 0;
    do {
        if (ret != -1) {
            do {
                h = _nextHeader(d);
                if (h < 0)
                    return -1;
            } while (h != 0 && d->picCode != d->picStruct && d->u860 != 0);
        }
        switch (h) {
        case 0:
            _sceMpegFlush(mp);
            d->isEnd = 1;
            break;
        case 1:
            d->cntB = 0;
            d->cntP = 0;
            d->cntI = 0;
            ret = _decodeOrSkip(mp, 0, d->modeI);
            d->cntI++;
            break;
        case 2:
            ret = _decodeOrSkip(mp, d->cntP, d->modeP);
            d->cntP++;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, d->cntB, d->modeB);
            d->cntB++;
            break;
        }
        if (d->abort) {
            scePrintf(D_013470A8);
            return -1;
        }
        if (d->gotPic)
            return 1;
    } while (d->isEnd == 0);
    return 1;
}

#ifdef NONMATCHING
/* 63 of 72: retail computes the decode result in a temporary and copies it to a saved register after the
 * branch; a static inline helper gives that but swaps the registers of mp and the result. */
#endif

// Matched by the permuter farm (3 changed lines from the draft).
int _decodeOrSkipFrame(sceMpeg * mp, int cnt, int n) {
    mpeg_sys * d = SYS(mp);
    int skip = 0, r;
    if (n == -1 || cnt < n) {
        if (d->started == 0) {
            mp->frameCount = 0;
            d->started = 1;
        }
        r = _updateRefImage(d, 0);
        r = r && _decPicture(d);
    }
    else {
        r = _updateRefImage(d, 0);
        skip = 1;
        _dispatchMpegCbNodata(mp);
    }
    if (d->abort) return 0;
    _outputFrame(d, d->frameNo, d->refCount);
    if (d->picCode != 3 && !skip) d->field = d->field == 0;
    mp->frameCount = d->frameNo - d->frameBase;
    if (d->field == 0) {
        d->frameNo++;
        d->refCount++;
    }
    return r;
}

int _decodeOrSkip(sceMpeg *mp, int cnt, int n)
{
    if (SYS(mp)->picCode != 3)
        return _decodeOrSkipField(mp, cnt, n);
    return _decodeOrSkipFrame(mp, cnt, n);
}

#ifdef NONMATCHING
/* 90 of 93 aligned: retail builds the second reference test with movn from the constant 1 and tests dec again. */
int _decodeOrSkipField(sceMpeg *mp, int cnt, int n)
{
    mpeg_sys *d = SYS(mp);
    int dec = 0, r, ps;

    d->field = 0;
    if (n == -1 || cnt < n)
        dec = 1;
    if (d->started == 0) {
        mp->frameCount = 0;
        d->started = 1;
    }
    if (_updateRefImage(d, 0) && dec)
        _decPicture(d);
    if (d->abort)
        return 0;
    d->field = 1;
    if (_nextHeader(d) == 0) {
        _sceMpegFlush(mp);
        d->isEnd = 1;
        return 0;
    }
    ps = d->picStruct != 1 ? 1 : 2;
    if (d->picCode != ps)
        return -1;
    r = _updateRefImage(d, 1) ? dec : 0;
    r = r && _decPicture(d);
    if (d->abort)
        return 0;
    _outputFrame(d, d->frameNo, d->refCount);
    d->field = 0;
    mp->frameCount = d->frameNo - d->frameBase;
    d->frameNo++;
    d->refCount++;
    if (!dec)
        _dispatchMpegCbNodata(mp);
    return r;
}
#endif

int _sceMpegFlush(sceMpeg *mp)
{
    mpeg_sys *d = SYS(mp);
    int r = 0;

    if (d->refCount != 0 && d->started != 0) {
        _lastFrame(d);
        r = 1;
        mp->frameCount = d->frameNo - d->frameBase;
        d->refCount = 0;
    }
    return r;
}
