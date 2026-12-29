/* srs/_initSeqAgain ..: Sony SDK libmpeg: errors, start of a sequence, the sequence headers. */

#include "mpeg_local.inc"

extern u_char _defIQM[64], _defNIQM[64];

void _setDefaultQM(mpeg_sys *d, u_int cmd, void *qm);

/* Waits until the tag is written: C has no word for the instruction. */
static inline void sync(void)
{
    asm volatile("sync");
}

void _initSeqAgain(mpeg_sys *d)
{
    d->u860 = 0;
    _ipuSetMPEG1(1);
}

void _lastFrame(mpeg_sys *d)
{
    int frame = d->frameNo;

    if (d->field)
        _Error(d, "the second field is missing");
    else if (d->picCode == 3)
        _dispRefImage(d, d->ref[0][1], frame - 1);
    else
        _dispRefImageField(d, d->ref[1][1], d->ref[2][1], frame - 1);
    d->field = 0;
}

void _clearOnce(mpeg_sys *d)
{
    u_char *spr = (u_char *)0x70000000;

    _ipuSetMPEG1(1);
    d->mc[0].spr = spr;
    d->mc[0].sprOut = spr + 0x1800;
    d->mc[1].spr = spr + 0x1B00;
    d->mc[1].sprOut = spr + 0x3300;
    d->mcNo = 0;
}

void _clearEach(mpeg_sys *d)
{
    int intr;

    d->dirty = 1;
    d->u1C8 = 0;
    intr = DIntr();
    REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
    REG(D3_CHCR) = 0;
    REG(D4_CHCR) = 0;
    REG(D9_CHCR) = 0;
    REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
    if (intr)
        EIntr();
    REG(D3_QWC) = 0;
    REG(D4_QWC) = 0;
    REG(D9_QWC) = 0;
    REG(IPU_CTRL) = 0x40000000;
    sceIpuSync(0, 0);
}

void _ErrMessage(const char *msg)
{
    scePrintf("[MPEG ERROR]%s\n", msg);
}

void _Error1(mpeg_sys *d, const char *fmt, int arg)
{
    char buf[256];

    sprintf(buf, fmt, arg);
    _Error(d, buf);
}

void _Error(mpeg_sys *d, const char *msg)
{
    struct {
        int type;
        const char *msg;
    } cb;

    if (d->mp && d && d->cb[0].func) {
        cb.type = 0;
        cb.msg = msg;
        _dispatchMpegCallback(d->mp, &cb);
    } else {
        _ErrMessage(msg);
    }
}

int _RefImageInit(mpeg_img *img, int width, int height)
{
    img->width = width;
    img->mbWidth = width >> 4;
    img->height = height;
    img->mbHeight = height >> 4;
    return 1;
}

void _sequenceHeader(mpeg_sys *d)
{
    u_int v;

    d->picStruct = 0;
    v = _nextBit(d, 32);
    d->hsize = v >> 20;
    d->vsize = (v >> 8) & 0xfff;
    if (d->vsize > 2800)
        _Error(d, "vertical size > 2800");
    v = _nextBit(d, 30);
    d->bitRate = v >> 12;
    d->vbvSize = (v >> 1) & 0x3ff;
    d->loadIntraQM = _nextBit(d, 1);
    if (d->loadIntraQM) {
        _waitIpuIdle(d);
        _sendIpuCommand(d, 0x50000000);
        _waitIpuIdle(d);
    } else {
        _setDefaultQM(d, 0x50000000, _defIQM);
    }
    d->loadInterQM = _nextBit(d, 1);
    if (d->loadInterQM) {
        _waitIpuIdle(d);
        _sendIpuCommand(d, 0x58000000);
        _waitIpuIdle(d);
    } else {
        _setDefaultQM(d, 0x58000000, _defNIQM);
    }
    _extensionAndUserData(d);
    _initSeq(d->mp);
}

void _setDefaultQM(mpeg_sys *d, u_int cmd, void *qm)
{
    sceMpegCbData cb;
    int intr;

    cb.type = 2;
    _dispatchMpegCallback(d->mp, &cb);
    _waitIpuIdle(d);
    REG(IPU_CMD) = 0;
    _waitIpuIdle(d);
    intr = DIntr();
    REG(D4_MADR) = (u_int)qm & 0x0fffffff;
    REG(D4_QWC) = 4;
    REG(D4_CHCR) = 0x101;
    if (intr)
        EIntr();
    _sendIpuCommand(d, cmd);
    _waitIpuIdle(d);
    cb.type = 3;
    _dispatchMpegCallback(d->mp, &cb);
}

void _sequenceExtension(mpeg_sys *d)
{
    u_int v;
    u_int profile;
    u_int hext, vext, rate;
    u_int vbv;

    d->u860 = 1;
    _ipuSetMPEG1(0);
    v = _nextBit(d, 28);
    rate = (v >> 1) & 0xfff;
    vext = (v >> 13) & 3;
    hext = (v >> 15) & 3;
    d->chromaFormat = (v >> 17) & 3;
    if (d->chromaFormat != 1)
        _Error(d, "_chroma_format needs to be 1: 420");
    d->progSeq = (v >> 19) & 1;
    profile = v >> 20;
    vbv = _nextBit(d, 16) >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44)
        _Error(d, "Unsupported profile/level");
    d->hsize = (hext << 12) | (d->hsize & 0xfff);
    d->vsize = (vext << 12) | (d->vsize & 0xfff);
    d->bitRate += rate << 18;
    d->vbvSize += vbv << 10;
}

