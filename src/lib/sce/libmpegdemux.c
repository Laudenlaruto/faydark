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

#ifdef NONMATCHING
/* 10 of 34: retail keeps the shift in a register over a switch with three cases and has a 16-byte frame nothing uses. */
u_long _type2id(int type, int channel)
{
    u_long id = 0;
    int shift = 0;

    if ((u_int)type < 10) {
        switch (_strmap[type].mask) {
        case 0xffff000000:
            shift = 24;
            break;
        case 0xff00000000:
            shift = 32;
            break;
        default:
            shift = 0;
            break;
        }
        id = _strmap[type].id | ((long)channel << shift);
    }
    return id;
}
#endif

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
