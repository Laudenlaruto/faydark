/* Sony SDK libpkt: GIF packet construction (srs/sceGifPk*). */

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    u_int *pCurrent;            /* 0x00 */
    u_long128 *pBase;           /* 0x04 */
    u_long128 *pDmaTag;         /* 0x08: the open DMA tag, counted when the packet is terminated */
    u_long *pGifTag;            /* 0x0C: the open GIF tag, its NLOOP set when it is closed */
} sceGifPacket;

void sceGifPkInit(sceGifPacket *pPacket, u_long128 *pBase)
{
    pPacket->pBase = pBase;
    pPacket->pCurrent = (u_int *)pBase;
    pPacket->pDmaTag = 0;
}

void sceGifPkReset(sceGifPacket *pPacket)
{
    pPacket->pDmaTag = 0;
    pPacket->pCurrent = (u_int *)pPacket->pBase;
}

/* zero-fills to the next quadword */
static inline u_int *pad_qword(u_int *p)
{
    while ((u_int)p & 0xc)
        *p++ = 0;
    return p;
}

/* pads to a quadword and closes the open DMA tag: its QWC counts the quadwords after it */
u_long128 *sceGifPkTerminate(sceGifPacket *pPacket)
{
    u_int *p = pPacket->pCurrent;
    u_long128 *tag = pPacket->pDmaTag;

    p = pad_qword(p);
    if (tag)
    {
        int qwc = (u_long128 *)p - tag - 1;
        *(u_int *)tag += qwc;
    }
    pPacket->pCurrent = p;
    pPacket->pDmaTag = 0;
    return (u_long128 *)p;
}

u_int sceGifPkSize(sceGifPacket *pPacket)
{
    return ((u_int)pPacket->pCurrent - (u_int)pPacket->pBase) >> 4;
}

void sceGifPkCnt(sceGifPacket *pPacket, u_int opt1, u_int opt2, u_int flag)
{
    pPacket->pDmaTag = sceGifPkTerminate(pPacket);
    *pPacket->pCurrent++ = flag | 0x10000000;
    *pPacket->pCurrent++ = 0;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

void sceGifPkRef(sceGifPacket *pPacket, u_long128 *pRef, u_int size, u_int opt1, u_int opt2, u_int flag)
{
    sceGifPkTerminate(pPacket);
    *pPacket->pCurrent++ = flag | 0x30000000 | size;
    *pPacket->pCurrent++ = (u_int)pRef & 0x9fffffff;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

void sceGifPkEnd(sceGifPacket *pPacket, u_int opt1, u_int opt2, u_int flag)
{
    pPacket->pDmaTag = sceGifPkTerminate(pPacket);
    *pPacket->pCurrent++ = flag | 0x70000000;
    *pPacket->pCurrent++ = 0;
    *pPacket->pCurrent++ = opt1;
    *pPacket->pCurrent++ = opt2;
}

u_int *sceGifPkReserve(sceGifPacket *pPacket, u_int count)
{
    u_int *p = pPacket->pCurrent;
    pPacket->pCurrent = p + count;
    return p;
}

void sceGifPkOpenGifTag(sceGifPacket *pPacket, u_long128 gifTag)
{
    u_int *p = pPacket->pCurrent;
    pPacket->pGifTag = (u_long *)p;
    pPacket->pCurrent = p + 4;
    *(u_long128 *)p = gifTag;
}

/* sets the open GIF tag's NLOOP from what was written after it */
void sceGifPkCloseGifTag(sceGifPacket *pPacket)
{
    u_long *tag = pPacket->pGifTag;
    u_int *p = pPacket->pCurrent;
    u_long t = tag[0];
    u_int n = (u_long *)p - tag - 2;
    u_long flg = (t >> 58) & 3;

    if (flg != 1)
        n = n >> 1;
    if (flg != 2) {
        u_int nreg = t >> 60;
        if (nreg == 0)
            nreg = 16;
        n = (n + nreg - 1) / nreg;
    }
    tag[0] = t + n;
    pPacket->pGifTag = 0;
    pPacket->pCurrent = pad_qword(p);
}

void sceGifPkAddGsData(sceGifPacket *pPacket, u_long data)
{
    *pPacket->pCurrent++ = (u_int)data;
    *pPacket->pCurrent++ = (u_int)(data >> 32);
}

void sceGifPkAddGsAD(sceGifPacket *pPacket, u_int addr, u_long data)
{
    u_long *p = (u_long *)pPacket->pCurrent;
    *p++ = data;
    *p++ = addr;
    pPacket->pCurrent = (u_int *)p;
}

/* sends an image into the GS's memory; the data stays where it is and is only referred to */
void sceGifPkRefLoadImage(sceGifPacket *pPacket, u_short bp, u_char psm, u_short bw, u_long128 *image, u_int qwc, u_int x, u_int y,
                          u_int w, u_int h)
{
    u_long tag[2] = { 0x1000000000000000, 0xE };
    u_int n;
    u_long *p;

    sceGifPkCnt(pPacket, 0, 0, 0);
    sceGifPkOpenGifTag(pPacket, *(u_long128 *)tag);
    sceGifPkAddGsAD(pPacket, 0x50, ((u_long)bp << 32) | ((u_long)bw << 48) | ((u_long)psm << 56));
    sceGifPkAddGsAD(pPacket, 0x51, ((u_long)x << 32) | ((u_long)y << 48));
    sceGifPkAddGsAD(pPacket, 0x52, (u_long)w | ((u_long)h << 32));
    sceGifPkAddGsAD(pPacket, 0x53, 0);
    sceGifPkCloseGifTag(pPacket);
    while (qwc) {
        n = qwc > 0x7fff ? 0x7fff : qwc;
        sceGifPkCnt(pPacket, 0, 0, 0);
        p = (u_long *)sceGifPkReserve(pPacket, 4);
        p[0] = (u_long)n | ((u_long)(n == qwc) << 15) | (2L << 58);
        p[1] = 0;
        sceGifPkRef(pPacket, image, n, 0, 0, 0);
        image += n;
        qwc -= n;
    }
}
