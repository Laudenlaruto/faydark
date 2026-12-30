/* srs/_ipuSetMPEG1 ..: Sony SDK libmpeg: reading the bit stream through the IPU, the picture headers, the motion vectors. */

#include "mpeg_local.inc"

extern int _isDirty[10];        /* per IPU command: does it move the bit position */
extern u_int _showCount[16];    /* fields to show, by the picture's flags */

void _ipuSetMPEG1(int on)
{
    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x800000) | (on << 23);
}

int _dmVector(mpeg_sys *d)
{
    return _ipuVdec(d, 3);
}

void _dualPrimeVector(mpeg_sys *d, int out[2][2], int *dmv, int x, int y)
{
    if (d->picCode == 3) {
        if (d->topFirst) {
            out[0][0] = ((x + (x > 0)) >> 1) + dmv[0];
            out[0][1] = ((y + (y > 0)) >> 1) + dmv[1] - 1;
            out[1][0] = ((x * 3 + (x > 0)) >> 1) + dmv[0];
            out[1][1] = ((y * 3 + (y > 0)) >> 1) + dmv[1] + 1;
        } else {
            out[0][0] = ((x * 3 + (x > 0)) >> 1) + dmv[0];
            out[0][1] = ((y * 3 + (y > 0)) >> 1) + dmv[1] - 1;
            out[1][0] = ((x + (x > 0)) >> 1) + dmv[0];
            out[1][1] = ((y + (y > 0)) >> 1) + dmv[1] + 1;
        }
    } else {
        out[0][0] = ((x + (x > 0)) >> 1) + dmv[0];
        out[0][1] = ((y + (y > 0)) >> 1) + dmv[1];
        if (d->picCode == 1)
            out[0][1]--;
        else
            out[0][1]++;
    }
}

int _mbAddressIncrement(mpeg_sys *d)
{
    int total = 0;
    u_int code;
    int bits;
    int more;

    do {
        code = _ipuVdec(d, 0);
        switch (code) {
        case 34:
            more = 1;
            break;
        case 35:
            more = 1;
            total += 33;
            break;
        case 0:
            bits = _peepBit(d, 11);
            if (d->u860 && bits == 15) {
                _flushBuf(d, 11);
                more = 1;
            } else {
                _Error1(d, "Invalid macroblock_address_increment code(0x%08x)", code);
                d->mbError = 1;
                return 1;
            }
            break;
        default:
            total += code;
            more = 0;
            break;
        }
    } while (more);
    return total;
}

int _pictureData0(mpeg_sys *d)
{
    int n;
    int r;

    d->mcNo = 0;
    d->u82C = 0;
    n = d->mbWidth * d->mbHeight;
    if (d->picCode != 3)
        n >>= 1;
    do {
        r = _slice0(d, n);
    } while (r == 1 || r == 3);
    _waitIpuIdle(d);
    if (!_waitBdecOut(d)) {
        if (d->abort)
            return 4;
        r = 2;
    }
    while ((REG(D9_CHCR) >> 8) & 1)
        ;
    if (r == 0)
        _doMC(d, d->mcNo == 0);
    if (r == 1 || r == 2)
        _Error(d, "= Skip to the next picture =");
    return r == 0;
}

