/* srs/_sysbitInit ..: Sony SDK libmpeg: taking a program stream apart (ring buffer, bit reader, pack and system headers). */

typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned long u_long;

typedef struct {
    u_long bits;                /* 0x00: the next bits, from the top */
    u_char *start;              /* 0x08 */
    u_char *cur;                /* 0x0C */
    int nbits;                  /* 0x10 */
    u_long pos;                 /* 0x18: bits read so far */
    u_char *top;                /* 0x20: the ring buffer */
    u_char *end;                /* 0x24 */
    int size;                   /* 0x28 */
} sysbit;

typedef struct {
    u_int muxRate;              /* 0x00 */
    u_int scr;                  /* 0x04 */
    u_int scrTop;               /* 0x08: its 33rd bit */
    int hasSystemHeader;        /* 0x0C */
} pack_info;

/* one stream the program wants */
typedef struct {
    u_long id;                  /* 0x00 */
    u_long mask;                /* 0x08 */
    void *func;                 /* 0x10 */
    void *data;                 /* 0x14 */
    void *gp;                   /* 0x18 */
    int pad;
} str_cb;

typedef struct {
    u_long id;
    u_long mask;
} str_map;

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
    void *base;
    u_int size;
    void *cur;
    void *dyn;
} mpeg_alalc;

typedef struct {
    int (*func)(sceMpeg *mp, void *cbdata, void *anyData);
    void *data;
    void *gp;
} mpeg_cb;

typedef struct {
    int pad[26];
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

extern str_map _strmap[10];

/* The caller's global pointer: C has no word for the register. */
static inline void *GetGp(void)
{
    void *gp;

    asm volatile("move %0,$28" : "=r"(gp) : : "memory");
    return gp;
}

void _sysbitFlush(sysbit *b, int n);
u_int _sysbitGet(sysbit *b, int n);
int _system_header(sysbit *b, pack_info *info);
u_long _type2id(int type, int channel);

void _sysbitInit(sysbit *b, u_char *start, u_char *top, int size)
{
    b->start = start;
    b->cur = start;
    b->bits = 0;
    b->nbits = 0;
    b->pos = 0;
    b->top = top;
    b->end = top + size;
    b->size = size;
    _sysbitFlush(b, 0);
}

u_int _sysbitNext(sysbit *b, int n)
{
    return b->bits >> (64 - n);
}

void _sysbitFlush(sysbit *b, int n)
{
    b->bits <<= n;
    b->nbits -= n;
    while ((u_int)b->nbits <= 56) {
        b->bits |= (u_long)*b->cur++ << (56 - b->nbits);
        if (b->cur >= b->end)
            b->cur = b->top;
        b->nbits += 8;
    }
    b->pos += n;
}

u_int _sysbitGet(sysbit *b, int n)
{
    u_int v = _sysbitNext(b, n);

    _sysbitFlush(b, n);
    return v;
}

u_int _sysbitMarker(sysbit *b)
{
    u_int v = _sysbitNext(b, 1);

    _sysbitFlush(b, 1);
    return v;
}

void _sysbitJump(sysbit *b, int bytes)
{
    b->bits = 0;
    b->nbits = 0;
    b->pos = bytes * 8 + b->pos;
    b->cur = b->start + (int)(b->pos >> 3);
    if (b->cur >= b->end)
        b->cur -= b->size;
    _sysbitFlush(b, 0);
}

u_char *_sysbitPtr(sysbit *b, int bits)
{
    u_char *p = b->start + (bits >> 3);

    if (p >= b->end)
        p -= b->size;
    return p;
}

u_long _type2id(int type, int channel)
{
    u_long id = 0;
    int shift = 0;

    if ((u_int)type < 10) {
        switch (_strmap[type].mask) {
        case 0xffffffffff:
            shift = 0;
            break;
        case 0xffff000000:
            shift = 24;
            break;
        case 0xff00000000:
            shift = 32;
            break;
        }
        id = _strmap[type].id | ((long)channel << shift);
    }
    return id;
}

int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ringSize);

