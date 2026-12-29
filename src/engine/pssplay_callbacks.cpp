// The film player: what the MPEG library calls, and the end of a film.

struct sceMpeg { int unknown[18]; };
struct AudioDec;
struct StrFile {
    int isOnCD;                 // 0x00
    char pad4[40];
    void *iopBuf;               // 0x2C
    int fd;                     // 0x30
};
struct sceMpegCbDataError {
    int type;
    char *errMessage;           // 0x04
};

struct sceMpegCbDataStr {
    int type;
    int unknown4;
    unsigned char *data;        // 0x08
    unsigned int len;           // 0x0C
};

#define T1_COUNT ((volatile unsigned int *)0x10000800)

extern "C" {
extern int bgDuration;
extern sceMpeg sMp;
extern AudioDec audioDec;
extern StrFile infile;
int printf(const char *format, ...);
int fillBuff(sceMpeg *mpeg, void *data);
void audioDecReset(AudioDec *decoder);
int sceMpegReset(sceMpeg *mpeg);
int sceMpegDelete(sceMpeg *mpeg);
int sceCdStStop();
int sceSifFreeIopHeap(void *p);
int sceClose(int fd);

// Something to do while the picture unit works.
int backgroundCallback(sceMpeg *mpeg, void *data)
{
    unsigned int end = *T1_COUNT + bgDuration;
    while (*T1_COUNT < end)
        fillBuff(mpeg, 0);
    return 1;
}

int errorCallback(sceMpeg *mpeg, sceMpegCbDataError *data)
{
    printf("MPEG decoding error: '%s'\n", data->errMessage);
    while (1)
        ;
}

int playPssFree()
{
    audioDecReset(&audioDec);
    sceMpegReset(&sMp);
    return sceMpegDelete(&sMp);
}

int strFileClose()
{
    StrFile *file = &infile;
    if (file->isOnCD) {
        sceCdStStop();
        sceSifFreeIopHeap(file->iopBuf);
    } else {
        sceClose(file->fd);
    }
    return 1;
}
}

extern "C" {
void *memcpy(void *to, const void *from, unsigned int size);
void audioDecBeginPut(AudioDec *decoder, unsigned char **first, int *firstSize, unsigned char **second, int *secondSize);
void audioDecEndPut(AudioDec *decoder, int size);

#ifdef NONMATCHING
// 26/52: other registers for the two pieces.
// The sound of the film goes into the ring of the decoder, in one or two pieces.
int audioCallback(sceMpeg *mpeg, sceMpegCbDataStr *string, void *data)
{
    unsigned char *first;
    int firstSize;
    unsigned char *second;
    int secondSize;
    audioDecBeginPut(&audioDec, &first, &firstSize, &second, &secondSize);
    string->data += 4;
    string->len -= 4;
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
#endif
}
