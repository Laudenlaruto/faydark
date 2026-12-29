// The film player. Built with -finline-functions: small functions stand at the end of the unit in retail, and what is
// defined before playPss() is expanded in it.
// A film from the disc, its picture and sound taken apart by the MPEG library, shown until it ends or somebody stops it.

typedef unsigned long u_long;

struct sceMpeg {
    int width;                  // 0x00
    int height;                 // 0x04
    int frameCount;             // 0x08
    int unknown0C[15];
};

struct AudioDec;

// The places in memory for the pieces of the player.
struct PssWork {
    unsigned char *mpeg;        // 0x00
    int mpegSize;               // 0x04
    void *picture;              // 0x08
    unsigned int tags;          // 0x0C: for the transfer of a picture, one set for each half frame
    unsigned char *demux;       // 0x10
    int demuxSize;              // 0x14
    unsigned char *sound;       // 0x18
    int soundSize;              // 0x1C
    int iopBuffer;              // 0x20
    int iopBufferSize;          // 0x24
    unsigned char *zeros;       // 0x28
    int iopZeros;               // 0x2C
};

struct sceMpegCbData {
    int type;
    char *errMessage;           // 0x04
};

struct sceMpegCbDataStr {
    int type;
    int unknown4;
    unsigned char *data;        // 0x08
    unsigned int len;           // 0x0C
};

struct sceGsDispEnv {
    u_long pmode;
    u_long smode2;
    struct {
        u_long base : 9;
        u_long width : 6;
        u_long format : 5;
        u_long pad20 : 12;
        u_long x : 11;
        u_long y : 11;
        u_long pad54 : 10;
    } dispfb;                   // 0x10
    u_long display;
    u_long bgcolor;
};

#define T1_COUNT ((volatile unsigned int *)0x10000800)
#define T1_MODE ((volatile unsigned int *)0x10000810)
#define GS_PMODE ((volatile u_long *)0x12000000)
#define GS_DISPFB1 ((volatile u_long *)0x12000070)
#define GS_DISPLAY1 ((volatile u_long *)0x12000080)
#define GS_DISPFB2 ((volatile u_long *)0x12000090)
#define GS_DISPLAY2 ((volatile u_long *)0x120000A0)
#define GS_EXTBUF ((volatile u_long *)0x120000D0)
#define D4_CHCR ((volatile unsigned int *)0x1000B400)
#define D4_MADR ((volatile unsigned int *)0x1000B410)
#define D4_QWC ((volatile unsigned int *)0x1000B420)

#define MUX_SIZE 0x4000
#define TAGS_SIZE 0x1A500

