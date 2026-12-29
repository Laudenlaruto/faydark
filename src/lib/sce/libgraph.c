/* main/sceGsResetGraph: Sony SDK libgraph, the GS (display and drawing environments, vsync). */

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

#define GS_CSR  (*(volatile u_long *)0x12001000)

typedef struct {
    short sceGsInterMode;       /* 0x00 */
    short sceGsOutMode;         /* 0x02 */
    short sceGsFFMode;          /* 0x04 */
    short sceGsVersion;         /* 0x06 */
    int (*sceGsVSCfunc)(int);   /* 0x08 */
    int sceGsVSCid;             /* 0x0C */
} sceGsGParam;

extern void GsPutIMR(u_long imr);
extern int DisableIntc(int cause);
extern int RemoveIntcHandler(int cause, int id);
extern void SetGsCrt(short interlace, short pal_ntsc, short field);
extern int sceOpen(const char *name, int flags, ...);
extern int sceRead(int fd, void *buf, int n);
extern int sceClose(int fd);
extern int atoi(const char *s);
extern void VSync(void);
extern long VSync2(void);
extern void scePrintf(const char *fmt, ...);
extern void _GetGsDxDyOffset(int omode, int *dx, int *dy, int *dw, int *dh);

/* the privileged display registers as a display environment keeps them */
typedef struct {
    u_long FBP : 9;
    u_long FBW : 6;
    u_long PSM : 5;
    u_long p0 : 12;
    u_long DBX : 11;
    u_long DBY : 11;
    u_long p1 : 10;
} tGS_DISPFB;

typedef struct {
    u_long pmode;       /* 0x00 */
    u_long smode2;      /* 0x08 */
    tGS_DISPFB dispfb;  /* 0x10 */
    u_long display;     /* 0x18 */
    u_long bgcolor;     /* 0x20 */
} sceGsDispEnv;

#define GS_PMODE    (*(volatile u_long *)0x12000000)
#define GS_SMODE2   (*(volatile u_long *)0x12000020)
#define GS_DISPFB1  (*(volatile u_long *)0x12000070)
#define GS_DISPLAY1 (*(volatile u_long *)0x12000080)
#define GS_DISPFB2  (*(volatile u_long *)0x12000090)
#define GS_DISPLAY2 (*(volatile u_long *)0x120000A0)
#define GS_EXTDATA  (*(volatile u_long *)0x120000C0)
#define GS_BGCOLOR  (*(volatile u_long *)0x120000E0)

#define SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    ((u_long)(fbp) | ((u_long)(fbw) << 9) | ((u_long)(psm) << 15) | ((u_long)(dbx) << 32) | ((u_long)(dby) << 43))
#define SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(magh) << 23) | ((u_long)(magv) << 27) | \
     ((u_long)(dw) << 32) | ((u_long)(dh) << 44))

sceGsGParam *sceGsGetGParam(void);

#ifdef NONMATCHING
/* Draft, 96/100: in case 0 retail has the registers of the sceGsFFMode value and of the sceGsVSCfunc test
   (v1 and v0) the other way round. */
#endif

// Matched by the permuter farm (1 changed lines from the draft).
void sceGsResetGraph(short mode, short inter, short omode, short ffmode) {
    sceGsGParam * gp;
    switch (mode) {
        case 0 : gp = sceGsGetGParam();
        GS_CSR = 0x200;
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsVersion = (GS_CSR >> 16) & 0xff;
        GsPutIMR(0xff00);
        gp->sceGsFFMode = ffmode ? 1 : 0;
        if (gp->sceGsVSCfunc) {
            gp->sceGsFFMode = ffmode != 0;
            DisableIntc(2);
            RemoveIntcHandler(2, gp->sceGsVSCid);
            gp->sceGsVSCfunc = 0;
            gp->sceGsVSCid = 0;
        }
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
        case 1 : GS_CSR = 0x100;
        break;
        case 5 : gp = sceGsGetGParam();
        gp->sceGsInterMode = inter;
        gp->sceGsOutMode = omode;
        gp->sceGsFFMode = ffmode != 0;
        gp->sceGsVersion = (GS_CSR >> 16) & 0xff;
        SetGsCrt(inter & 1, omode & 0xff, ffmode & 1);
        break;
    }
}