int sceMpegDemuxPss(sceMpeg *mp, u_char *pss, int size)
{
    return sceMpegDemuxPssRing(mp, pss, size, 0, -1);
}

void *sceMpegAddStrCallback(sceMpeg *mp, int type, int channel, void *func, void *data)
{
    mpeg_sys *d = mp->sys;
    str_cb *cb = (str_cb *)d->strCb;
    void *old = 0;
    u_long id;
    int i;

    id = _type2id(type, channel);
    for (i = 0; i < d->strCount; i++) {
        if (id == cb[i].id) {
            old = cb[i].func;
            break;
        }
    }
    if (i < 64) {
        cb[i].id = id;
        cb[i].func = func;
        cb[i].data = data;
        cb[i].mask = _strmap[type].mask;
        cb[i].gp = GetGp();
        d->strCount++;
    }
    return old;
}

int _pack_header(sysbit *b, pack_info *info)
{
    u_int hi, mid, lo;
    u_int n;
    u_int i;

    _sysbitGet(b, 34);
    hi = _sysbitGet(b, 3);
    _sysbitMarker(b);
    mid = _sysbitGet(b, 15);
    _sysbitMarker(b);
    lo = _sysbitGet(b, 15);
    _sysbitMarker(b);
    info->muxRate = _sysbitGet(b, 9);
    _sysbitGet(b, 30);
    n = _sysbitGet(b, 3);
    info->scr = (hi << 30) | (mid << 15) | lo;
    info->scrTop = (hi >> 2) & 1;
    for (i = 0; i < n; i++)
        _sysbitGet(b, 8);
    if (_sysbitNext(b, 32) == 0x1BB) {
        info->hasSystemHeader = 1;
        _system_header(b, info);
    } else {
        info->hasSystemHeader = 0;
    }
    return 1;
}

int _system_header(sysbit *b, pack_info *info)
{
    _sysbitGet(b, 56);
    _sysbitGet(b, 40);
    while (_sysbitNext(b, 1) == 1)
        _sysbitGet(b, 24);
    return 1;
}

int _id2type(int *type, int *channel, u_long id)
{
    int found = 0;
    u_int i;
    u_long bits;

    for (i = 0; i < 10 && !found; i++) {
        u_long mask = _strmap[i].mask;
        u_long want;

        switch (mask) {
        case 0xffffffffff:
            mask = id & 0xffffff0000;
            if (mask == _strmap[i].id) {
                *type = i;
                *channel = id & 0xffff;
                found = 1;
            }
            break;
        case 0xffff000000:
            want = _strmap[i].id;
            switch (want) {
            case 0xbd20000000:
                mask = id & 0xffe0000000;
                bits = 31;
                break;
            case 0xbd80000000:
            case 0xbd88000000:
            case 0xbd90000000:
            case 0xbda0000000:
                mask = id & 0xfff8000000;
                bits = 7;
                break;
            default:
                mask = id & 0xffff000000;
                bits = 0;
                break;
            }
            if (mask == want) {
                *type = i;
                *channel = (id >> 24) & bits;
                found = 1;
            }
            break;
        case 0xff00000000:
            want = _strmap[i].id;
            if (want == 0xe000000000) {
                mask = id & 0xf000000000;
                bits = 15;
            } else if (want == 0xc000000000) {
                mask = id & 0xe000000000;
                bits = 31;
            } else {
                mask = id & mask;
                bits = 0;
            }
            if (mask == want) {
                *type = i;
                *channel = (id >> 32) & bits;
                found = 1;
            }
            break;
        }
    }
    return found;
}