extern "C" {
extern int isStarted;
extern AudioDec audioDec;
extern int (*fileRead)(void *, int);
extern int bgDuration;
extern unsigned char muxBuff[MUX_SIZE];
extern int muxBuffFullness;
extern unsigned int path3tag;
extern unsigned char *demuxBuff;
extern int demuxBuffSize;
extern unsigned char *demuxBuffPast;
extern unsigned char *demuxBuffPresent;
extern unsigned char *demuxBuffFuture;
extern sceMpeg sMp;

int printf(const char *format, ...);
void *memcpy(void *to, const void *from, unsigned int size);
int sceGsSyncV(int mode);
int sceGsSyncPath(int mode, unsigned short timeout);
void sceGsResetGraph(short mode, short interlaced, short system, short field);
void sceGsResetPath();
void sceGsSetDefDispEnv(sceGsDispEnv *env, short format, short width, short height, short x, short y);
void sceGsPutDispEnv(sceGsDispEnv *env);
int sceMpegInit();
int sceMpegCreate(sceMpeg *mpeg, unsigned char *work, int size);
int sceMpegReset(sceMpeg *mpeg);
int sceMpegDelete(sceMpeg *mpeg);
int sceMpegIsEnd(sceMpeg *mpeg);
int sceMpegGetPicture(sceMpeg *mpeg, void *picture, int size);
int sceMpegDemuxPss(sceMpeg *mpeg, unsigned char *from, int size);
void *sceMpegAddCallback(sceMpeg *mpeg, int type, int (*callback)(sceMpeg *, sceMpegCbData *, void *), void *data);
void *sceMpegAddStrCallback(sceMpeg *mpeg, int type, int channel, int (*callback)(sceMpeg *, sceMpegCbDataStr *, void *), void *data);
int sceSdRemoteInit();
int sceSdRemote(int wait, int command, ...);
void setLoadImageTags(unsigned int tags, void *image, int x, int y, int width, int height);
void setLoadImageTagsTile(unsigned int tags, void *image, int x, int y, int width, int height);
void loadImage(unsigned int tags);
int audioDecCreate(AudioDec *decoder, unsigned char *data, int size, int iopBuffer, int iopBufferSize, unsigned char *zeros, int iopZeros, int zerosSize);
void audioDecBeginPut(AudioDec *decoder, unsigned char **first, int *firstSize, unsigned char **second, int *secondSize);
void audioDecEndPut(AudioDec *decoder, int size);
int audioDecIsPreset(AudioDec *decoder);
void audioDecStart(AudioDec *decoder);
void audioDecReset(AudioDec *decoder);
int audioDecSendToIOP(AudioDec *decoder);

int videoCallback(sceMpeg *mpeg, sceMpegCbDataStr *string, void *data);
int nodataCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data);
int audioCallback(sceMpeg *mpeg, sceMpegCbDataStr *string, void *data);
int backgroundCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data);
int errorCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data);
int fillBuff(sceMpeg *mpeg, int wait);
int clearBackground(unsigned int color);

void playPssInit(int (*read)(void *, int), PssWork *work)
{
    path3tag = work->tags;
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    audioDecCreate(&audioDec, work->sound, work->soundSize, work->iopBuffer, work->iopBufferSize, work->zeros, work->iopZeros, 0x800);
    isStarted = 0;
    clearBackground(0x80404040);
    sceMpegCreate(&sMp, work->mpeg, work->mpegSize);
    sceMpegAddStrCallback(&sMp, 0, 0, videoCallback, 0);
    sceMpegAddStrCallback(&sMp, 2, 0, audioCallback, 0);
    sceMpegAddCallback(&sMp, 1, nodataCallback, 0);
    sceMpegAddCallback(&sMp, 4, backgroundCallback, 0);
    sceMpegAddCallback(&sMp, 0, errorCallback, 0);
    muxBuffFullness = 0;
    demuxBuff = work->demux;
    demuxBuffSize = work->demuxSize;
    demuxBuffPast = demuxBuff + 16;
    demuxBuffPresent = demuxBuff;
    demuxBuffFuture = demuxBuff + 16;
    fileRead = read;
    while (fillBuff(&sMp, 1))
        ;
}

// The picture data of the film goes into a ring.
int videoCallback(sceMpeg *mpeg, sceMpegCbDataStr *string, void *data)
{
    int room = demuxBuffPresent - demuxBuffPast;
    if (room < 0)
        room += demuxBuffSize;
    if (room == 0 && demuxBuffPresent == demuxBuffFuture)
        room = demuxBuffSize;
    if (room < string->len)
        return 0;
    int rest = demuxBuffPast - demuxBuff + string->len - demuxBuffSize;
    if (rest > 0) {
        memcpy((void *)(((unsigned int)demuxBuffPast & 0x0FFFFFFF) | 0x20000000), string->data, string->len - rest);
        memcpy((void *)(((unsigned int)demuxBuff & 0x0FFFFFFF) | 0x20000000), string->data + (string->len - rest), rest);
        demuxBuffPast = demuxBuff + rest;
    } else {
        memcpy((void *)(((unsigned int)demuxBuffPast & 0x0FFFFFFF) | 0x20000000), string->data, string->len);
        demuxBuffPast += string->len;
    }
    return 1;
}

