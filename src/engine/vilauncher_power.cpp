// srs/VILauncher: the thread that waits for the power button, and starting the online game. The classes are partial.

struct SemaParam {
    int currentCount;
    int maxCount;               // 0x04
    int initCount;              // 0x08
    int waitThreads;
    unsigned int attr;
    unsigned int option;        // 0x14
};

struct ThreadParam {
    int status;                 // 0x00
    void (*entry)(void *);      // 0x04
    void *stack;                // 0x08
    int stackSize;              // 0x0C
    void *gpReg;                // 0x10
    int initPriority;           // 0x14
    int currentPriority;
    unsigned int attr;
    unsigned int option;
};

extern "C" {
int CreateSema(SemaParam *parameters);
int DeleteSema(int semaphore);
int SignalSema(int semaphore);
int GetThreadId(void);
int CreateThread(ThreadParam *parameters);
int StartThread(int thread, void *argument);
int DeleteThread(int thread);
int ReferThreadStatus(int thread, void *status);
int ChangeThreadPriority(int thread, int priority);
int RotateThreadReadyQueue(int priority);
char *strcpy(char *to, const char *from);
}

extern int gPowerOffTid;
extern int gPowerOffSid;
extern int gPowerOffTerminate;
extern char stack_011E5D60[8192];
extern char _gp[];
void PowerOffThread(void *argument) __asm__("PowerOffThread__FPv_0106BA28");

void preparePowerOff()
{
    if (gPowerOffTid == -1 && gPowerOffSid == -1) {
        ThreadParam thread;
        SemaParam semaphore;
        semaphore.maxCount = 1;
        semaphore.initCount = 0;
        semaphore.option = 0;
        gPowerOffSid = CreateSema(&semaphore);
        ChangeThreadPriority(GetThreadId(), 2);
        thread.stackSize = 8192;
        thread.gpReg = _gp;
        thread.entry = PowerOffThread;
        thread.stack = stack_011E5D60;
        thread.initPriority = 1;
        gPowerOffTid = CreateThread(&thread);
        gPowerOffTerminate = 0;
        StartThread(gPowerOffTid, (void *)gPowerOffSid);
    }
}

void unpreparePowerOff()
{
    if (gPowerOffTid != -1 && gPowerOffSid != -1) {
        gPowerOffTerminate = 1;
        SignalSema(gPowerOffSid);
        while (ReferThreadStatus(gPowerOffTid, 0) != 16)
            RotateThreadReadyQueue(1);
        DeleteThread(gPowerOffTid);
        DeleteSema(gPowerOffSid);
        gPowerOffTid = -1;
        gPowerOffSid = -1;
    }
}

class VIGameOptions {
public:
    const char *Username() const;
    const char *Password() const;
};

VIGameOptions *VIGetGameOptions();
int station_main(int mode, const char *host, char *user, char *password, const char *a, const char *b, int port);

class VILauncher {
public:
    void UnpreparePowerOff();
    int Station(int mode, const char *host, const char *a, const char *b, int port);

    int f0, f4;
    char user[256];             // 0x008
    char password[256];         // 0x108
};

int VILauncher::Station(int mode, const char *host, const char *a, const char *b, int port)
{
    strcpy(user, VIGetGameOptions()->Username());
    strcpy(password, VIGetGameOptions()->Password());
    return station_main(mode, host, user, password, a, b, port);
}

void VILauncher::UnpreparePowerOff()
{
    unpreparePowerOff();
}