typedef struct {
    u_long id;                  /* 0x00 */
    int length;                 /* 0x08 */
    int scrambling;             /* 0x0C */
    long pts;                   /* 0x10 */
    long dts;                   /* 0x18 */
    int dataPos;                /* 0x20: in bits */
    int dataSize;               /* 0x24 */
    int pos;                    /* 0x28 */
} pes_info;

typedef struct {
    pack_info pack;             /* 0x00 */
    long pad;
    pes_info pes;               /* 0x18 */
} pss_info;

typedef enum { CB_STREAM = 6 } cb_type;

typedef struct {
    cb_type type;               /* 0x00 */
    u_char *header;             /* 0x04 */
    u_char *data;               /* 0x08 */
    int len;                    /* 0x0C */
    long pts;                   /* 0x10 */
    long dts;                   /* 0x18 */
} str_cb_data;

int _PES_packet(mpeg_sys *d, sysbit *b, pes_info *p);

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

/* The kind of the data is an enum: retail loads p->pes.pos (0x13458BC, 0x13458E4) before it stores the kind (0x1345814, 0x13458F0); with an int the
   compiler has to keep the order. */
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ringSize)
{
    sysbit bits;
    pss_info info;
    str_cb_data data;
    int (*func)(sceMpeg *mp, str_cb_data *data, void *any) = 0;
    void *any = 0;
    str_cb *cb;
    int done;
    void *funcGp;
    sysbit *b;
    pss_info *p = &info;
    mpeg_sys *d = mp->sys;
    int more = 1;
    void *gp;
    int i;

    cb = d->strCb;
    _sysbitInit(&bits, pss, top, ringSize);
    b = &bits;
    done = 0;
    for (i = 0; func == 0 && i < d->strCount; i++) {
        if (cb[i].id == 0xbdff000000) {
            func = cb[i].func;
            any = cb[i].data;
            funcGp = cb[i].gp;
        }
    }
    do {
        if (_sysbitNext(b, 32) == 0x1BA)
            _pack_header(b, &p->pack);
        while (_sysbitNext(b, 24) == 1 && _sysbitNext(b, 32) != 0x1BA && _sysbitNext(b, 32) != 0x1B9 && b->pos < size * 8
               && more) {
            _PES_packet(d, b, &p->pes);
            if (b->pos <= size * 8) {
                for (i = 0; i < d->strCount; i++) {
                    if (cb[i].id == (p->pes.id & cb[i].mask)) {
                        data.type = 6;
                        data.header = _sysbitPtr(b, p->pes.pos);
                        data.data = _sysbitPtr(b, p->pes.dataPos);
                        data.len = p->pes.dataSize;
                        data.pts = p->pes.pts;
                        data.dts = p->pes.dts;
                        gp = SetGp(cb[i].gp);
                        more = ((int (*)(sceMpeg *, str_cb_data *, void *))cb[i].func)(mp, &data, cb[i].data);
                        RestoreGp(gp);
                        break;
                    }
                }
                if (i == d->strCount && func) {
                    data.type = 6;
                    data.header = _sysbitPtr(b, p->pes.pos);
                    data.data = _sysbitPtr(b, p->pes.dataPos);
                    data.len = p->pes.dataSize;
                    data.pts = p->pes.pts;
                    data.dts = p->pes.dts;
                    gp = SetGp(funcGp);
                    more = func(mp, &data, any);
                    RestoreGp(gp);
                }
                if (more)
                    done = b->pos >> 3;
            }
        }
        if (b->pos > size * 8)
            return done;
    } while (_sysbitNext(b, 32) == 0x1BA);
    return done;
}

extern void _Error(mpeg_sys *d, const char *msg);

