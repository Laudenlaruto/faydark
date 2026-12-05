// Unit main/PowerOffThread.
#include "net.h"
#include "resource.h"

struct ThreadParam {
    int status;
    void (*func)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

struct SemaParam {
    int count, maxCount, initCount, numWaitThreads, attr, option;
};

extern "C" {
int WaitSema(int);
int iSignalSema(int);
int CreateSema(SemaParam *);
int CreateThread(ThreadParam *);
int StartThread(int, void *);
int TerminateThread(int);
int iSetAlarm(unsigned short, void (*)(int, unsigned short, void *), void *);
int sceCdPOffCallback(void (*)(void *), void *);
int sceCdPowerOff(int *);
int sceDevctl(const char *, int, void *, int, void *, int);
}

extern "C" int printf(const char *, ...);
extern int sid;
extern int tid;
extern char stack_008D8E50[];
extern char D_004879F0[];

void PowerOffThread(void *)
{
    int result;

    WaitSema(sid);
    powerOffMode = 1;
    scePrintf("power off request has come.\n");
    netFree(1);
    printf("dev9 go down!\n");
    while (sceDevctl("dev9x:", 0x4402, 0, 0, 0, 0) < 0) {
    }
    printf("dev9 down\n");
    while (!sceCdPowerOff(&result) || result) {
    }
    printf("power off\n");
    for (;;) {
    }
}

void Bounce(int, unsigned short, void *)
{
    iSignalSema(sid);
}

void PowerOffHandler(void *)
{
    iSetAlarm(0x3E8, Bounce, 0);
    powerOffMode = 1;
}

#ifdef NONMATCHING
// 26/35: the ThreadParam stores are scheduled differently (the original loads func first and stores stack, stackSize, gpReg, func);
// permuter found nothing better.
void PreparePowerOff()
{
    ThreadParam tp;
    SemaParam sp;

    sp.maxCount = 0x3E8;
    sp.initCount = 0;
    sp.option = 0;
    sid = CreateSema(&sp);
    tp.func = PowerOffThread;
    tp.stack = stack_008D8E50;
    tp.stackSize = 0x2000;
    tp.gpReg = D_004879F0;
    tp.initPriority = 1;
    tid = CreateThread(&tp);
    StartThread(tid, 0);
    sceCdPOffCallback(PowerOffHandler, 0);
}
#endif

void UnpreparePowerOff()
{
    TerminateThread(tid);
    sceCdPOffCallback(0, 0);
}