sceGsGParam *sceGsGetGParam(void)
{
    static sceGsGParam gp = { 1, 2, 1, 3, 0, 0 };

    return &gp;
}

#define D1_CHCR   (*(volatile u_int *)0x10009000)
#define D1_MADR   (*(volatile u_int *)0x10009010)
#define D1_QWC    (*(volatile u_int *)0x10009020)
#define D1_TADR   (*(volatile u_int *)0x10009030)
#define D2_CHCR   (*(volatile u_int *)0x1000A000)
#define D2_MADR   (*(volatile u_int *)0x1000A010)
#define D2_QWC    (*(volatile u_int *)0x1000A020)
#define D2_TADR   (*(volatile u_int *)0x1000A030)
#define GIF_CTRL  (*(volatile u_int *)0x10003000)
#define GIF_STAT  (*(volatile u_int *)0x10003020)
#define VIF1_STAT (*(volatile u_int *)0x10003C00)
#define VIF1_FBRST (*(volatile u_int *)0x10003C10)
#define VIF1_ERR  (*(volatile u_int *)0x10003C20)
#define VIF1_FIFO (*(volatile u_long128 *)0x10005000)

#ifdef NONMATCHING
/* Exact, but not used: the insert needs cfc2/ctc2 (a control register of VU0) and holds an ordinary ori as well. */
void sceGsResetPath(void)
{
    static u_int init_vif_regs[8] __attribute__((aligned(16))) = {
        0x01000404, 0x20000000, 0, 0x05000000, 0x06000000, 0x03000000, 0x02000000, 0x04000000
    };
    u_int fbrst = 0;

    VIF1_FBRST = 1;
    VIF1_ERR = 2;
    asm volatile("sync");
    asm volatile("cfc2 %0,$vi28\n\tori %0,%0,0x200\n\tctc2 %0,$vi28\n\tsync.p" : : "r"(fbrst));
    VIF1_FIFO = ((u_long128 *)init_vif_regs)[0];
    VIF1_FIFO = ((u_long128 *)init_vif_regs)[1];
    GIF_CTRL = 1;
}
#endif

/* 1 on a console whose ROM is newer than 2001-06-08 */
static int checkModelVersion(void)
{
    char buf[256];
    char *p;
    int fd;
    u_int i;

    fd = sceOpen("rom0:ROMVER", 1);
    if (fd < 0)
        return -1;
    for (i = 0, p = buf; i < 256; i++) {
        sceRead(fd, p, 1);
        if (*p++ == 0)
            break;
    }
    sceClose(fd);
    return atoi(&buf[i - 9]) > 20010608;
}