int _PES_packet(mpeg_sys *d, sysbit *b, pes_info *p)
{
    u_char optional[16] = { 0, 16, 8, 24, 8, 24, 16, 32, 24, 40, 32, 48, 32, 48, 40, 56 };

    p->pos = b->pos;
    _sysbitGet(b, 24);
    p->id = (u_long)_sysbitGet(b, 8) << 32;
    p->length = _sysbitGet(b, 16);
    p->dts = -1;
    p->pts = -1;
    if (p->id != 0xbc00000000 && p->id != 0xbe00000000 && p->id != 0xbf00000000 && p->id != 0xf000000000
        && p->id != 0xf100000000 && p->id != 0xff00000000 && p->id != 0xf200000000 && p->id != 0xf800000000) {
        u_int ptsDts, escr, flags, extension, headerLen;
        int start;
        int rest;
        int n;

        _sysbitGet(b, 2);
        p->scrambling = _sysbitGet(b, 2);
        _sysbitGet(b, 4);
        ptsDts = _sysbitGet(b, 2);
        escr = _sysbitGet(b, 1);
        flags = _sysbitGet(b, 4);
        extension = _sysbitGet(b, 1);
        headerLen = _sysbitGet(b, 8);
        start = b->pos;
        if (ptsDts & 2) {
            u_int hi, mid, lo, low;

            _sysbitGet(b, 4);
            hi = _sysbitGet(b, 3);
            _sysbitMarker(b);
            mid = _sysbitGet(b, 15);
            _sysbitMarker(b);
            lo = _sysbitGet(b, 15);
            _sysbitMarker(b);
            low = (hi << 30) | (mid << 15) | lo;
            p->pts = ((u_long)((hi >> 2) & 1) << 32) | low;
        }
        if (ptsDts == 3) {
            u_int hi, mid, lo, low;

            _sysbitGet(b, 4);
            hi = _sysbitGet(b, 3);
            _sysbitMarker(b);
            mid = _sysbitGet(b, 15);
            _sysbitMarker(b);
            lo = _sysbitGet(b, 15);
            _sysbitMarker(b);
            low = (hi << 30) | (mid << 15) | lo;
            p->dts = ((u_long)((hi >> 2) & 1) << 32) | low;
        }
        if (escr == 1)
            _sysbitGet(b, 48);
        if (flags)
            _sysbitGet(b, optional[flags]);
        if (extension == 1) {
            u_int private = _sysbitGet(b, 1);
            u_int pack = _sysbitGet(b, 1);
            u_int sequence = _sysbitGet(b, 1);
            u_int buffer = _sysbitGet(b, 1);
            u_int second;
            u_int len;
            u_int i;

            _sysbitGet(b, 3);
            second = _sysbitGet(b, 1);
            if (private == 1) {
                _sysbitGet(b, 48);
                _sysbitGet(b, 48);
                _sysbitGet(b, 32);
            }
            if (pack == 1) {
                _Error(d, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (sequence == 1)
                _sysbitGet(b, 16);
            if (buffer == 1)
                _sysbitGet(b, 16);
            if (second == 1) {
                _sysbitMarker(b);
                len = _sysbitGet(b, 7);
                for (i = 0; i < len; i++)
                    _sysbitGet(b, 8);
            }
        }
        n = headerLen - (int)((b->pos - start) >> 3);
        if (n)
            _sysbitJump(b, n);
        rest = p->length - headerLen;
        n = rest - 3;
        p->dataSize = n;
        p->dataPos = b->pos;
        if (p->id == 0xbd00000000) {
            p->id |= _sysbitGet(b, 32);
            n = rest - 7;
        }
        if (n)
            _sysbitJump(b, n);
    } else if (p->id == 0xbc00000000 || p->id == 0xbf00000000 || p->id == 0xf000000000 || p->id == 0xf100000000
               || p->id == 0xff00000000 || p->id == 0xf200000000 || p->id == 0xf800000000) {
        int n = p->length;

        if (p->id == 0xbf00000000) {
            p->id |= _sysbitGet(b, 32);
            n -= 4;
        }
        if (n)
            _sysbitJump(b, n);
    } else if (p->id == 0xbe00000000) {
        if (p->length)
            _sysbitJump(b, p->length);
    }
    return 1;
}
