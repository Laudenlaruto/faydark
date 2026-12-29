// The EE's own instructions, which C++ has no words for: waiting for a DMA channel, and leaving an interrupt.
// Retail has them at 0x010F9B64 to 0x010F9B84 (VIEEDMASync), 0x010F9BBC to 0x010F9BD4 (VIEEDMAIsBusy), and `sync; ei` at
// 0x010CB570 (VIEEFileDelayTh), 0x011345E0 (VITimer::Handler), 0x01114B8C (VIEERasterDMACHandler) and 0x01150BA0 (sAlarmCallback).

struct sceDmaChan;

extern "C" {
sceDmaChan *sceDmaGetChan(int channel);
int sceDmaSync(sceDmaChan *channel, int mode, int timeout);
int iSignalSema(int semaphore);
int iWakeupThread(int thread);
}

#define T0_MODE ((volatile unsigned int *)0x10000010)

static inline void exitHandler()
{
    asm volatile("sync\n\tei");
}

// Until the channel that D_PCR names is done.
static inline void waitForChannel()
{
    asm volatile(".set noreorder\n\tsync\n1:\tnop\n\tnop\n\tnop\n\tnop\n\tnop\n\tbc0f 1b\n\tnop\n\tnop\n\t.set reorder");
}


void VIEEDMASync(int channel)
{
    static int First = 1;
    if (channel == 1) {
        if (!First)
            waitForChannel();
        First = 0;
    } else {
        sceDmaSync(sceDmaGetChan(channel), 0, 0);
    }
}

#ifdef NONMATCHING
// Exact, but its block holds ordinary instructions too (li, addi, sw round `bc0f`): it stays assembly (0x010f9bb8).
static inline int channelIsBusy()
{
    int busy;
    asm volatile(".set noreorder\n\tli $7, 1\n\tsync\n\tbc0f 1f\n\tnop\n\tnop\n\taddi $7, $7, -1\n1:\tsw $7, %0\n\t.set reorder" : "=m"(busy) : : "$7");
    return busy;
}

int VIEEDMAIsBusy()
{
    return channelIsBusy();
}
#endif

void VIEEFileDelayTh(int id, unsigned short time, void *semaphore)
{
    iSignalSema((int)semaphore);
    exitHandler();
}

void VIEEDMASend(int channel, void *data);
extern void *pVIEERasterPendingDMA;

int VIEERasterDMACHandler(int channel)
{
    if (channel == 1) {
        if (pVIEERasterPendingDMA)
            VIEEDMASend(channel, pVIEERasterPendingDMA);
        pVIEERasterPendingDMA = 0;
    }
    exitHandler();
    return 0;
}

class VITimer {
public:
    static int Handler(int cause);

    static unsigned long SystemTime;
    static int TimerMode;
};

int VITimer::Handler(int cause)
{
    SystemTime += 2;
    *T0_MODE = TimerMode;
    exitHandler();
    return 0;
}

void sAlarmCallback(int id, unsigned short time, void *thread)
{
    iWakeupThread((int)thread);
    exitHandler();
}