#ifdef NONMATCHING
/* Draft: the registers' values are right, the order the expressions are evaluated in is not yet retail's. */
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    sceGsGParam *gp;
    int off[4];
    int magh;
    short omode, inter;
    u_long smode2;

    gp = sceGsGetGParam();
    if (gp->sceGsOutMode != 2 && gp->sceGsOutMode != 3 && checkModelVersion()) {
        _GetGsDxDyOffset(gp->sceGsOutMode, &off[0], &off[1], &off[2], &off[3]);
    } else {
        off[3] = 0;
        off[2] = 0;
        off[1] = 0;
        off[0] = 0;
    }
    omode = gp->sceGsOutMode;
    inter = gp->sceGsInterMode;
    disp->pmode = 0x66;
    if (gp->sceGsInterMode == 0)
        smode2 = 2;
    else if (gp->sceGsFFMode != 0)
        smode2 = 3;
    else
        smode2 = 1;
    disp->smode2 = smode2;
    *(u_long *)&disp->dispfb = ((u_long)(psm & 0xf) << 15) | ((u_long)(((w + 63) >> 6) & 0x3f) << 9);
    if (omode == 2) {
        if (inter == 1) {
            magh = (w + 2559) / w;
            disp->display = SET_DISPLAY((off[0] + 636L + dx * magh) & 0xfff, (dy + off[1] + 50) & 0xfff,
                                        magh - 1, 0, magh * w - 1, gp->sceGsFFMode ? h * 2 - 1 : h - 1);
        } else {
            magh = (w + 2559) / w;
            disp->display = SET_DISPLAY((off[0] + 636L + dx * magh) & 0xfff, (dy + off[1] + 25) & 0xfff,
                                        magh - 1, 0, magh * w - 1, h - 1);
        }
    } else if (omode == 3) {
        if (inter == 1) {
            magh = (w + 2559) / w;
            disp->display = SET_DISPLAY((off[0] + 656L + dx * magh) & 0xfff, (dy + off[1] + 72) & 0xfff,
                                        magh - 1, 0, magh * w - 1, gp->sceGsFFMode ? h * 2 - 1 : h - 1);
        } else {
            magh = (w + 2559) / w;
            disp->display = SET_DISPLAY((off[0] + 656L + dx * magh) & 0xfff, (dy + off[1] + 36) & 0xfff,
                                        magh - 1, 0, magh * w - 1, h - 1);
        }
    } else if (omode == 0x50) {
        disp->display = SET_DISPLAY(((720 - w) / 2 * 2 + (long)off[0] + ((long)(dx * 2) + 232)) & 0xfff, (dy + off[1] + 35) & 0xfff,
                                    1, 0, w * 2 - 1, h - 1);
    } else {
        scePrintf("sceGsDefDispEnv:Not support displaymode for 0x%x!!\n", omode);
    }
    disp->bgcolor = 0;
}

#endif

void sceGsPutDispEnv(sceGsDispEnv *disp)
{
    sceGsGParam *gp = sceGsGetGParam();

    if (gp->sceGsVersion == 1) {
        GS_PMODE = disp->pmode;
        GS_DISPFB1 = *(u_long *)&disp->dispfb;
        GS_DISPLAY1 = disp->display;
        GS_EXTDATA = disp->bgcolor;
    } else {
        GS_PMODE = disp->pmode;
        GS_SMODE2 = disp->smode2;
        GS_DISPFB2 = *(u_long *)&disp->dispfb;
        GS_DISPLAY2 = disp->display;
        GS_BGCOLOR = disp->bgcolor;
    }
}

/* the page (2048 words) after a frame buffer of this size: where its Z buffer starts */
short sceGszbufaddr(short psm, short w, short h)
{
    sceGsGParam *gp = sceGsGetGParam();
    int width, height;

    width = (w + 63) / 64;
    if (psm & 2)
        height = (h + 63) / 64;
    else
        height = (h + 31) / 32;
    if ((*(u_long *)gp & 0x0000ffff0000ffff) == 1)
        return width * height;
    return width * height * 2;
}

/* wait for the vertical blank; in interlace mode, returns the field that starts */
int sceGsSyncV(int mode)
{
    sceGsGParam *gp = sceGsGetGParam();
    long csr;

    if (gp->sceGsVSCfunc == 0) {
        VSync();
        if (gp->sceGsInterMode == 1)
            return (GS_CSR >> 13) & 1;
    } else {
        csr = (VSync2() >> 13) & 1;
        if (gp->sceGsInterMode == 1)
            return csr;
    }
    return 1;
}

