// The CD stream requests that go to the sound processor (srs/VICdStream): cancelling, asking whether the disk is ready, waiting.

extern "C" {
int sceSifCheckStatRpc(void *client);
int sceSifCallRpc(void *client, int number, int mode, void *send, int sendSize, void *receive, int receiveSize, void (*end)(void *), void *endParam);
void RotateThreadReadyQueue(int priority);
}

struct VICdStreamAnswer {
    int result;
    int pad4[15];
};

extern int sPending;
extern int sStatus_011E2644;
extern int sSend_011E25C0;
extern VICdStreamAnswer sRecv_011E2600;
extern char sSifClient_011E2580[];

// Sends sSend_011E25C0 to the processor; the answer comes in sRecv_011E2600, at once or (async) later.
int FlushIop(int async)
{
    if (sceSifCheckStatRpc(sSifClient_011E2580))
        return -1;
    sceSifCallRpc(sSifClient_011E2580, 0x80F0, async != 0, &sSend_011E25C0, 64, &sRecv_011E2600, 64, 0, 0);
    return 0;
}

int VICdStreamSync(int poll)
{
    if (poll == 0) {
        for (;;) {
            if (!sPending)
                return 0;
            RotateThreadReadyQueue(1);
        }
    }
    return sPending != 0;
}

int VICdStreamCancel()
{
    if (sPending != 1) {
        sStatus_011E2644 = 0;
        return -1;
    }
    sSend_011E25C0 = 6;
    if (FlushIop(0) < 0) {
        sStatus_011E2644 = 1;
        return -1;
    }
    sStatus_011E2644 = 0;
    sPending = 2;
    return 0;
}

int VICdStreamDiskReady()
{
    if (sPending) {
        sStatus_011E2644 = 2;
        return -1;
    }
    sSend_011E25C0 = 5;
    if (FlushIop(0) < 0) {
        sStatus_011E2644 = 1;
        return -1;
    }
    sStatus_011E2644 = sRecv_011E2600.result;
    return sStatus_011E2644 ? -1 : 0;
}
