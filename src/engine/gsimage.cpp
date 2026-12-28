// Loading an image into the GS: the tags and registers of the transfer.

typedef unsigned long u_long;

extern "C" void setLoadImageTagsYX(void *tags, void *image, int limit, int dbp, int dbw, int dpsm, int x);

extern "C" void setLoadImageTags(void *tags, void *image, int dbp, int dbw, int dpsm, int x)
{
    return setLoadImageTagsYX(tags, image, 1024, dbp, dbw, dpsm, x);
}

extern "C" void setLoadImageTagsTile(void *tags, void *image, int dbp, int dbw, int dpsm, int x)
{
    return setLoadImageTagsYX(tags, image, 0, dbp, dbw, dpsm, x);
}

#define D2_CHCR (volatile unsigned int *)0x1000A000
#define D2_QWC (volatile unsigned int *)0x1000A020
#define D2_TADR (volatile unsigned int *)0x1000A030

extern "C" void loadImage(unsigned int tags)
{
    *D2_TADR = tags & 0x0FFFFFFF;
    *D2_QWC = 0;
    *D2_CHCR = 0x105;
}

#ifdef NONMATCHING
// 16/20 aligned: order of the or's.
extern "C" void setGIFtag(unsigned int *tag, u_long regs, int nreg, int flg, int prim, int pre, int eop, int nloop)
{
    tag[0] = (eop << 15) | nloop;
    tag[1] = ((pre << 14) | (nreg << 28)) | ((flg << 26) | (prim << 15));
    tag[2] = regs & 0xffffffff;
    tag[3] = regs >> 32;
}
#endif

static void setGSreg(unsigned int *data, int address, u_long value)
{
    data[0] = value & 0xffffffff;
    data[1] = value >> 32;
    data[2] = address;
    data[3] = 0;
}

extern "C" void setBITBLTBUF(unsigned int *data, int dbp, int dbw, int dpsm)
{
    setGSreg(data, 0x50, ((u_long)dpsm << 56) | ((u_long)dbw << 48) | ((u_long)dbp << 32));
}

extern "C" void setTRXPOS(unsigned int *data, int dir, int dsax, int dsay)
{
    setGSreg(data, 0x51, ((u_long)dir << 59) | ((u_long)dsay << 48) | ((u_long)dsax << 32));
}

extern "C" void setTRXREG(unsigned int *data, unsigned int rrw, unsigned int rrh)
{
    setGSreg(data, 0x52, ((u_long)rrh << 32) | rrw);
}

extern "C" void setTRXDIR(unsigned int *data, unsigned int xdir)
{
    setGSreg(data, 0x53, xdir);
}

#ifdef NONMATCHING
// 7/19 aligned: order of the shifts.
extern "C" void setDMAscTag(u_long *tag, unsigned int spr, unsigned int addr, unsigned int irq, unsigned int id, unsigned int pce, unsigned int qwc)
{
    *tag = ((((u_long)spr << 63) | qwc) | (((u_long)id << 28) | ((u_long)irq << 31))) | (((u_long)(addr & ~15) << 32) | ((u_long)pce << 26));
}
#endif