int _sliceA0(mpeg_sys *d, int unused, int *address, int *increment, int pmv[2][2][2])
{
    u_int code;
    int row;
    int inc;

    d->mbError = 0;
    _nextStartCode(d);
    code = _peepBit(d, 32);
    if (code < 0x101 || code > 0x1AF) {
        _Error1(d, "slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    _flushBuf(d, 32);
    row = _sliceB(d);
    inc = _mbAddressIncrement(d);
    *increment = inc;
    if (d->mbError) {
        _Error(d, "_sliceA0(): error happens");
        return 1;
    }
    *address = ((row << 7) + (code & 0xff) - 1) * d->mbWidth + inc - 1;
    *increment = 1;
    d->u1C8 = 1;
    pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    return 0;
}

int _skipMB0(mpeg_sys *d, int pmv[2][2][2], int *motionType, int *fieldSelect, int *mbType)
{
    int r = 1;

    d->mc[d->mcNo].skipped = 1;
    d->u1C8 = 1;
    if (d->picType == 2)
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    if (d->picCode == 3) {
        *motionType = 2;
    } else {
        *motionType = 1;
        fieldSelect[0] = fieldSelect[1] = d->picCode == 2;
    }
    if (d->picType == 1) {
        _Error(d, "skiped macroblock in I picure is not allowed");
        r = 0;
    }
    *mbType &= ~1;
    return r;
}

void _decode_motion_vector(int *pred, int rsize, int code, int residual, int fullPel)
{
    int lim = 16 << rsize;
    int vec = fullPel ? *pred >> 1 : *pred;

    if (code > 0) {
        vec += ((code - 1) << rsize) + residual + 1;
        if (vec >= lim)
            vec -= lim * 2;
    } else if (code < 0) {
        vec -= ((-code - 1) << rsize) + residual + 1;
        if (vec < -lim)
            vec += lim * 2;
    }
    *pred = fullPel ? vec << 1 : vec;
}

void _motionVector(mpeg_sys *d, int *pmv, int *dmv, int hsize, int vsize, int dual, int half, int fullPel)
{
    int code;
    int residual;

    code = _ipuVdec(d, 2);
    residual = (hsize && code) ? _nextBit(d, hsize) : 0;
    _decode_motion_vector(&pmv[0], hsize, code, residual, fullPel);
    if (dual)
        dmv[0] = _dmVector(d);
    code = _ipuVdec(d, 2);
    residual = (vsize && code) ? _nextBit(d, vsize) : 0;
    if (half)
        pmv[1] >>= 1;
    _decode_motion_vector(&pmv[1], vsize, code, residual, fullPel);
    if (half)
        pmv[1] <<= 1;
    if (dual)
        dmv[1] = _dmVector(d);
}

void _motionVectors(mpeg_sys *d, int pmv[2][2][2], int *dmv, int select[2][2], int s, int count, int format, int hsize,
                    int vsize, int dual, int half)
{
    if (count == 1) {
        if (format == 0 && !dual)
            select[1][s] = select[0][s] = _nextBit(d, 1);
        _motionVector(d, pmv[0][s], dmv, hsize, vsize, dual, half, 0);
        pmv[1][s][0] = pmv[0][s][0];
        pmv[1][s][1] = pmv[0][s][1];
    } else {
        select[0][s] = _nextBit(d, 1);
        _motionVector(d, pmv[0][s], dmv, hsize, vsize, dual, half, 0);
        select[1][s] = _nextBit(d, 1);
        _motionVector(d, pmv[1][s], dmv, hsize, vsize, dual, half, 0);
    }
}

/* command and note whether it moves the bit position */
static inline void send_command(mpeg_sys *d, u_int cmd)
{
    REG(IPU_CMD) = cmd;
    d->dirty = _isDirty[cmd >> 28];
}

void _sendIpuCommand(mpeg_sys *d, u_int cmd)
{
    send_command(d, cmd);
}

#define IPU_BUSY() ((REG(IPU_CTRL) & 0x80004000) == 0x80000000)

static inline void stop_dma(void)
{
    int intr = DIntr();

    REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
    REG(D4_CHCR) = 0;
    REG(D3_CHCR) = 0;
    REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
    if (intr)
        EIntr();
    REG(D3_QWC) = 0;
    REG(D4_QWC) = 0;
    REG(IPU_CTRL) = 0x40000000;
}

void _waitIpuIdle(mpeg_sys *d)
{
    int n = 0;

    while (IPU_BUSY()) {
        if (d->abort) {
            stop_dma();
            break;
        }
        if (n++ > 5000) {
            _dispatchMpegCbNodata(d->mp);
            n = 0;
        }
    }
}

long _waitIpuIdle64(mpeg_sys *d)
{
    int n = 0;
    long v;

    while ((v = *(volatile long *)IPU_CMD) < 0 && !(REG(IPU_CTRL) & 0x4000)) {
        if (d->abort) {
            stop_dma();
            break;
        }
        if (n++ > 5000) {
            _dispatchMpegCbNodata(d->mp);
            n = 0;
        }
    }
    return v;
}

static inline void wait_idle(mpeg_sys *d)
{
    int n = 0;

    while (IPU_BUSY() && !d->abort) {
        if (n++ > 5000) {
            _dispatchMpegCbNodata(d->mp);
            n = 0;
        }
    }
}

u_int _peepBit(mpeg_sys *d, int n)
{
    if (d->dirty || d->bitLeft < n) {
        wait_idle(d);
        send_command(d, 0x40000000);
        d->bitBuf = _waitIpuIdle64(d);
        d->bitLeft = 32;
    }
    return d->bitBuf >> (32 - n);
}

void _flushBuf(mpeg_sys *d, int n)
{
    wait_idle(d);
    send_command(d, n | 0x40000000);
    d->bitBuf = _waitIpuIdle64(d);
    d->bitLeft = 32;
}

u_int _nextBit(mpeg_sys *d, int n)
{
    u_int r;

    wait_idle(d);
    if (d->dirty || d->bitLeft < n) {
        send_command(d, 0x40000000);
        d->bitBuf = _waitIpuIdle64(d);
    }
    r = d->bitBuf >> (32 - n);
    d->bitLeft = 32;
    send_command(d, n | 0x40000000);
    d->bitBuf = _waitIpuIdle64(d);
    return r;
}

void _nextStartCode(mpeg_sys *d)
{
    int n;

    _waitIpuIdle(d);
    n = -(REG(IPU_BP) & 7) & 7;
    if (n)
        _flushBuf(d, n);
    while (_peepBit(d, 24) != 1 && !d->abort)
        _flushBuf(d, 8);
}

int _sliceB(mpeg_sys *d)
{
    d->quantScale = _nextBit(d, 5);
    if (_nextBit(d, 1)) {
        _nextBit(d, 1);
        _flushBuf(d, 7);
        _extrainfo(d);
    }
    return 0;
}

/* reads on to the next picture; its type, 0 at the end of the sequence, -1 when stopped */
int _nextHeader(mpeg_sys *d)
{
    sceMpegCbData cb;

    while (1) {
        if (d->abort)
            return -1;
        _nextStartCode(d);
        switch (_nextBit(d, 32)) {
        case 0x1B3:
            _sequenceHeader(d);
            break;
        case 0x1B8:
            _groupOfPicturesHeader(d);
            break;
        case 0x100:
            _pictureHeader(d);
            cb.type = 5;
            cb.pts = -1;
            cb.dts = -1;
            _dispatchMpegCallback(d->mp, &cb);
            d->nextPts = cb.pts;
            d->nextDts = cb.dts;
            return d->picType;
        case 0x1B7:
            return 0;
        }
    }
}

void _pictureHeader(mpeg_sys *d)
{
    int ref;

    ref = _nextBit(d, 10);
    d->picType = _nextBit(d, 3);
    _nextBit(d, 16);
    if (d->picType == 2 || d->picType == 3) {
        d->fullPelF = _nextBit(d, 1);
        d->fcodeF = _nextBit(d, 3);
    }
    if (d->picType == 3) {
        d->fullPelB = _nextBit(d, 1);
        d->fcodeB = _nextBit(d, 3);
    }
    _extrainfo(d);
    _extensionAndUserData(d);
    _updateTempTackData(d, ref);
}

extern void _sequenceExtension(mpeg_sys *d);
extern void _sequenceDisplayExtension(mpeg_sys *d);
extern void _quantMatrixExtension(mpeg_sys *d);
extern void _copyrightExtension(mpeg_sys *d);
extern void _sequenceScalableExtension(mpeg_sys *d);
extern void _pictureDisplayExtension(mpeg_sys *d);
extern void _pictureCodingExtension(mpeg_sys *d);
extern void _pictureSpatialScalableExtension(mpeg_sys *d);
extern void _pictureTemporalScalableExtension(mpeg_sys *d);
extern void _unknown_extension(mpeg_sys *d);

void _extensionAndUserData(mpeg_sys *d)
{
    void (*ext[11])(mpeg_sys *) = {
        _unknown_extension, _sequenceExtension, _sequenceDisplayExtension, _quantMatrixExtension, _copyrightExtension,
        _sequenceScalableExtension, _unknown_extension, _pictureDisplayExtension, _pictureCodingExtension,
        _pictureSpatialScalableExtension, _pictureTemporalScalableExtension
    };
    u_int code;
    u_int id;

    _nextStartCode(d);
    while ((code = _peepBit(d, 32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            _flushBuf(d, 32);
            id = _nextBit(d, 4);
            id = 10 < id ? 0 : id;
            ext[id](d);
            _nextStartCode(d);
        } else {
            _flushBuf(d, 32);
            _nextStartCode(d);
        }
    }
}

void _pictureCodingExtension(mpeg_sys *d)
{
    d->fcode[0][0] = _nextBit(d, 4);
    d->fcode[0][1] = _nextBit(d, 4);
    d->fcode[1][0] = _nextBit(d, 4);
    d->fcode[1][1] = _nextBit(d, 4);
    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x30000) | (_nextBit(d, 2) << 16);
    d->picCode = _nextBit(d, 2);
    if (d->picStruct == 0)
        d->picStruct = d->picCode;
    d->topFirst = _nextBit(d, 1);
    d->framePredDct = _nextBit(d, 1);
    d->concealMv = _nextBit(d, 1);
    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x400000) | (_nextBit(d, 1) << 22);
    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x200000) | (_nextBit(d, 1) << 21);
    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x100000) | (_nextBit(d, 1) << 20);
    d->repeatFirst = _nextBit(d, 1);
    _nextBit(d, 1);
    d->progFrame = _nextBit(d, 1);
    if (_nextBit(d, 1)) {
        _nextBit(d, 1);
        _nextBit(d, 3);
        _nextBit(d, 1);
        _nextBit(d, 7);
        _nextBit(d, 8);
    }
}