// The decoder wants more: the next piece of the ring.
int nodataCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data)
{
    demuxBuffPresent = demuxBuffFuture;
    int size = demuxBuffPast - demuxBuffFuture;
    if (size < 0)
        size += demuxBuffSize;
    while (size < 0x1000) {
        if (!fillBuff(mpeg, 1)) {
            printf("End of stream presumed\n");
            size += 15;
            break;
        }
        size = demuxBuffPast - demuxBuffFuture;
        if (size < 0)
            size += demuxBuffSize;
    }
    int length = size & ~15;
    if (length > 0x1000)
        length = 0x1000;
    unsigned char *next = demuxBuffPresent + length;
    if (next > demuxBuff + demuxBuffSize) {
        length = demuxBuff + demuxBuffSize - demuxBuffPresent;
        next = demuxBuffPresent + length;
    }
    *D4_QWC = length / 16;
    *D4_MADR = (unsigned int)demuxBuffPresent;
    *D4_CHCR = 0x101;
    demuxBuffFuture = next;
    if (next >= demuxBuff + demuxBuffSize)
        demuxBuffFuture = next - demuxBuffSize;
    return 1;
}

// The sound of the film goes into the ring of the decoder, in one or two pieces.
int audioCallback(sceMpeg *mpeg, sceMpegCbDataStr *string, void *data)
{
    unsigned char *first;
    int firstSize;
    unsigned char *second;
    int secondSize;
    audioDecBeginPut(&audioDec, &first, &firstSize, &second, &secondSize);
    string->len -= 4;
    string->data += 4;
    int rest = string->len - firstSize;
    if (firstSize + secondSize < string->len)
        return 0;
    if (rest > 0) {
        memcpy(first, string->data, string->len - rest);
        memcpy(second, string->data + (string->len - rest), rest);
    } else {
        memcpy(first, string->data, string->len);
    }
    audioDecEndPut(&audioDec, string->len);
    return 1;
}

// Something to do while the picture unit works.
int backgroundCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data)
{
    unsigned int end = *T1_COUNT + bgDuration;
    while (*T1_COUNT < end)
        fillBuff(mpeg, 0);
    return 1;
}

int errorCallback(sceMpeg *mpeg, sceMpegCbData *what, void *data)
{
    printf("MPEG decoding error: '%s'\n", what->errMessage);
    while (1)
        ;
}

// Hands the next piece of the file to the library; reads on when the buffer is empty. What the library took, or 0.
inline int fillBuff(sceMpeg *mpeg, int wait)
{
    unsigned char *from;
    if (muxBuffFullness) {
        from = muxBuff + MUX_SIZE - muxBuffFullness;
    } else {
        do {
            muxBuffFullness = fileRead(muxBuff, MUX_SIZE);
            if (!muxBuffFullness && !wait)
                return 0;
        } while (!muxBuffFullness);
        from = muxBuff;
    }
    int taken = sceMpegDemuxPss(mpeg, from, muxBuffFullness);
    muxBuffFullness -= taken;
    return taken;
}

// Fills the screen with black.
inline int clearBackground(unsigned int color)
{
    static unsigned int backTile[256];
    unsigned int *tile = (unsigned int *)(((unsigned int)backTile & 0x0FFFFFFF) | 0x20000000);
    for (int i = 0; i < 256; i++)
        tile[i] = 0xFF000000;
    setLoadImageTagsTile(path3tag, backTile, 0, 0, 640, 896);
    loadImage(path3tag);
    return sceGsSyncPath(0, 0);
}

