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

#ifdef NONMATCHING
/* 91 of 93: retail loads ptsGap straight into the argument register of the multiplication. */
void _getPtsDtsFlags(mpeg_sys *d, mpeg_img *img, long *pts, long *dts, u_long *flags)
{
    if (d->ptsGapSet && img->pts < 0 && d->u098 >= 0) {
        int base = d->u098;
        int count = d->u0A0;
        int odd = d->u0A8;
        long gap = d->ptsGap;
        long lsb = count & 1;
        int half = lsb & (odd & 1) & (gap & 1);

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
#endif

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

#ifdef NONMATCHING
/* Waits until the tags are written: C has no word for the instruction. */
static inline void sync(void)
{
    asm volatile("sync");
}
/* 82 of 91: sends the picture blocks a macroblock refers to into the scratchpad; i and tag have each other's registers. */
void dmaRefImage(mpeg_sys *d)
{
    static u_long sprtagdata[64] __attribute__((aligned(64)));
    u_long *tag = (u_long *)(((u_int)sprtagdata & 0x0fffffff) | 0x20000000);
    int n = d->mc[d->mcNo].count;
    int i;
    int intr;

    for (i = 0; i < n; i++) {
        u_int dst;
        u_long id;

        tag[0] = ((u_long)(d->mc[d->mcNo].src[i] & 0x0fffffff) << 32) | 0x30000030;
        dst = d->mc[d->mcNo].dst[i];
        id = i == n - 1 ? 0 : 3;
        tag[2] = ((u_long)(dst & 0x0fffffff) << 32) | (id << 28) | 0x30;
        tag += 4;
    }
    intr = DIntr();
    sync();
    REG(D9_SADR) = d->mc[d->mcNo].spr;
    REG(D9_TADR) = (u_int)sprtagdata;
    REG(D9_QWC) = 0;
    REG(D9_CHCR) = 0x105;
    if (intr)
        EIntr();
}
#endif

void receiveDataFromIPU(void *p, int size)
{
    int intr = DIntr();

    REG(D3_MADR) = ((u_int)p & 0x0fffffff) | 0x80000000;
    REG(D3_QWC) = size >> 4;
    REG(D3_CHCR) = 0x100;
    if (intr)
        EIntr();
}
