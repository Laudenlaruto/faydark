// Playing the sound of a movie (srs/audioDec): the sound processor plays a buffer that the decoder fills. The structure is partial.

extern "C" {

struct sceSifDmaData {
    void *data;
    void *addr;
    int size;
    int mode;
};

int sceSdRemote(int mode, int function, ...);
void FlushCache(int mode);
unsigned int sceSifSetDma(sceSifDmaData *data, int count);
int sceSifDmaStat(unsigned int id);

struct AudioDec {
    int state;                  // 0x00
    char pad4[0x44 - 4];
    int iopBuffer;              // 0x44
    int iopBufferSize;          // 0x48
    int f4C;
    int iopPausePosition;       // 0x50
    int iopBytes;               // 0x54
    int iopZeros;               // 0x58
    int f5C;
};

void changeMasterVolume(unsigned int volume);
int changeInputVolume(unsigned int volume);

int audioDecDelete(AudioDec *decoder)
{
    changeMasterVolume(0);
    return 1;
}

int audioDecIsPreset(AudioDec *decoder)
{
    return decoder->iopBytes >= decoder->iopBufferSize;
}

void audioDecStart(AudioDec *decoder)
{
    changeInputVolume(0x7FFF);
    sceSdRemote(1, 0x80E0, 0, 0x13, decoder->iopBuffer, (decoder->iopBufferSize / 1024) * 1024,
                decoder->iopBuffer + decoder->iopPausePosition);
    decoder->state = 2;
}

int audioDecPause(AudioDec *decoder)
{
    decoder->state = 3;
    changeInputVolume(0);
    decoder->iopPausePosition = (sceSdRemote(1, 0x80E0, 0, 2, 0, 0) & 0x00FFFFFF) - decoder->iopBuffer;
    return sceSdRemote(1, 0x80D0, 0, 0, decoder->iopZeros, 0x4000, decoder->f5C);
}

void audioDecResume(AudioDec *decoder)
{
    changeInputVolume(0x7FFF);
    sceSdRemote(1, 0x80E0, 0, 0x13, decoder->iopBuffer, (decoder->iopBufferSize / 1024) * 1024,
                decoder->iopBuffer + decoder->iopPausePosition);
    decoder->state = 2;
}

int sendToIOP(void *to, void *from, int size)
{
    sceSifDmaData transfer;
    if (size <= 0)
        return 0;
    transfer.data = from;
    transfer.addr = to;
    transfer.size = size;
    transfer.mode = 0;
    FlushCache(0);
    unsigned int id = sceSifSetDma(&transfer, 1);
    while (sceSifDmaStat(id) >= 0)
        ;
    return size;
}

void changeMasterVolume(unsigned int volume)
{
    for (int core = 0; core < 2; core++) {
        sceSdRemote(1, 0x8010, core | 0x0980, volume);
        sceSdRemote(1, 0x8010, core | 0x0A80, volume);
    }
}

int changeInputVolume(unsigned int volume)
{
    sceSdRemote(1, 0x8010, 0x0F80, volume);
    return sceSdRemote(1, 0x8010, 0x1080, volume);
}

}