void _extrainfo(mpeg_sys *d)
{
    while (_nextBit(d, 1))
        _flushBuf(d, 8);
}

void _updateTempTackData(mpeg_sys *d, int ref)
{
    int wrapped = 0;
    int last = 0;

    if (d->picType != 3) {
        if (ref != last) {
            if (ref < last)
                wrapped = d->u86C == 0;
            d->u86C = 0;
            last = ref;
        }
    }
    d->tempRef = d->u864 + ref;
    if (wrapped && last >= ref)
        d->tempRef += 1024;
    d->u868 = d->u868 < d->tempRef ? d->tempRef : d->u868;
}

void _groupOfPicturesHeader(mpeg_sys *d)
{
    d->brokenLink = 0;
    d->u86C = 1;
    d->u864 = d->u868 + 1;
    _nextBit(d, 1);
    _nextBit(d, 5);
    _nextBit(d, 6);
    _nextBit(d, 1);
    _nextBit(d, 6);
    _nextBit(d, 6);
    d->closedGop = _nextBit(d, 1);
    d->brokenGop = _nextBit(d, 1);
    _extensionAndUserData(d);
}

void _quantMatrixExtension(mpeg_sys *d)
{
    d->loadIntraQM = _nextBit(d, 1);
    if (d->loadIntraQM) {
        _waitIpuIdle(d);
        _sendIpuCommand(d, 0x50000000);
        _waitIpuIdle(d);
    }
    d->loadInterQM = _nextBit(d, 1);
    if (d->loadInterQM) {
        _waitIpuIdle(d);
        _sendIpuCommand(d, 0x58000000);
        _waitIpuIdle(d);
    }
    if (_nextBit(d, 1))
        _Error(d, "load_chroma_intra_quantizer_matrix == 1");
    if (_nextBit(d, 1))
        _Error(d, "load_chroma_non_intra_quantizer_matrix == 1");
}

void _pictureDisplayExtension(mpeg_sys *d)
{
    int n;
    int i;

    if (d->progSeq) {
        if (d->repeatFirst)
            n = d->topFirst ? 3 : 2;
        else
            n = 1;
    } else {
        if (d->picCode != 3)
            n = 1;
        else
            n = d->repeatFirst ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        d->centerH[i] = _nextBit(d, 16);
        _nextBit(d, 1);
        d->centerV[i] = _nextBit(d, 16);
        _nextBit(d, 1);
    }
}

void _copyrightExtension(mpeg_sys *d)
{
    _nextBit(d, 1);
    _nextBit(d, 8);
    _nextBit(d, 1);
    _nextBit(d, 7);
    _nextBit(d, 1);
    _nextBit(d, 20);
    _nextBit(d, 1);
    _nextBit(d, 22);
    _nextBit(d, 1);
    _nextBit(d, 22);
}

int _decPicture(mpeg_sys *d)
{
    mpeg_img *img;
    int r;

    if (d->picCode == 3 && d->field) {
        _Error(d, "odd number of field pictures");
        d->field = 0;
    }
    switch (d->picCode) {
    case 3:
        img = d->ref[0][2];
        break;
    case 1:
        img = d->ref[1][2];
        break;
    case 2:
        img = d->ref[2][2];
        break;
    default:
        img = d->ref[0][2];
        _Error(d, "unknown picture sutructure");
        break;
    }
    r = _pictureData0(d);
    if (r)
        img->used = 1;
    return r;
}

void _outputFrame(mpeg_sys *d, int frame, int count)
{
    if (count) {
        if (d->picCode == 3) {
            _dispRefImage(d, d->picType == 3 ? d->ref[0][3] : d->ref[0][0], frame - 1);
        } else {
            mpeg_img *top;
            mpeg_img *bottom;

            if (d->picType == 3) {
                top = d->ref[1][3];
                bottom = d->ref[2][3];
            } else {
                top = d->ref[1][0];
                bottom = d->ref[2][0];
            }
            _dispRefImageField(d, top, bottom, frame - 1);
        }
    }
    if (d->ptmSet == 1)
        d->ptmSet = 2;
}

