// VILauncher: what has to stand before the game can load. The class is partial.

struct sceCdCLOCK {
    unsigned char status, second, minute, hour, pad, day, month, year;
};

extern "C" {
int printf(const char *format, ...);
int sceCdReadClock(sceCdCLOCK *clock);
void srand(unsigned int seed);
int initEzNetCtl(void);
int GetThreadId(void);
int ChangeThreadPriority(int thread, int priority);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcSync(int mode, int *command, int *result);
int scePadInit(int mode);
}
void VIDisplayLoadingScreen(bool on);

extern int sModuleId_011E5D20[16];
extern int gPatchPresent;
extern int gPowerOffTid;
extern int gPowerOffSid;

class VILauncher {
public:
    int Init(bool restart);

    int f0;
    int f4;
    char user[256];             // 0x008
    char password[256];         // 0x108
};

int VILauncher::Init(bool restart)
{
    int command;
    int result;
    sceCdCLOCK clock;
    f0 = 0;
    f4 = 0;
    sceCdReadClock(&clock);
    srand(clock.second);
    for (int i = 0; i < 16; i++)
        sModuleId_011E5D20[i] = -1;
    gPowerOffTid = -1;
    gPowerOffSid = -1;
    gPatchPresent = 0;
    VIDisplayLoadingScreen(false);
    printf("za\n");
    printf("zb\n");
    initEzNetCtl();
    printf("zc\n");
    ChangeThreadPriority(GetThreadId(), 2);
    sceMcGetInfo(0, 0, 0, 0, 0);
    sceMcSync(0, &command, &result);
    scePadInit(0);
    user[0] = 0;
    password[0] = 0;
    VIDisplayLoadingScreen(true);
    return 0;
}