void _sequenceDisplayExtension(mpeg_sys *d)
{
    _nextBit(d, 3);
    if (_nextBit(d, 1)) {
        _nextBit(d, 8);
        _nextBit(d, 8);
        d->matrixCoeff = _nextBit(d, 8);
    }
    d->dispHsize = _nextBit(d, 14);
    _nextBit(d, 1);
    d->dispVsize = _nextBit(d, 14);
}

void _sequenceScalableExtension(mpeg_sys *d) { _Error(d, "_sequenceScalableExtension() is not implemented"); }

void _unknown_extension(mpeg_sys *d) { _Error(d, "Unknown Extension"); }

void _pictureSpatialScalableExtension(mpeg_sys *d) { _Error(d, "_pictureSpatialScalableExtension is not supported"); }

void _pictureTemporalScalableExtension(mpeg_sys *d) { _Error(d, "_pictureTemporalScalableExtension is not supported"); }

int _defStopDMA(sceMpeg *mp, void *cb, void *data)
{
    sceIpuStopDMA(((mpeg_sys *)mp->sys)->dmaEnv);
    return 1;
}

int _defRestartDMA(sceMpeg *mp, void *cb, void *data)
{
    sceIpuRestartDMA(((mpeg_sys *)mp->sys)->dmaEnv);
    return 1;
}

void _sendDataToIPU(mpeg_sys *d, u_char *p, int size)
{
    u_int first = (u_int)(d->sendTag + 15) >> 4 << 4;
    u_long *tag = (u_long *)first;
    int intr;

    while (size > 0) {
        int n = size > 0xfff40 ? 0xfff40 : size;
        u_int id;
        u_int madr;

        size -= n;
        madr = (u_int)p & 0x0fffffff;
        id = size ? 3 : 0;
        *tag = ((u_long)madr << 32) | ((u_long)id << 28) | (u_long)(u_int)((n + 15) / 16);
        sync();
        p += n;
        tag += 2;
    }
    FlushCache(0);
    intr = DIntr();
    REG(D4_TADR) = first & 0x0fffffff;
    REG(D4_QWC) = 0;
    REG(D4_CHCR) = 0x105;
    if (intr)
        EIntr();
}

#define UNCACHED(p) (((p) & 0x0fffffff) | 0x20000000)

#ifdef NONMATCHING
/* 6 of 56: retail multiplies the block count by 384 three times, here it is done once. */
/* gives the frame, top and bottom pictures their memory: three areas, the bottom field in the second half */
void _initRefImages(u_int *f0, u_int *f1, u_int *f2, u_int *t0, u_int *t1, u_int *t2, u_int *b0, u_int *b1, u_int *b2,
                    u_int buf0, u_int buf1, u_int buf2, int width, int height)
{
    int half = width * height / 512 * 384;

    *f0 = UNCACHED(buf0);
    *f1 = UNCACHED(buf1);
    *f2 = UNCACHED(buf2);
    *t0 = UNCACHED(buf0);
    *t1 = UNCACHED(buf1);
    *t2 = UNCACHED(buf2);
    *b0 = UNCACHED(buf0 + half);
    *b1 = UNCACHED(buf1 + half);
    *b2 = UNCACHED(buf2 + half);
}
#endif

extern void _alalcFree(mpeg_alalc *a);
extern u_char *_alalcAlloc(mpeg_sys *d, mpeg_alalc *a, u_int size, u_int align);

/* the picture's size, and the memory for the reference pictures when it has changed */
#ifdef NONMATCHING
/* 150 of 170 aligned: retail computes the address of the last picture first. */
void _initSeq(sceMpeg *mp)
{
    mpeg_sys *d = mp->sys;
    int width;
    int height;

    if (!d->u860) {
        d->picCode = 3;
        d->progSeq = 1;
        d->chromaFormat = 1;
        d->progFrame = 1;
        d->framePredDct = 1;
        d->matrixCoeff = 5;
    }
    d->mbWidth = (d->hsize + 15) >> 4;
    d->mbHeight = d->u860 && !d->progSeq ? ((d->vsize + 31) >> 5) * 2 : (d->vsize + 15) >> 4;
    width = d->mbWidth * 16;
    height = d->mbHeight * 16;
    if (width != mp->width || height != mp->height) {
        u_int size;


        mp->height = height;
        mp->width = width;
        size = (u_int)(height * (width * 384)) >> 8;
        _alalcFree(&d->heap);
        d->u114 = (int)_alalcAlloc(d, &d->heap, size, 64);
        d->u118 = (int)_alalcAlloc(d, &d->heap, size, 64);
        d->u11C = (int)_alalcAlloc(d, &d->heap, size, 64);
        _initRefImages(&d->img[0], &d->img[1], &d->img[2], &d->img[3], &d->img[4], &d->img[5], &d->img[6], &d->img[7],
                       &d->img[8], d->u114, d->u118, d->u11C, width, height);
        _RefImageInit(&d->img[0], width, height);
        _RefImageInit(&d->img[1], width, height);
        _RefImageInit(&d->img[2], width, height);
        _RefImageInit(&d->img[3], width, height >> 1);
        _RefImageInit(&d->img[4], width, height >> 1);
        _RefImageInit(&d->img[5], width, height >> 1);
        _RefImageInit(&d->img[6], width, height >> 1);
        _RefImageInit(&d->img[7], width, height >> 1);
        _RefImageInit(&d->img[8], width, height >> 1);
    }
}
#endif