int _isOutSizeOK(mpeg_sys *d, mpeg_img *img)
{
    char buf[256];
    int ok;

    if (d->outy) {
        ok = d->outx >= img->width && d->outy >= img->height;
    } else {
        ok = d->mbcount >= img->mbWidth * img->mbHeight;
    }
    if (!ok) {
        sprintf(buf, "Too small buffer size for %dx%d picture\n", img->width, img->height);
        _Error(d, buf);
    }
    return ok;
}

void _markOutput(mpeg_sys *d)
{
    if (d->started != 2) {
        d->started = 2;
        d->frameBase = d->frameNo;
    }
    d->gotPic = 1;
}

void _getPtsDtsFlags(mpeg_sys *d, mpeg_img *img, long *pts, long *dts, u_long *flags)
{
    if (d->ptsGapSet && img->pts < 0 && d->u098 >= 0) {
        int base = d->u098;
        int count = d->u0A0;
        int odd = d->u0A8;
        long gap = d->ptsGap;
        long lsb = count & 1;
        long gapLsb = gap & 1;
        int half = lsb & (odd & 1) & gapLsb;

        *pts = base + ((int)((gap * count) >> 1) + half);
        if (lsb & d->ptsGap)
            d->u0A8 = odd + 1;
    } else {
        *pts = img->pts;
    }
    if (d->ptmSet == 2 && d->ptm >= 0) {
        *pts = d->ptm;
        d->ptm = -1;
        d->ptmSet = 0;
    }
    *dts = img->dts;
    *flags = (u_long)img->flags[2] << 8 | (u_long)img->flags[3] << 7 | (u_long)img->flags[4] << 6 | (u_long)img->flags[5] << 5
             | (u_long)img->flags[1] << 3 | (u_long)img->flags[0];
}

void _dispRefImage(mpeg_sys *d, mpeg_img *img, int count)
{
    _getPtsDtsFlags(d, img, &d->mp->pts, &d->mp->dts, &d->mp->flags);
    d->u098 = d->mp->pts;
    d->u0A0 = _showCount[(int)(d->mp->flags >> 5) & 0xf];
    d->dispWidth = img->dispWidth;
    d->dispHeight = img->dispHeight;
    d->centerOff[0] = img->centerOff[0];
    d->centerOff[1] = img->centerOff[1];
    d->centerOff[2] = img->centerOff[2];
    d->centerOff[3] = img->centerOff[3];
    d->centerOff[4] = img->centerOff[4];
    d->centerOff[5] = img->centerOff[5];
    if (_isOutSizeOK(d, img) && img->used == 1) {
        if (d->rgb)
            _csc_storeRefImage(d, img);
        else
            _cpr8(d, img);
        _markOutput(d);
    }
}

void _dispRefImageField(mpeg_sys *d, mpeg_img *top, mpeg_img *bottom, int count)
{
    mpeg_img *first;
    mpeg_img *second;
    int order = 0;

    if (d->picCode == 2) {
        first = top;
        second = bottom;
        order = 0x40;
    } else {
        first = bottom;
        second = top;
    }
    _getPtsDtsFlags(d, first, &d->mp->pts, &d->mp->dts, &d->mp->flags);
    d->u098 = d->mp->pts;
    d->u0A0 = 1;
    _getPtsDtsFlags(d, second, &d->mp->pts2, &d->mp->dts2, &d->mp->flags2);
    d->u098 = d->mp->pts2;
    d->u0A0 = 1;
    d->mp->flags |= order;
    d->mp->flags2 |= order;
    d->dispWidth = first->dispWidth;
    d->dispHeight = first->dispHeight;
    d->centerOff[0] = first->centerOff[0];
    d->centerOff[1] = second->centerOff[1];
    d->centerOff[3] = first->centerOff[3];
    d->centerOff[4] = second->centerOff[4];
    if (_isOutSizeOK(d, top) && top->used == 1 && bottom->used == 1) {
        top->mbHeight *= 2;
        if (d->rgb)
            _csc_storeRefImage(d, top);
        else
            _cpr8(d, top);
        top->mbHeight >>= 1;
        _markOutput(d);
    }
}

/* Waits until the tags are written: C has no word for the instruction. */
static inline void sync(void)
{
    asm volatile("sync");
}

/* sends the picture blocks a macroblock refers to into the scratchpad */
void dmaRefImage(mpeg_sys *d)
{
    static u_long _sprtagdata[64] __attribute__((aligned(64)));
    u_long *tag = (u_long *)(((u_int)_sprtagdata & 0x0fffffff) | 0x20000000);
    int n = d->mc[d->mcNo].count;
    int i = 0;
    int intr;

    if (n > 0) {
        do {
            u_int dst;
            u_long id;

            tag[0] = ((u_long)((u_int)d->mc[d->mcNo].src[i] & 0x0fffffff) << 32) | 0x30000030;
            dst = (u_int)d->mc[d->mcNo].src2[i];
            id = i == n - 1 ? 0 : 3;
            tag[2] = ((u_long)(dst & 0x0fffffff) << 32) | (id << 28) | 0x30;
            tag += 4;
            i++;
        } while (i < n);
    }
    intr = DIntr();
    sync();
    REG(D9_SADR) = (u_int)d->mc[d->mcNo].spr;
    REG(D9_TADR) = (u_int)_sprtagdata;
    REG(D9_QWC) = 0;
    REG(D9_CHCR) = 0x105;
    if (intr)
        EIntr();
}

void receiveDataFromIPU(void *p, int size)
{
    int intr = DIntr();

    REG(D3_MADR) = ((u_int)p & 0x0fffffff) | 0x80000000;
    REG(D3_QWC) = size >> 4;
    REG(D3_CHCR) = 0x100;
    if (intr)
        EIntr();
}