#ifdef NONMATCHING
/* Exact, but not used yet: reads a control register of VU0 (cfc2, 0x2D201C, 0x2D203C, 0x2D2218). */
/* what the paths' channels are doing */
#define PRINT_STATE() \
    { \
        scePrintf("\t<D1_CHCR=%08x:", D1_CHCR); \
        scePrintf("D1_TADR=%08x:", D1_TADR); \
        scePrintf("D1_MADR=%08x:", D1_MADR); \
        scePrintf("D1_QWC=%08x>\r\n", D1_QWC); \
        scePrintf("\t<D2_CHCR=%08x:", D2_CHCR); \
        scePrintf("D2_TADR=%08x:", D2_TADR); \
        scePrintf("D2_MADR=%08x:", D2_MADR); \
        scePrintf("D2_QWC=%08x>\r\n", D2_QWC); \
        scePrintf("\t<VIF1_STAT=%08x:", VIF1_STAT); \
        scePrintf("GIF_STAT=%08x>\r\n", GIF_STAT); \
    }

/* waits for the paths to the GS (mode 0), or tells which are busy */
int sceGsSyncPath(int mode, u_short timeout)
{
    u_int n = 0;
    int busy;
    u_int stat;

    if (mode == 0) {
    while (D1_CHCR & 0x100) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
            PRINT_STATE();
            return -1;
        }
    }
    while (D2_CHCR & 0x100) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
            PRINT_STATE();
            return -1;
        }
    }
    while (VIF1_STAT & 0x1f000003) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsSyncPath: VIF1 does not terminate\r\n");
            PRINT_STATE();
            return -1;
        }
    }
    asm volatile("cfc2 %0,$vi29" : "=r"(stat));
    while (stat & 0x100) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsSyncPath: VU1 does not terminate\r\n");
            PRINT_STATE();
            return -1;
        }
        asm volatile("cfc2 %0,$vi29" : "=r"(stat));
    }
    while (GIF_STAT & 0xc00) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsSyncPath: GIF does not terminate\r\n");
            PRINT_STATE();
            return -1;
        }
    }
        return 0;
    }
    busy = 0;
    if (D1_CHCR & 0x100)
        busy |= 1;
    if (D2_CHCR & 0x100)
        busy |= 2;
    if (VIF1_STAT & 0x1f000003)
        busy |= 4;
    asm volatile("cfc2 %0,$vi29" : "=r"(stat));
    if (stat & 0x100)
        busy |= 8;
    if (GIF_STAT & 0xc00)
        busy |= 16;
    return busy;
}
#endif

typedef struct {
    u_long NLOOP : 15;
    u_long EOP : 1;
    u_long pad16 : 16;
    u_long id : 14;
    u_long PRE : 1;
    u_long PRIM : 11;
    u_long FLG : 2;
    u_long NREG : 4;
    u_long REGS0 : 4;
    u_long REGS1 : 60;
} sceGifTag;

/* send a GIF packet (a drawing environment) down path 3 */
int sceGsPutDrawEnv(sceGifTag *giftag)
{
    u_int n = 0;

    while (D2_CHCR & 0x100) {
        if (n++ > 0x1000000) {
            scePrintf("sceGsPutDrawEnv: DMA Ch.2 does not terminate\r\n");
            return -1;
        }
    }
    D2_QWC = giftag->NLOOP + 1;
    if (((u_int)giftag & 0x70000000) == 0x70000000)
        D2_MADR = ((u_int)giftag & 0x0fffffff) | 0x80000000;
    else
        D2_MADR = (u_int)giftag & 0x0fffffff;
    D2_CHCR = 0x101;
    return 0;
}

/* a double buffer with drawing contexts: two display environments, then per buffer a GIF tag and its registers */
typedef struct {
    u_long FBP : 9;
    u_long p0 : 7;
    u_long FBW : 6;
    u_long p1 : 2;
    u_long PSM : 6;
    u_long p2 : 2;
    u_long FBMSK : 32;
} sceGsFrame;

/* the register settings of a drawing context (16 registers and their addresses) and of a clear (12) */
typedef struct {
    sceGsFrame frame;
    u_long rest[15];
} sceGsDrawEnv;

typedef struct {
    u_long regs[12];
} sceGsClear;

