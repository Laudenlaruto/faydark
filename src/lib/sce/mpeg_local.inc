/* Sony SDK libmpeg: what its files share. */

typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned long u_long;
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
    int type;                   /* 0x00 */
    long pts;                   /* 0x08 */
    long dts;                   /* 0x10 */
    long pad;
} sceMpegCbData;

typedef struct {
    int (*func)(sceMpeg *mp, void *cbdata, void *anyData);
    void *data;
    void *gp;
} mpeg_cb;

typedef struct {
    u_char *base;
    u_int size;
    u_char *cur;
    u_char *dyn;
} mpeg_alalc;

typedef struct {
    void *data;                 /* 0x00 */
    int width;                  /* 0x04 */
    int height;                 /* 0x08 */
    int mbWidth;                /* 0x0C */
    int mbHeight;               /* 0x10 */
    int u14;
    long pts;                   /* 0x18 */
    long dts;                   /* 0x20 */
    int used;                   /* 0x28 */
    int flags[6];               /* 0x2C: the bits of the picture's flags */
    int centerOff[6];           /* 0x44 */
    int dispWidth;              /* 0x5C */
    int dispHeight;             /* 0x60 */
    int pad64;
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

#define REG(a) (*(volatile u_int *)(a))
#define D_ENABLER 0x1000F520
#define D_ENABLEW 0x1000F590
#define D3_CHCR 0x1000B000
#define D3_QWC 0x1000B020
#define D4_CHCR 0x1000B400
#define D4_MADR 0x1000B410
#define D4_QWC 0x1000B420
#define D4_TADR 0x1000B430
#define D_STAT 0x1000E010
#define D3_MADR 0x1000B010
#define D9_CHCR 0x1000D400
#define D9_QWC 0x1000D420
#define D9_TADR 0x1000D430
#define D9_SADR 0x1000D480
#define IPU_CMD 0x10002000
#define IPU_CTRL 0x10002010
#define IPU_BP 0x10002020

extern int DIntr(void);
extern int EIntr(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern int scePrintf(const char *fmt, ...);
extern void FlushCache(int mode);
extern int sceIpuSync(int mode, unsigned short timeout);
extern void sceIpuStopDMA(void *env);
extern void sceIpuRestartDMA(void *env);
extern int _dispatchMpegCallback(sceMpeg *mp, void *cb);
extern int _dispatchMpegCbNodata(sceMpeg *mp);
extern int _ipuVdec(mpeg_sys *d, int table);
extern int _slice0(mpeg_sys *d, int total);
extern int _waitBdecOut(mpeg_sys *d);
extern void _doMC(mpeg_sys *d, int no);
extern void _initSeq(sceMpeg *mp);
extern void _dispRefImage(mpeg_sys *d, mpeg_img *img, int count);
extern void _dispRefImageField(mpeg_sys *d, mpeg_img *top, mpeg_img *bottom, int count);

void _Error(mpeg_sys *d, const char *msg);
void _Error1(mpeg_sys *d, const char *fmt, int arg);
void _waitIpuIdle(mpeg_sys *d);
long _waitIpuIdle64(mpeg_sys *d);
u_int _peepBit(mpeg_sys *d, int n);
void _flushBuf(mpeg_sys *d, int n);
u_int _nextBit(mpeg_sys *d, int n);
void _nextStartCode(mpeg_sys *d);
void _pictureHeader(mpeg_sys *d);
void _extensionAndUserData(mpeg_sys *d);
void _extrainfo(mpeg_sys *d);
void _updateTempTackData(mpeg_sys *d, int ref);
void _groupOfPicturesHeader(mpeg_sys *d);
void _sequenceHeader(mpeg_sys *d);
void _sendIpuCommand(mpeg_sys *d, u_int cmd);
int _sliceB(mpeg_sys *d);
int _mbAddressIncrement(mpeg_sys *d);
void _ipuSetMPEG1(int on);
void _ErrMessage(const char *msg);
int _isOutSizeOK(mpeg_sys *d, mpeg_img *img);
void _markOutput(mpeg_sys *d);
void _cpr8(mpeg_sys *d, mpeg_img *img);
void _csc_storeRefImage(mpeg_sys *d, mpeg_img *img);
void _getPtsDtsFlags(mpeg_sys *d, mpeg_img *img, long *pts, long *dts, u_long *flags);
