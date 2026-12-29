// The EE: its DMA channels, the modules of the IOP, waiting, and what the file system does not have.

struct sceDmaChan;
struct SemaParam {
    int currentCount;           // 0x00
    int maxCount;               // 0x04
    int initCount;              // 0x08
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;        // 0x14
};

extern "C" {
int printf(const char *format, ...);
int sceDmaReset(int mode);
sceDmaChan *sceDmaGetChan(int channel);
void sceDmaSendN(sceDmaChan *channel, void *data, int size);
int sceSifLoadModule(const char *name, int size, const char *arguments);
int CreateSema(SemaParam *parameters);
int DeleteSema(int id);
int WaitSema(int id);
int SetAlarm(unsigned short time, void (*callback)(int, unsigned short, void *), void *data);
}

class VIString {
public:
    static int snprintf(char *text, int size, const char *format, ...);
};

#define D_STAT ((volatile unsigned int *)0x1000E010)
#define D_PCR ((volatile unsigned int *)0x1000E020)

void VIEEDMAReset()
{
    sceDmaReset(1);
    *D_PCR |= 2;
}

void VIEEDMASendN(int channel, void *data, int size)
{
    sceDmaChan *dma = sceDmaGetChan(channel);
    if (channel == 1) {
        *D_STAT = 2;
        return sceDmaSendN(dma, data, size);
    }
    sceDmaSendN(dma, data, size);
}

// Until it is there.
// (a goto, not a loop: retail has none of the nops that our compiler puts in front of a loop, 29 instructions against 31)
void VIEELoadIrx(const char *name, int size, const char *arguments)
{
    char path[256];
    printf("Loading module %s\n", name);
    VIString::snprintf(path, sizeof(path), "cdrom0:\\MODULES\\%s;1", name);
again:
    if (sceSifLoadModule(path, size, arguments) < 0)
        goto again;
}

void VIEELoadIrx2(const char *name, int size, const char *arguments)
{
    char path[256];
    printf("Loading module %s\n", name);
    VIString::snprintf(path, sizeof(path), "cdrom0:\\MODULES2\\%s;1", name);
again:
    if (sceSifLoadModule(path, size, arguments) < 0)
        goto again;
}

void VIEEFileDelayTh(int id, unsigned short time, void *semaphore);

void VIEEFileDelay(int time)
{
    SemaParam parameters;
    parameters.maxCount = 1;
    parameters.initCount = 0;
    parameters.option = 0;
    int semaphore = CreateSema(&parameters);
    SetAlarm(time, VIEEFileDelayTh, (void *)semaphore);
    WaitSema(semaphore);
    DeleteSema(semaphore);
}

// The library asks for it; there are no descriptors to control.
extern "C" int fcntl(int fd, ...)
{
    return 1;
}

extern "C" int _fcntl(int fd, ...)
{
    return 1;
}
