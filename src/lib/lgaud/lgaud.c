// Logitech USB audio library (lgAud), a C library linked into the game: the EE side of the audio IOP driver.
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int printf(const char *, ...);
extern int D_00447F7C[];
extern int D_00447F78[];
extern const char D_0047C2A8[]; // "lgAudEnumHint: invalid parameter (hint)\n"

int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int *D_00447F74[];
extern char D_008EA780[];

// Retail passes two extra arguments (-1 and the device) to the printf; the format has no conversions for them.
int lgAudEnumHint(int *hint)
{
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (!hint) {
        printf(D_0047C2A8, -1, D_00447F7C[0]);
        return 0x80000004;
    }
    *hint = *(int *)D_00447F78[0];
    *(int *)D_00447F78[0] = 0;
    return 0;
}

typedef struct AudBlk {
    int w[83];
} AudBlk;
typedef struct AudEnumPkt {
    int id;
    int pad4;
    int unk8;
    char padC[0x14];
    AudBlk blk;
} AudEnumPkt;

extern const char D_0047C2D8[];
extern const char D_0047C310[];

// Asks the IOP audio driver for the list of devices (0x170 bytes), copying the answer into `out` and returning the driver's id.
int lgAudEnumerate(int arg0, AudBlk *out)
{
    int r;
    AudEnumPkt *p;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (out == 0) {
        printf(D_0047C2D8);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    ((AudEnumPkt *)D_00447F74[0])->unk8 = arg0;
    if (sceSifCallRpc(D_008EA780, 1, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x170, 0, 0) == 0) {
        p = (AudEnumPkt *)D_00447F74[0];
        r = p->id;
        *out = p->blk;
        SignalSema(D_00447F7C[0]);
        return r;
    }
    printf(D_0047C310);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

extern int *D_00447F74[];
extern char D_008EA780[];
extern const char D_0047C3E0[]; // "lgAudClose: rpc call failed\n"
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

typedef struct LgOpenParam {
    unsigned char mode;
    char rest[11];
    short tail;
} LgOpenParam;
extern const char D_0047C338[]; // "lgAudOpen: invalid parameter (device)\n"
extern const char D_0047C360[]; // "lgAudOpen: invalid parameter (openparam)\n"
extern const char D_0047C390[]; // "lgAudOpen: invalid parameter (openparam->Mode)\n"
extern const char D_0047C3C0[]; // "lgAudOpen: rpc call failed\n"

// NONMATCHING 87/89: retail sets `li t2,32; move t3,zero` before the openparam copy, ours after it.
#ifdef NONMATCHING
int lgAudOpen(int device, LgOpenParam *openparam, int *handle)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (handle == 0) {
        printf(D_0047C338);
        return 0x80000004;
    }
    if (openparam == 0) {
        printf(D_0047C360);
        return 0x80000004;
    }
    if (openparam->mode == 0) {
        printf(D_0047C390);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][2] = device;
    memcpy(D_00447F74[0] + 8, openparam, sizeof(LgOpenParam));
    if (sceSifCallRpc(D_008EA780, 2, 0, D_00447F74[0], 0x30, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        *handle = D_00447F74[0][3];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C3C0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}
#endif

int lgAudClose(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 3, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C3E0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

typedef struct LgAudPkt {
    int r0;
    int p4;
    int p8;
    int unkC;
    char pad10[2];
    char unk12;
    char pad13[0xD];
    int unk20;
    char pad24[0xC];
    char data[1];
} LgAudPkt;
extern int D_00447F6C[];
extern const char D_0047C478[]; // lgAudWrite: invalid parameter (data)
extern const char D_0047C4A0[]; // lgAudWrite: invalid parameter (size)
extern const char D_0047C4D0[]; // lgAudWrite: rpc call failed
extern void *memcpy(void *, const void *, unsigned int);

// Sends `*size` bytes to the audio IOP driver.
int lgAudWrite(int arg0, int arg1, void *data, int *size)
{
    int r;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C478);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C4A0);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    ((LgAudPkt *)D_00447F74[0])->unkC = arg0;
    ((LgAudPkt *)D_00447F74[0])->unk20 = *size;
    memcpy(((LgAudPkt *)D_00447F74[0])->data, data, *size);
    ((LgAudPkt *)D_00447F74[0])->unk12 = arg1;
    if (sceSifCallRpc(D_008EA780, 9, 0, D_00447F74[0], ((*size + 0x3F) >> 4) << 4, D_00447F74[0], 0x30, 0, 0) == 0) {
        r = ((LgAudPkt *)D_00447F74[0])->r0;
        *size = ((LgAudPkt *)D_00447F74[0])->unk20;
        SignalSema(D_00447F7C[0]);
        return r;
    }
    *size = 0;
    printf(D_0047C4D0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

extern const char D_0047C4F0[]; // lgAudWriteVag: invalid parameter (data)
extern const char D_0047C518[]; // lgAudWriteVag: invalid parameter (size)
extern const char D_0047C550[]; // lgAudWriteVag: rpc call failed

int lgAudWriteVag(int arg0, int arg1, void *data, int *size)
{
    int r;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C4F0);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C518);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    ((LgAudPkt *)D_00447F74[0])->unkC = arg0;
    ((LgAudPkt *)D_00447F74[0])->unk20 = *size;
    memcpy(((LgAudPkt *)D_00447F74[0])->data, data, *size);
    ((LgAudPkt *)D_00447F74[0])->unk12 = arg1;
    if (sceSifCallRpc(D_008EA780, 0x15, 0, D_00447F74[0], ((*size + 0x3F) >> 4) << 4, D_00447F74[0], 0x30, 0, 0) == 0) {
        r = ((LgAudPkt *)D_00447F74[0])->r0;
        *size = ((LgAudPkt *)D_00447F74[0])->unk20;
        SignalSema(D_00447F7C[0]);
        return r;
    }
    *size = 0;
    printf(D_0047C550);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

extern const char D_0047C650[]; // "lgAudStartRecording: rpc call failed\n"
extern const char D_0047C678[]; // "lgAudStartPlayback: rpc call failed\n"
extern const char D_0047C6A0[]; // "lgAudStopPlayback: rpc call failed\n"
extern const char D_0047C6C8[];

int lgAudStartRecording(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 4, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C650);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudStopRecording(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 5, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C650);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudStartPlayback(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 6, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C678);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudStopPlayback(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 7, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C6A0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudResumePlayback(int arg)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 0x11, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C6C8);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

extern const char D_0047C5E0[]; // "lgAudGetRemainingPlaybackBytes: rpc call failed\n"
extern const char D_0047C618[]; // "lgAudGetAvailableRecordingBytes: rpc call failed\n"

int lgAudGetRemainingPlaybackBytes(int arg, int *out)
{
    int result;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 0x13, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x30, 0, 0) == 0) {
        result = D_00447F74[0][0];
        *out = D_00447F74[0][8];
        SignalSema(D_00447F7C[0]);
        return result;
    }
    printf(D_0047C5E0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudGetAvailableRecordingBytes(int arg, int *out)
{
    int result;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    if (sceSifCallRpc(D_008EA780, 0x12, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x30, 0, 0) == 0) {
        result = D_00447F74[0][0];
        *out = D_00447F74[0][8];
        SignalSema(D_00447F7C[0]);
        return result;
    }
    printf(D_0047C618);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

typedef struct LgAudVolumePkt {
    int r0;
    int p4;
    int p8;
    int unkC;
    unsigned char left;
    unsigned char right;
} LgAudVolumePkt;

// NONMATCHING 60/61 (both volume setters): `move t3,zero` / `lw v0,0(s0)` are scheduled the other way round.
#ifdef NONMATCHING
int lgAudSetPlaybackVolume(int arg, unsigned char left, unsigned char right)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    ((LgAudVolumePkt *)D_00447F74[0])->left = left;
    ((LgAudVolumePkt *)D_00447F74[0])->right = right;
    if (sceSifCallRpc(D_008EA780, 0xD, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C6A0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudSetRecordingVolume(int arg, unsigned char left, unsigned char right)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    ((LgAudVolumePkt *)D_00447F74[0])->left = left;
    ((LgAudVolumePkt *)D_00447F74[0])->right = right;
    if (sceSifCallRpc(D_008EA780, 0xE, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C6A0);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}
#endif

extern const char D_0047C570[]; // "lgAudGetMixer: invalid parameter (mr)\n"
extern const char D_0047C598[]; // "lgAudGetMixer: rpc call failed\n"

extern const char D_0047C5B8[]; // "lgAudSetMixer: invalid parameter (mr)\n"

typedef struct LgAudMixer {
    int w0;
    int w4;
    int w8;
    unsigned short wC;
    unsigned short wE;
} LgAudMixer;

// NONMATCHING 70/72 and 68/70: retail sets `li t2,48; move t3,zero` before the mixer copy, ours after it.
#ifdef NONMATCHING
int lgAudGetMixer(int arg, LgAudMixer *mr)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (mr == 0) {
        printf(D_0047C570);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    memcpy(D_00447F74[0] + 8, mr, sizeof(LgAudMixer));
    if (sceSifCallRpc(D_008EA780, 0xB, 0, D_00447F74[0], 0x30, D_00447F74[0], 0x30, 0, 0) == 0) {
        v = D_00447F74[0][0];
        mr->wC = ((LgAudMixer *)(D_00447F74[0] + 8))->wC;
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C598);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

int lgAudSetMixer(int arg, LgAudMixer *mr)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (mr == 0) {
        printf(D_0047C5B8);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    memcpy(D_00447F74[0] + 8, mr, sizeof(LgAudMixer));
    if (sceSifCallRpc(D_008EA780, 0xC, 0, D_00447F74[0], 0x30, D_00447F74[0], 0x30, 0, 0) == 0) {
        v = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return v;
    }
    printf(D_0047C598);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}
#endif

extern int D_00447F70[];
extern void (*D_00447F84[])(int);
extern char D_008EA7C0[];
int DeleteSema(int);
int lgAudASync(int, int *);

int lgAudDeInit(void)
{
    int sema = D_00447F7C[0];
    if (sema != -1) {
        WaitSema(sema);
        lgAudASync(0, 0);
        if (D_00447F70[0] != 0) {
            if (D_00447F84[0] != 0)
                D_00447F84[0](D_00447F70[0]);
            D_00447F70[0] = 0;
        }
        sceSifCallRpc(D_008EA780, 0x16, 0, D_008EA7C0, 0x20, D_008EA7C0, 0, 0, 0);
        *(int *)(D_008EA780 + 0x24) = 0;
        SignalSema(D_00447F7C[0]);
        DeleteSema(D_00447F7C[0]);
        D_00447F7C[0] = -1;
    }
    return 0;
}

extern const char D_0047C6F0[]; // "lgAudPrepareForReboot: error: an async call is in progress...\n"
extern const char D_0047C730[]; // "lgAudPrepareForReboot: rpc call failed\n"

int lgAudPrepareForReboot(void)
{
    int ret;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (lgAudASync(1, 0) != 0) {
        printf(D_0047C6F0);
        return 0x80000008;
    }
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = -1;
    if (sceSifCallRpc(D_008EA780, 0x14, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x20, 0, 0) == 0) {
        ret = D_00447F74[0][0];
        SignalSema(D_00447F7C[0]);
        return ret;
    }
    printf(D_0047C730);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}

extern int D_008EA938[];
int sceSifCheckStatRpc(void *);

// Waits for (mode 0) or polls the pending audio RPC; its result goes to *out.
int lgAudASync(int mode, int *out)
{
    int r;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (mode == 0) {
        do {
            r = sceSifCheckStatRpc(D_008EA780);
        } while (r);
        if (out)
            *out = D_008EA938[0];
        return r;
    } else {
        r = sceSifCheckStatRpc(D_008EA780);
        if (!r && out)
            *out = D_008EA938[0];
    }
    return r;
}

extern const char D_0047C400[]; // "lgAudRead: invalid parameter (dest)\n"
extern const char D_0047C428[]; // "lgAudRead: invalid parameter (size too big)\n"
extern const char D_0047C458[]; // "lgAudRead: rpc call failed\n"

// NONMATCHING 89/92: retail loads *size into t2 before the packet pointer into a3.
#ifdef NONMATCHING
int lgAudRead(int arg0, int arg1, void *data, int *size)
{
    int r;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C400);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C428);
        return 0x80000004;
    }
    WaitSema(D_00447F7C[0]);
    ((LgAudPkt *)D_00447F74[0])->unkC = arg0;
    ((LgAudPkt *)D_00447F74[0])->unk20 = *size;
    ((LgAudPkt *)D_00447F74[0])->unk12 = arg1;
    if (sceSifCallRpc(D_008EA780, 8, 0, D_00447F74[0], 0x30, D_00447F74[0], ((*size + 0x3F) >> 4) << 4, 0, 0) == 0) {
        r = ((LgAudPkt *)D_00447F74[0])->r0;
        memcpy(data, ((LgAudPkt *)D_00447F74[0])->data, ((LgAudPkt *)D_00447F74[0])->unk20);
        *size = ((LgAudPkt *)D_00447F74[0])->unk20;
        SignalSema(D_00447F7C[0]);
        return r;
    }
    *size = 0;
    printf(D_0047C458);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}
#endif

typedef struct AudSema {
    int count;
    int maxCount;
    int initCount;
    int waitThreads;
    int attr;
    int option;
} AudSema;
typedef struct AudRpcClient {
    char pad0[0x24];
    void *serve;
    int pad28[2];
} AudRpcClient;
typedef void *(*AudMalloc)(int);
typedef void (*AudFree)(int);

void sceSifInitRpc(int);
int sceSifBindRpc(void *, int, int);
void InvalidDCache(void *, void *);
int CreateSema(AudSema *);
void *__wrap_malloc(int);
void __wrap_free(int);
extern int D_008EA938[];
extern char D_008EA940[];
#define RPCBUF ((int *)D_008EA7C0)
extern int D_00447F68[];
extern int D_00447F6C[];
extern AudMalloc D_00447F80[];
extern int D_00447F88[];
extern const char D_0047C0C8[], D_0047C0F8[], D_0047C140[], D_0047C160[], D_0047C180[], D_0047C198[];
extern const char D_0047C1C0[], D_0047C208[], D_0047C220[], D_0047C250[], D_0047C278[];

// Binds to the audio IOP driver, checks its version and allocates the transfer buffer and the semaphore.
// NONMATCHING (size 0x4a4 vs 0x4b4): the empty delay loop is unrolled by 4 here and is not in retail, and the
// saved registers holding the string and buffer addresses come out in a different order.
#ifdef NONMATCHING
int lgAudInit(AudMalloc mallocf, AudFree freef)
{
    AudSema sema;
    int i, v, size;

    sceSifInitRpc(0);
    D_00447F78[0] = (int)D_008EA940 | 0x20000000;
    *(int *)D_00447F78[0] = 0;
    D_008EA938[0] = 0;
    for (;;) {
        if (sceSifBindRpc(D_008EA780, 0x50494C42, 0) < 0) {
            printf(D_0047C140);
            printf(D_0047C160);
            while (1)
                ;
        }
        if (((AudRpcClient *)D_008EA780)->serve)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    RPCBUF[2] = 0;
    if (sceSifCallRpc(D_008EA780, 0x10, 0, RPCBUF, 0x20, RPCBUF, 0x30, 0, 0) != 0) {
        printf(D_0047C180);
        printf(D_0047C160);
        while (1)
            ;
    }
    v = RPCBUF[2];
    if (v != 0x1090400) {
        if ((v & 0xFFFF0000) != 0x1090000) {
            printf(D_0047C198);
            v = RPCBUF[2];
            printf(D_0047C0C8, 1, 9, 4);
            printf(D_0047C0F8, v >> 24, (v >> 16) & 0xFF, (v >> 8) & 0xFF);
            printf(D_0047C160);
            while (1)
                ;
        }
        printf(D_0047C1C0);
        v = RPCBUF[2];
        printf(D_0047C0C8, 1, 9, 4);
        printf(D_0047C0F8, v >> 24, (v >> 16) & 0xFF, (v >> 8) & 0xFF);
        printf(D_0047C208);
    }
    if (!mallocf)
        mallocf = __wrap_malloc;
    if (!freef)
        freef = __wrap_free;
    D_00447F80[0] = mallocf;
    D_00447F84[0] = freef;
    if (D_00447F70[0] && D_00447F68[0] != RPCBUF[8]) {
        freef(D_00447F70[0]);
        D_00447F70[0] = 0;
    }
    if (!D_00447F70[0]) {
        if ((unsigned int)RPCBUF[8] <= 0x170) {
            D_00447F74[0] = RPCBUF;
            D_00447F68[0] = 0x170;
            D_00447F6C[0] = 0x140;
        } else {
            size = ((RPCBUF[8] + 0x3F) & ~0x3F) + 0x40;
            D_00447F70[0] = (int)mallocf(size);
            if (!D_00447F70[0]) {
                printf(D_0047C220, size);
                printf(D_0047C160);
                while (1)
                    ;
            }
            D_00447F74[0] = (int *)(((int)D_00447F70[0] + 0x3F) & ~0x3F);
            D_00447F68[0] = RPCBUF[8];
            D_00447F6C[0] = RPCBUF[8] - 0x30;
        }
    }
    if (D_00447F7C[0] == -1) {
        memset(&sema, 0, sizeof(sema));
        sema.maxCount = 1;
        sema.initCount = 1;
        sema.option = 0;
        D_00447F7C[0] = CreateSema(&sema);
        if (D_00447F7C[0] == -1) {
            printf(D_0047C250);
            printf(D_0047C160);
            while (1)
                ;
        }
    }
    InvalidDCache(D_008EA940, D_008EA940 + 0x3F);
    RPCBUF[8] = (int)D_008EA940;
    sceSifCallRpc(D_008EA780, 0x17, 0, D_008EA7C0, 0x30, D_008EA7C0, 0, 0, 0);
    printf(D_0047C278, D_00447F88[0], D_00447F6C[0]);
    return 0;
}
#endif