typedef int mv_t[2][2][2];

extern void (*_rix[8])(mpeg_block *), (*_ri0[8])(mpeg_block *);
extern void _copyRefImage(u_char *out, u_char *in);
extern void _copyAddRefImage(u_char *out, u_char *pred, u_char *diff);
void _getAllRefs(mpeg_sys *d, int x, int y, int mbType, int motionType, mv_t pmv, int sel[2][2], int *dmv);
void _getRef0(mpeg_sys *d, mpeg_img *img, int srcField, int dstField, int yoff, int height, int x, int y, int mvx, int mvy,
              int field, int average);

void dmaRefImage(mpeg_sys *d);

#define IPU_TOP 0x10002030
#define D8_CHCR 0x1000D000
#define D8_MADR 0x1000D010
#define D8_QWC 0x1000D020
#define D8_SADR 0x1000D080
#define D9_MADR 0x1000D410

int _motionComp0(mpeg_sys *d, int address, int increment, int mbType, int motionType, mv_t pmv, int sel[2][2], int *dmv)
{
    int intra = mbType & 1;
    int col = address % d->mbWidth;
    int row = address / d->mbWidth;
    int x = col * 16;
    int y = row * 16;
    mpeg_img *img;

    if (intra) {
        while ((REG(D9_CHCR) >> 8) & 1)
            ;
        d->mc[d->mcNo].predicted = 0;
    } else {
        if (motionType < 1 || motionType > 3) {
            _Error1(d, "Invalid modion type -- ignored(%d)", motionType);
            d->mbError = 1;
            return 0;
        }
        _getAllRefs(d, x, y, mbType, motionType, pmv, sel, dmv);
        while ((REG(D9_CHCR) >> 8) & 1)
            ;
        dmaRefImage(d);
        d->mc[d->mcNo].predicted = 1;
    }
    if (increment == 1 && (mbType & 2))
        d->mc[d->mcNo].coded = 1;
    else
        d->mc[d->mcNo].coded = 0;
    d->mc[d->mcNo].intra = intra;
    if (d->picCode == 3) {
        d->mc[d->mcNo].dest = (u_char *)d->ref[0][2]->data + (col * d->ref[0][2]->mbHeight + row) * 384;
    } else {
        img = d->picCode == 2 ? d->ref[2][2] : d->ref[1][2];
        d->mc[d->mcNo].dest = (u_char *)img->data + (col * img->mbHeight + row) * 384;
    }
    return 1;
}