typedef struct {
    sceGsDispEnv disp[2];       /* 0x000 */
    sceGifTag giftag0;          /* 0x050 */
    sceGsDrawEnv draw01;        /* 0x060 */
    sceGsDrawEnv draw02;        /* 0x0E0 */
    sceGsClear clear0;          /* 0x160 */
    sceGifTag giftag1;          /* 0x1C0 */
    sceGsDrawEnv draw11;        /* 0x1D0 */
    sceGsDrawEnv draw12;        /* 0x250 */
    sceGsClear clear1;          /* 0x2D0 */
} sceGsDBuffDc;

extern int sceGsSetDefDrawEnv(sceGsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm);
extern int sceGsSetDefDrawEnv2(sceGsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm);
extern int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
                            u_char r, u_char g, u_char b, u_char a, u_int z);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);

/* both buffers of a double buffer with two drawing contexts each, the second buffer right after the first */
void sceGsSetDefDBuffDc(sceGsDBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    sceGsGParam *gp;
    int fbp;
    short half;

    gp = sceGsGetGParam();
    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw01, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw02, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw11, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw12, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(&db->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u_long128 *)&db->giftag0 = 0;
    *(u_long128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = clear ? 22 : 16;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xe;
    db->giftag1.NLOOP = clear ? 22 : 16;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xe;
    fbp = sceGszbufaddr(psm, w, h);
    if ((*(u_long *)gp & 0x0000ffff0000ffff) == 0x0000000100000001 || gp->sceGsInterMode == 0) {
        half = fbp >> 1;
        db->disp[1].dispfb.FBP = half;
        db->draw01.frame.FBP = fbp >> 1;
        db->draw02.frame.FBP = fbp >> 1;
    }
}


/* the same registers one by one, each followed by its address */
typedef struct {
    u_long frame, frameaddr;            /* 0x00 */
    u_long zbuf, zbufaddr;              /* 0x10 */
    u_long xyoffset, xyoffsetaddr;      /* 0x20 */
    u_long scissor, scissoraddr;        /* 0x30 */
    struct { u_long AC : 1; u_long pad : 63; } prmodecont;      /* 0x40 */
    u_long prmodecontaddr;
    struct { u_long CLAMP : 1; u_long pad : 63; } colclamp;     /* 0x50 */
    u_long colclampaddr;
    struct { u_long DTHE : 1; u_long pad : 63; } dthe;          /* 0x60 */
    u_long dtheaddr;
    u_long test, testaddr;              /* 0x70 */
} sceGsDrawRegs;

typedef struct {
    u_long testa, testaaddr;            /* 0x00 */
    u_long prim, primaddr;              /* 0x10 */
    u_long rgbaq, rgbaqaddr;            /* 0x20 */
    u_long xyz2a, xyz2aaddr;            /* 0x30 */
    u_long xyz2b, xyz2baddr;            /* 0x40 */
    u_long testb, testbaddr;            /* 0x50 */
} sceGsClearRegs;

#define SET_FRAME(fbp, fbw, psm, fbmask) \
    ((u_long)(fbp) | ((u_long)(fbw) << 16) | ((u_long)(psm) << 24) | ((u_long)(fbmask) << 32))
#define SET_ZBUF(zbp, psm, zmsk) ((u_long)(zbp) | ((u_long)(psm) << 24) | ((u_long)(zmsk) << 32))
#define SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define SET_SCISSOR(x0, x1, y0, y1) \
    ((u_long)(x0) | ((u_long)(x1) << 16) | ((u_long)(y0) << 32) | ((u_long)(y1) << 48))
#define SET_TEST(zte, ztst) (((u_long)(zte) << 16) | ((u_long)(ztst) << 17))
#define SET_RGBAQ(r, g, b, a, q) \
    ((u_long)(r) | ((u_long)(g) << 8) | ((u_long)(b) << 16) | ((u_long)(a) << 24) | ((u_long)(q) << 32))
#define SET_XYZ(x, y, z) ((u_long)(x) | ((u_long)(y) << 16) | ((u_long)(z) << 32))

int sceGsSetDefDrawEnv(sceGsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm)
{
    sceGsDrawRegs *d = (sceGsDrawRegs *)draw;

    d->frameaddr = 76;
    d->frame = SET_FRAME(0, ((w + 63) >> 6) & 0x3f, psm & 0xf, 0);
    d->zbufaddr = 78;
    if (ztest == 0)
        d->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 1);
    else
        d->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 0);
    d->xyoffsetaddr = 24;
    d->xyoffset = SET_XYOFFSET((2048 - (u_long)(w >> 1)) << 4, (2048 - (u_long)(h >> 1)) << 4);
    d->scissoraddr = 64;
    d->scissor = SET_SCISSOR(0, w - 1, 0, h - 1);
    d->prmodecontaddr = 26;
    d->prmodecont.AC = 1;
    d->colclampaddr = 70;
    d->colclamp.CLAMP = 1;
    d->dtheaddr = 69;
    if (psm & 2)
        d->dthe.DTHE = 1;
    else
        d->dthe.DTHE = 0;
    d->testaddr = 71;
    if (ztest)
        d->test = SET_TEST(1, ztest & 3);
    else
        d->test = SET_TEST(1, 1);
    asm volatile("sync");
    return 8;
}