#ifdef NONMATCHING
// 304 of 414. Retail has the block of the failure in front of the loop, takes the addresses of DISPFB2, DISPLAY2 and DISPLAY1 out of the
// loop (kept on the stack), and differs in registers for it. Tried for the block: while, for, do, goto, return and break behind it,
// functions expanded in place; none moves it.
// 111 rows by exact comparison. The picture as the condition of a loop (`while (startPicture() < 0) { failure }`), which has the shape of retail's branch
// back to the block: 105, but the block still does not move. The three addresses follow from the loop's length, so they wait for the block as well.
void playPss(int (*read)(void *, int), PssWork *work, int (*stop)())
{
    sceMpeg mpeg;
    sceGsDispEnv env;
    sceGsSyncV(0);
    *GS_PMODE = 0x7F20;
    sceGsResetGraph(0, 1, 2, 0);
    sceGsResetPath();
    path3tag = work->tags;
    sceMpegInit();
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    int field = 1;
    int count = 0;
    audioDecCreate(&audioDec, work->sound, work->soundSize, work->iopBuffer, work->iopBufferSize, work->zeros, work->iopZeros, 0x800);
    isStarted = 0;
    clearBackground(0x80404040);
    sceMpegCreate(&mpeg, work->mpeg, work->mpegSize);
    sceMpegAddStrCallback(&mpeg, 0, 0, videoCallback, 0);
    sceMpegAddStrCallback(&mpeg, 2, 0, audioCallback, 0);
    sceMpegAddCallback(&mpeg, 1, nodataCallback, 0);
    sceMpegAddCallback(&mpeg, 4, backgroundCallback, 0);
    sceMpegAddCallback(&mpeg, 0, errorCallback, 0);
    muxBuffFullness = 0;
    demuxBuff = work->demux;
    demuxBuffSize = work->demuxSize;
    demuxBuffPast = demuxBuff + 16;
    demuxBuffPresent = demuxBuff;
    demuxBuffFuture = demuxBuff + 16;
    fileRead = read;
    while (fillBuff(&mpeg, 1))
        ;
    sceGsSetDefDispEnv(&env, 0, 640, 448, 0, 0);
    env.dispfb.width = 10;
    sceGsPutDispEnv(&env);
    while (sceGsSyncV(0) == 1)
        ;
    while (!sceMpegIsEnd(&mpeg)) {
        *T1_MODE = 0x83;
        *T1_COUNT = 0;
        if (sceMpegGetPicture(&mpeg, work->picture, 0x460) < 0) {
            printf("sceMpegGetPicture failed\n");
            while (1)
                ;
        }
        if (mpeg.frameCount == 0) {
            int x = (640 - mpeg.width) / 2;
            int y = (448 - mpeg.height) / 2;
            setLoadImageTags(path3tag, work->picture, x, y, mpeg.width, mpeg.height);
            setLoadImageTags(path3tag + TAGS_SIZE, work->picture, x, y + 448, mpeg.width, mpeg.height);
            bgDuration = (int)((float)mpeg.width * (float)mpeg.height * 0.000151f);
        }
        sceGsSyncPath(0, 0);
        loadImage(field ? path3tag + TAGS_SIZE : path3tag);
        audioDecSendToIOP(&audioDec);
        if (!isStarted && audioDecIsPreset(&audioDec)) {
            audioDecStart(&audioDec);
            isStarted = 1;
        }
        while (*T1_COUNT < 500)
            fillBuff(&mpeg, 1);
        while (sceGsSyncV(0) == 1)
            ;
        if (count > 6) {
            if (field) {
                field = 0;
                env.dispfb.base = 140;
            } else {
                field = 1;
                env.dispfb.base = 0;
            }
            sceGsPutDispEnv(&env);
            if (count < 8)
                *GS_PMODE = 0x7F20;
            else
                *GS_PMODE = 0x7F23;
            int buffer = (int)env.dispfb.base | 10 << 9;
            *GS_DISPFB2 = buffer;
            *GS_DISPLAY2 = 0x1BF9FF0183227C;
            *GS_DISPFB1 = buffer;
            *GS_DISPLAY1 = 0x1BF9FF0183327D;
            *GS_EXTBUF = 0;
        }
        count++;
        if (stop && stop())
            break;
    }
    sceGsSyncV(0);
    *GS_PMODE = 0x7F20;
    audioDecReset(&audioDec);
    sceMpegReset(&mpeg);
    sceMpegDelete(&mpeg);
}
#endif

int playPssFree()
{
    audioDecReset(&audioDec);
    sceMpegReset(&sMp);
    return sceMpegDelete(&sMp);
}
}