/* finds the blocks a macroblock is predicted from: forward and dual prime first, then backward, which is averaged with them */
void _getAllRefs(mpeg_sys *d, int x, int y, int mbType, int motionType, mv_t pmv, int sel[2][2], int *dmv)
{
    int average = 0;
    int cur = 1;

    d->mc[d->mcNo].count = 0;
    if ((mbType & 8) || d->picType == 2) {
        int v[2][2];

        if (d->picCode == 3) {
            if (motionType == 2 || !(mbType & 8)) {
                _getRef0(d, d->ref[0][0], 0, 0, 0, 16, x, y, pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motionType == 1) {
                _getRef0(d, d->ref[0][0], sel[0][0], 0, 0, 8, x, y, pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(d, d->ref[0][0], sel[1][0], 1, 0, 8, x, y, pmv[1][0][0], pmv[1][0][1] >> 1, 1, 0);
            } else if (motionType == 3) {
                _dualPrimeVector(d, v, dmv, pmv[0][0][0], pmv[0][0][1] >> 1);
                _getRef0(d, d->ref[0][0], 0, 0, 0, 8, x, y, pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(d, d->ref[0][0], 1, 0, 0, 8, x, y, v[0][0], v[0][1], 1, 1);
                _getRef0(d, d->ref[0][0], 1, 1, 0, 8, x, y, pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(d, d->ref[0][0], 0, 1, 0, 8, x, y, v[1][0], v[1][1], 1, 1);
            } else {
                _Error1(d, "(a) invalid motion_type(%d)-0", motionType);
            }
        } else {
            int bottom = d->picCode == 2;
            mpeg_img *ref[2][2];

            ref[0][0] = d->ref[1][0];
            ref[0][1] = d->ref[2][0];
            ref[1][0] = d->ref[1][1];
            ref[1][1] = d->ref[2][1];
            if (d->picType == 2 && d->field && bottom != sel[0][0])
                cur = 1;
            else
                cur = 0;
            if (motionType == 1 || !(mbType & 8)) {
                _getRef0(d, ref[cur][sel[0][0]], 0, 0, 0, 16, x, y, pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motionType == 2) {
                _getRef0(d, ref[cur][sel[0][0]], 0, 0, 0, 8, x, y, pmv[0][0][0], pmv[0][0][1], 0, 0);
                if (d->picType == 2 && d->field && bottom != sel[1][0])
                    cur = 1;
                else
                    cur = 0;
                _getRef0(d, ref[cur][sel[1][0]], 0, 0, 8, 8, x, y, pmv[1][0][0], pmv[1][0][1], 0, 0);
            } else if (motionType == 3) {
                if (d->field)
                    cur = 1;
                else
                    cur = 0;
                _dualPrimeVector(d, v, dmv, pmv[0][0][0], pmv[0][0][1]);
                _getRef0(d, ref[0][bottom], 0, 0, 0, 16, x, y, pmv[0][0][0], pmv[0][0][1], 0, 0);
                _getRef0(d, ref[cur][!bottom], 0, 0, 0, 16, x, y, v[0][0], v[0][1], 0, 1);
            } else {
                _Error1(d, "(b) invalid motion_type(%d)-1", motionType);
            }
        }
        average = 1;
    }
    if (mbType & 4) {
        if (d->picCode == 3) {
            cur = 1;
            if (motionType == 2) {
                _getRef0(d, d->ref[0][1], 0, 0, 0, 16, x, y, pmv[0][1][0], pmv[0][1][1], 0, average);
            } else {
                _getRef0(d, d->ref[0][1], sel[0][1], 0, 0, 8, x, y, pmv[0][1][0], pmv[0][1][1] >> 1, cur, average);
                _getRef0(d, d->ref[0][1], sel[1][1], 1, 0, 8, x, y, pmv[1][1][0], pmv[1][1][1] >> 1, cur, average);
            }
        } else {
            if (motionType == 1) {
                _getRef0(d, sel[0][1] ? d->ref[2][1] : d->ref[1][1], 0, 0, 0, 16, x, y, pmv[0][1][0], pmv[0][1][1], 0, average);
            } else if (motionType == 2) {
                _getRef0(d, sel[0][1] ? d->ref[2][1] : d->ref[1][1], 0, 0, 0, 8, x, y, pmv[0][1][0], pmv[0][1][1], 0, average);
                _getRef0(d, sel[1][1] ? d->ref[2][1] : d->ref[1][1], 0, 0, 8, 8, x, y, pmv[1][1][0], pmv[1][1][1], 0, average);
            } else {
                _Error1(d, "(c) invalid motion_type(%d)-2", motionType);
            }
        }
    }
}

/* describes one prediction for the block functions: where it lies in the reference picture and in the output, luma then chroma */
void _getRef0(mpeg_sys *d, mpeg_img *img, int srcField, int dstField, int yoff, int height, int x, int y, int mvx, int mvy,
              int field, int average)
{
    int n;
    mpeg_block *l;
    mpeg_block *c;
    u_char *out;
    int luma;
    int block;
    int px;
    int py;
    int bx;
    int by;
    int cbx;
    int cby;
    int cmx;
    int cmy;
    int fx;
    int fy;
    int h;
    u_char *in;
    u_char *cin;
    int yoff2;
    int height2;
    int chroma;

    n = d->mc[d->mcNo].count;
    l = &d->mc[d->mcNo].luma[n];
    c = &d->mc[d->mcNo].chroma[n];
    out = d->sprPred;

    px = (mvx >> 1) + x;
    if (field)
        py = ((mvy >> 1) << 1) + srcField + yoff + y;
    else
        py = (mvy >> 1) + srcField + yoff + y;
    bx = px >> 4;
    by = py >> 4;
    block = bx * img->mbHeight + by;
    py -= by << 4;
    fx = mvx & 1;
    fy = mvy & 1;
    l->x = px - (bx << 4);
    l->out = &out[(dstField + yoff) << 5];
    if (fy) {
        if (py + (height << field) >= 16) {
            h = (16 >> field) - (py >> field) - 1;
            l->rows = h;
            l->rows2 = height - h;
        } else {
            l->rows = height;
            l->rows2 = 0;
        }
    } else {
        if (py + (height << field) > 16) {
            h = (16 >> field) - (py >> field);
            l->rows = h;
            l->rows2 = height - h;
        } else {
            l->rows = height;
            l->rows2 = 0;
        }
    }
    in = d->mc[d->mcNo].spr + n * 1536;
    l->in = &in[py << 4];
    l->in2 = &in[(py << 4) + 768];
    l->step = 16 << field;
    luma = (average << 2) | (fx << 1) | fy;

    cmx = mvx / 2;
    cmy = mvy / 2;
    yoff2 = yoff >> 1;
    height2 = height >> 1;
    px = (cmx >> 1) + (x >> 1);
    if (field)
        py = ((cmy >> 1) << 1) + srcField + yoff2 + (y >> 1);
    else
        py = (cmy >> 1) + srcField + yoff2 + (y >> 1);
    cbx = px >> 3;
    cby = py >> 3;
    py -= cby << 3;
    fx = cmx & 1;
    fy = cmy & 1;
    c->x = px - (cbx << 3);
    c->out = &out[((dstField + yoff2) << 4) + 512];
    if (fy) {
        if (py + (height2 << field) >= 8) {
            h = (8 >> field) - (py >> field) - 1;
            c->rows = h;
            c->rows2 = height2 - h;
        } else {
            c->rows = height2;
            c->rows2 = 0;
        }
    } else {
        if (py + (height2 << field) > 8) {
            h = (8 >> field) - (py >> field);
            c->rows = h;
            c->rows2 = height2 - h;
        } else {
            c->rows = height2;
            c->rows2 = 0;
        }
    }
    cin = in + ((cbx - bx) * 2 + (cby - by)) * 384;
    c->in = &cin[(py << 3) + 256];
    c->in2 = &cin[(py << 3) + 1024];
    c->step = 8 << field;
    chroma = (average << 2) | (fx << 1) | fy;

    d->mc[d->mcNo].src[n] = (u_char *)img->data + block * 384;
    d->mc[d->mcNo].src2[n] = (u_char *)img->data + (block + img->mbHeight) * 384;
    d->mc[d->mcNo].lumaFunc[n] = _rix[luma];
    d->mc[d->mcNo].chromaFunc[n] = _ri0[chroma];
    d->mc[d->mcNo].count++;
}

void _doMC(mpeg_sys *d, int no)
{
    int i;

    if (d->mc[no].predicted) {
        for (i = 0; i < d->mc[no].count; i++) {
            d->mc[no].lumaFunc[i](&d->mc[no].luma[i]);
            d->mc[no].chromaFunc[i](&d->mc[no].chroma[i]);
        }
    }
    if (d->mc[no].intra && d->mc[no].skipped)
        _Error(d, "intra && skip MB");
    if (d->mc[no].intra)
        _copyRefImage(d->mc[no].dest, d->mc[no].sprOut);
    else if (d->mc[no].skipped)
        _copyRefImage(d->mc[no].dest, d->sprPred);
    else
        _copyAddRefImage(d->mc[no].dest, d->sprPred, d->mc[no].sprOut);
}

/* waits until the IPU has given out the last block; 0 after an error */
int _waitBdecOut(mpeg_sys *d)
{
    int ok = 1;
    long top;
    u_int bp;
    int intr;
    sceMpegCbData cb;
    sceMpegCbData cb2;

    _waitIpuIdle(d);
    while (REG(D3_QWC) && !(REG(IPU_CTRL) & 0x4000)) {
        if (!REG(D4_QWC) && !(REG(D4_CHCR) & 0x100)) {
            cb.type = 1;
            _dispatchMpegCallback(d->mp, &cb);
        }
        if (d->abort) {
            stop_dma();
            return 0;
        }
    }
    bp = REG(IPU_BP);
    top = *(long *)IPU_TOP;
    d->bitBuf = top;
    d->bitLeft = top < 0 ? ((bp & 0x1f) ? 32 - (bp & 0x1f) : 0) : 32;
    if (REG(IPU_CTRL) & 0x4000) {
        _Error(d, "Error code detected(BDEC)");
        cb2.type = 2;
        _dispatchMpegCallback(d->mp, &cb2);
        REG(IPU_CTRL) = 0x40000000;
        cb2.type = 3;
        _dispatchMpegCallback(d->mp, &cb2);
        intr = DIntr();
        REG(D_ENABLEW) = REG(D_ENABLER) | 0x10000;
        REG(D3_CHCR) = 0;
        REG(D_ENABLEW) = REG(D_ENABLER) & ~0x10000;
        if (intr)
            EIntr();
        ok = 0;
        REG(D3_QWC) = 0;
    }
    return ok;
}

int _decMB0(mpeg_sys *d, int *mbType, int *motionType, int *dctType, mv_t pmv, int sel[2][2], int *dmv);

int _slice0(mpeg_sys *d, int total)
{
    mv_t pmv;
    int sel[2][2];
    int dmv[2];
    int address = 0;
    int increment = 0;
    int mbType;
    int motionType;
    int dctType;
    int r;

    r = _sliceA0(d, total, &address, &increment, pmv);
    if (r)
        return r;
    d->mbError = 0;
    while (1) {
        if (address >= total)
            return 0;
        d->mc[d->mcNo].skipped = 0;
        if (!_waitBdecOut(d))
            return !d->abort ? 2 : 4;
        if (increment == 0) {
            if (!_peepBit(d, 23) || d->mbError) {
                d->mbError = 0;
                return 3;
            }
            increment = _mbAddressIncrement(d);
            if (d->mbError) {
                d->mbError = 0;
                return 1;
            }
        }
        if (address >= total) {
            _Error(d, "Too many macroblocks in picture");
            return 2;
        }
        if (increment == 1) {
            if (!_decMB0(d, &mbType, &motionType, &dctType, pmv, sel, dmv)) {
                d->mbError = 0;
                return 1;
            }
        } else {
            if (!_skipMB0(d, pmv, &motionType, sel, &mbType)) {
                d->mbError = 0;
                return 2;
            }
        }
        if (!_motionComp0(d, address, increment, mbType, motionType, pmv, sel, dmv)) {
            d->mbError = 0;
            return 2;
        }
        if (address)
            _doMC(d, d->mcNo ^ 1);
        address++;
        d->mcNo ^= 1;
        increment--;
    }
}

int _decMB0(mpeg_sys *d, int *mbType, int *motionType, int *dctType, mv_t pmv, int sel[2][2], int *dmv)
{
    int count;
    int frame;
    int dual;
    int half;

    REG(IPU_CTRL) = (REG(IPU_CTRL) & ~0x7000000) | (d->picType << 24);
    *mbType = _ipuVdec(d, 1);
    if (*mbType == 0) {
        _Error(d, "Invalid macroblock_type code: 0");
        d->mbError = 1;
        return 0;
    }
    if (*mbType & 0xc) {
        if (d->picCode == 3 && d->framePredDct)
            *motionType = 2;
        else
            *motionType = _nextBit(d, 2);
    } else if ((*mbType & 1) && d->concealMv) {
        *motionType = d->picCode == 3 ? 2 : 1;
    }
    if (d->picCode == 3) {
        count = *motionType == 1 ? 2 : 1;
        frame = *motionType == 2;
    } else {
        count = *motionType == 2 ? 2 : 1;
        frame = 0;
    }
    dual = *motionType == 3;
    half = !frame && d->picCode == 3;
    *dctType = (d->picCode == 3 && !d->framePredDct && (*mbType & 3)) ? _nextBit(d, 1) : 0;
    if (*mbType & 0x10)
        d->quantScale = _nextBit(d, 5);
    if ((*mbType & 8) || ((*mbType & 1) && d->concealMv)) {
        if (d->u860)
            _motionVectors(d, pmv, dmv, sel, 0, count, frame, d->fcode[0][0] - 1, d->fcode[0][1] - 1, dual, half);
        else
            _motionVector(d, pmv[0][0], dmv, d->fcodeF - 1, d->fcodeF - 1, 0, 0, d->fullPelF);
    }
    if (d->mbError)
        return 0;
    if (*mbType & 4) {
        if (d->u860)
            _motionVectors(d, pmv, dmv, sel, 1, count, frame, d->fcode[1][0] - 1, d->fcode[1][1] - 1, 0, half);
        else
            _motionVector(d, pmv[0][1], dmv, d->fcodeB - 1, d->fcodeB - 1, 0, 0, d->fullPelB);
    }
    if (d->mbError)
        return 0;
    if ((*mbType & 1) && d->concealMv)
        _flushBuf(d, 1);
    if (*mbType & 3) {
        receiveDataFromIPU(d->mc[d->mcNo].sprOut, 768);
        _waitIpuIdle(d);
        _sendIpuCommand(d, 0x20000000 | ((*mbType & 1) << 27) | (d->u1C8 << 26) | (*dctType << 25) | (d->quantScale << 16));
    } else {
        d->mc[d->mcNo].skipped = 1;
    }
    d->u1C8 = 0;
    if (d->mbError)
        return 0;
    if (!(*mbType & 1))
        d->u1C8 = 1;
    if ((*mbType & 1) && !d->concealMv) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    }
    if (d->picType == 2 && !(*mbType & 9)) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        if (d->picCode == 3) {
            *motionType = 2;
        } else {
            *motionType = 1;
            sel[0][0] = d->picCode == 2;
        }
    }
    return 1;
}

int _ipuVdec(mpeg_sys *d, int table)
{
    int n = 0;
    long v;
    int cmd;
    long top;
    u_int bp;

    wait_idle(d);
    cmd = 0x30000000 | (table << 26);
    REG(IPU_CMD) = cmd;
    d->dirty = _isDirty[cmd >> 28];
    while ((v = *(volatile long *)IPU_CMD) < 0) {
        if (d->abort) {
            stop_dma();
            return 0;
        }
        if (n++ > 5000) {
            _dispatchMpegCbNodata(d->mp);
            n = 0;
        }
    }
    bp = REG(IPU_BP);
    top = *(long *)IPU_TOP;
    d->bitBuf = top;
    if (top < 0)
        d->bitLeft = -(bp & 0x1f) & 0x1f;
    else
        d->bitLeft = 32;
    d->mbError = (int)v == 0;
    return (short)v;
}

int _updateRefImage(mpeg_sys *d, int field)
{
    mpeg_img *img = 0;
    int ok = 0;
    int need = d->picCode == 3 ? 2 : 4;
    mpeg_img *other;


    if (d->picType == 3) {
        d->ref[0][2] = d->ref[0][3];
        d->ref[1][2] = d->ref[1][3];
        d->ref[2][2] = d->ref[2][3];
        if (d->cntI + d->cntP >= need) {
            d->brokenLink = 0;
            d->brokenGop = 0;
            d->closedGop = 0;
        }
        if ((d->brokenLink || d->brokenGop) && !d->closedGop) {
            d->ref[0][0]->used = 0;
            d->ref[1][0]->used = 0;
            d->ref[2][0]->used = 0;
        }
        d->brokenLink = 0;
        d->brokenGop = 0;
        if (d->picCode == 3) {
            if ((d->ref[0][0]->used == 1 || d->closedGop) && d->ref[0][1]->used == 1)
                ok = 1;
        } else {
            if (((d->ref[1][0]->used == 1 && d->ref[2][0]->used == 1) || d->closedGop) && d->ref[1][1]->used == 1
                && d->ref[2][1]->used == 1)
                ok = 1;
        }
    } else {
        if (!field) {
            mpeg_img *t;

            t = d->ref[0][0];
            d->ref[0][0] = d->ref[0][1];
            d->ref[0][1] = t;
            t = d->ref[1][0];
            d->ref[1][0] = d->ref[1][1];
            d->ref[1][1] = t;
            t = d->ref[2][0];
            d->ref[2][0] = d->ref[2][1];
            d->ref[2][1] = t;
        }
        d->ref[0][2] = d->ref[0][1];
        d->ref[1][2] = d->ref[1][1];
        d->ref[2][2] = d->ref[2][1];
        if (d->picCode == 3) {
            if (d->picType != 2 || d->ref[0][0]->used == 1)
                ok = 1;
        } else {
            other = d->picCode == 1 ? d->ref[2][1] : d->ref[1][1];
            if (d->picType != 2 || (field && other->used == 1) || (d->ref[1][0]->used == 1 && d->ref[2][0]->used == 1))
                ok = 1;
        }
    }
    switch (d->picCode) {
    case 3:
        img = d->ref[0][2];
        break;
    case 1:
        img = d->ref[1][2];
        break;
    case 2:
        img = d->ref[2][2];
        break;
    }
    img->used = 0;
    img->pts = d->nextPts;
    img->dts = d->nextDts;
    img->flags[0] = d->picType;
    img->flags[1] = d->picCode;
    img->flags[2] = d->progSeq;
    img->flags[3] = d->progFrame;
    img->flags[4] = d->topFirst;
    img->flags[5] = d->repeatFirst;
    img->centerOff[0] = d->centerH[0];
    img->centerOff[1] = d->centerH[1];
    img->centerOff[2] = d->centerH[2];
    img->centerOff[3] = d->centerV[0];
    img->centerOff[4] = d->centerV[1];
    img->centerOff[5] = d->centerV[2];
    img->dispWidth = d->dispHsize;
    img->dispHeight = d->dispVsize;
    return ok;
}

/* copies a picture through the scratchpad, one column of macroblocks at a time */
void _cpr8(mpeg_sys *d, mpeg_img *img)
{
    u_int in = (u_int)img->data & 0x0fffffff;
    int fields;
    u_int out = (u_int)d->outbuf & 0x0fffffff;
    int inStep;
    int outStep;
    int qwc;
    int i;
    int j;

    if (d->picCode == 3 || d->outy == 0) {
        inStep = img->mbHeight * 384;
        qwc = inStep >> 4;
        outStep = d->outy ? (d->outy >> 4) * 384 : inStep;
        fields = 1;
    } else {
        outStep = (d->outy >> 4) * 192;
        inStep = (img->mbHeight >> 1) * 384;
        qwc = inStep >> 4;
        fields = 2;
    }
    for (i = 0; i < fields; i++) {
        u_int p = out;

        for (j = 0; j < img->mbWidth; j++) {
            int intr;

            intr = DIntr();
            REG(D9_SADR) = 0;
            REG(D9_MADR) = in;
            REG(D9_QWC) = qwc;
            REG(D9_CHCR) = 0x101;
            if (intr)
                EIntr();
            while (REG(D9_CHCR) & 0x100)
                ;
            intr = DIntr();
            REG(D8_SADR) = 0;
            REG(D8_MADR) = p;
            REG(D8_QWC) = qwc;
            REG(D8_CHCR) = 0x100;
            if (intr)
                EIntr();
            while (REG(D8_CHCR) & 0x100)
                ;
            while (REG(D8_QWC))
                ;
            p += outStep;
            in += inStep;
        }
        out += d->mbcount * 192;
    }
}