int sceGsSetDefDrawEnv2(sceGsDrawEnv *draw, short psm, short w, short h, short ztest, short zpsm)
{
    sceGsDrawRegs *d = (sceGsDrawRegs *)draw;

    d->frameaddr = 77;
    d->frame = SET_FRAME(0, (w >> 6) & 0x3f, psm & 0xf, 0);
    d->zbufaddr = 79;
    if (ztest == 0)
        d->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 1);
    else
        d->zbuf = SET_ZBUF(sceGszbufaddr(psm, w, h), zpsm & 0xf, 0);
    d->xyoffsetaddr = 25;
    d->xyoffset = SET_XYOFFSET((2048 - (u_long)(w >> 1)) << 4, (2048 - (u_long)(h >> 1)) << 4);
    d->scissoraddr = 65;
    d->scissor = SET_SCISSOR(0, w - 1, 0, h - 1);
    d->prmodecontaddr = 26;
    d->prmodecont.AC = 1;
    d->colclampaddr = 70;
    d->colclamp.CLAMP = 1;
    d->dtheaddr = 69;
    if (psm & 2)
        d->dthe.DTHE = 1;
    else
        d->dthe.DTHE = 0;
    d->testaddr = 72;
    if (ztest)
        d->test = SET_TEST(1, ztest & 3);
    else
        d->test = SET_TEST(1, 1);
    asm volatile("sync");
    return 8;
}

int sceGsSetDefClear(sceGsClear *cp, short ztest, short x, short y, short w, short h,
                     u_char r, u_char g, u_char b, u_char a, u_int z)
{
    sceGsClearRegs *c = (sceGsClearRegs *)cp;

    c->testaaddr = 71;
    c->testa = SET_TEST(1, 1);
    c->primaddr = 0;
    c->prim = 6;
    c->rgbaqaddr = 1;
    c->rgbaq = SET_RGBAQ(r, g, b, a, 0x3f800000);
    c->xyz2aaddr = 5;
    c->xyz2a = SET_XYZ(x << 4, y << 4, z);
    c->xyz2baddr = 5;
    c->xyz2b = SET_XYZ((x + w) << 4, (y + h) << 4, z);
    c->testbaddr = 71;
    if (ztest)
        c->testb = SET_TEST(1, ztest & 3);
    else
        c->testb = SET_TEST(1, 1);
    asm volatile("sync");
    return 6;
}

int sceGsSwapDBuffDc(sceGsDBuffDc *db, int id)
{
    int r;
    sceGsPutDispEnv(&db->disp[id & 1]);
    if (id & 1)
        r = sceGsPutDrawEnv(&db->giftag1);
    else
        r = sceGsPutDrawEnv(&db->giftag0);
    return r;
}
