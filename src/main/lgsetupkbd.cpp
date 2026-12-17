// Unit main/setup_kbd_device: the Logitech USB keyboard/mouse driver (C names, no mangling).
extern "C" {

struct LgDevHdr {
    int w0;
    short id;
    short p6;
    int w8;
    int wC;
};
struct LgKbdSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    short f20;
    short f22;
    short f24;
    short f26;
    char p28[0xB8];
    char bufE0[0x20];
    int f100;
    char buf104[8];
    char p10C[4];
};
struct LgMouseSlot {
    LgDevHdr h;
    int f10;
    char p14[8];
    int f1C;
    int f20;
    int f24;
    char p28[0x14];
    short f3C;
    char p3E[0x2A];
};
struct LgKbdTable {
    char p0[0x24];
    int f24;
    int f28;
    int f2C;
    char p30[0x38 - 0x30];
    int f38;
    char p3C[4];
    int count;
    int mcount;
    char p48[0x1C];
    int f64;
    int f68;
    char p6C[0x1C];
    LgKbdSlot ent[4];
    LgMouseSlot mouse[1];
};
extern LgKbdTable GLibData;
void *memset(void *, int, unsigned int);
int iSignalSema(int);

int setup_kbd_device(LgDevHdr *dev)
{
    int i;
    LgKbdSlot *e;
    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == dev->id)
            return 1;
    }
    for (i = 0; i < GLibData.count; i++) {
        if (GLibData.ent[i].h.id == -1)
            break;
    }
    if (i < GLibData.count) {
        e = &GLibData.ent[i];
        e->h = *dev;
        e->f100 = 0;
        memset(e->buf104, 0, 8);
        e->f26 = 0;
        e->f24 = 0;
        memset(e->bufE0, 0, 0x20);
        e->f10 = 0;
        e->f1C = 1;
        GLibData.f64 = 1;
        return 0;
    }
    return 1;
}

// NONMATCHING 64/66: only the store order of `sw 1, f68` / `sh 0, f3C` differs
#ifdef NONMATCHING
int setup_mouse_device(LgDevHdr *dev)
{
    int i;
    LgMouseSlot *m;
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == dev->id)
            return 1;
    }
    for (i = 0; i < GLibData.mcount; i++) {
        if (GLibData.mouse[i].h.id == -1)
            break;
    }
    if (i < GLibData.mcount) {
        m = &GLibData.mouse[i];
        m->h = *dev;
        m->f1C = 1;
        m->f10 = 0;
        GLibData.f68 = 1;
        m->f3C = 0;
        m->f24 = 0;
        m->f20 = 0;
        return 0;
    }
    return 1;
}
#endif

extern unsigned char ModifierCodes[];

int IsEventModifier(LgDevHdr *ev)
{
    unsigned int i;
    for (i = 0; i < 8; i++) {
        if ((unsigned short)ev->id == ModifierCodes[i])
            return 1;
    }
    return 0;
}

// NONMATCHING 18/24: only the scheduling of `li 1` / `lui` and their registers differ (upstream C gives the same)
#ifdef NONMATCHING
void initialise_keyboard(LgKbdSlot *slot)
{
    slot->f100 = 0;
    memset(slot->buf104, 0, 8);
    slot->f26 = 0;
    slot->f24 = 0;
    memset(slot->bufE0, 0, 0x20);
    slot->f10 = 0;
    slot->f1C = 1;
    GLibData.f64 = 1;
}
#endif

int kdm_rpccall_end(void)
{
    if (GLibData.f38 == 0)
        return iSignalSema(GLibData.f28);
}

extern int D_00447F7C[];
extern int D_00447F78[];
extern const char D_0047C2A8[]; // "lgAudEnumHint: invalid parameter (hint)\n"
int printf(const char *, ...);

// NONMATCHING 27/28: retail fills the `hint == 0` branch with bnezl (lui a1 in the delay slot), ours emits bnez
#ifdef NONMATCHING
int lgAudEnumHint(int *hint)
{
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (hint == 0) {
        printf(D_0047C2A8);
        return 0x80000004;
    } else {
        *hint = *(int *)D_00447F78[0];
        *(int *)D_00447F78[0] = 0;
    }
    return 0;
}
#endif

extern int *D_00447F74[];
extern char D_008EA780[];
extern const char D_0047C3E0[]; // "lgAudClose: rpc call failed\n"
int WaitSema(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

struct LgOpenParam {
    unsigned char mode;
    char rest[11];
    short tail;
};
extern const char D_0047C338[]; // "lgAudOpen: invalid parameter (device)\n"
extern const char D_0047C360[]; // "lgAudOpen: invalid parameter (openparam)\n"
extern const char D_0047C390[]; // "lgAudOpen: invalid parameter (openparam->Mode)\n"
extern const char D_0047C3C0[]; // "lgAudOpen: rpc call failed\n"

// NONMATCHING 77/89: only the placement of `li t2,32; move t3,zero` around the struct copy differs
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
    *(LgOpenParam *)(D_00447F74[0] + 8) = *openparam;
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

struct LgAudPkt {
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
};
extern int D_00447F6C[];
extern const char D_0047C478[]; // lgAudWrite: invalid parameter (data)
extern const char D_0047C4A0[]; // lgAudWrite: invalid parameter (size)
extern const char D_0047C4D0[]; // lgAudWrite: rpc call failed
extern "C" void *memcpy(void *, const void *, unsigned int);

#ifdef NONMATCHING
// 92/94 aligned, 22/92 identical, size 0x178 vs 0x170 (registers and one instruction pair differ).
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

// Same as lgAudWrite with rpc 0x15 (aligned like lgAudWrite; not matched).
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
#endif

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

// NONMATCHING 59/61 (both volume setters): `move t3,zero` / `lw v0,0(s0)` are scheduled the other way round
#ifdef NONMATCHING
int lgAudSetPlaybackVolume(int arg, unsigned char left, unsigned char right)
{
    int v;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    WaitSema(D_00447F7C[0]);
    D_00447F74[0][3] = arg;
    ((unsigned char *)D_00447F74[0])[0x10] = left;
    ((unsigned char *)D_00447F74[0])[0x11] = right;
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
    ((unsigned char *)D_00447F74[0])[0x10] = left;
    ((unsigned char *)D_00447F74[0])[0x11] = right;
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

struct LgAudMixer {
    int w0;
    int w4;
    int w8;
    unsigned short wC;
    unsigned short wE;
};

// NONMATCHING 61/72 and 59/70: retail schedules `li t2,48` / `move t3,zero` after the 16-byte copy, ours before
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
    *(LgAudMixer *)(D_00447F74[0] + 8) = *mr;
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
    *(LgAudMixer *)(D_00447F74[0] + 8) = *mr;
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

int sceSifInitRpc(int);
int sceSifBindRpc(void *, int, int);

int connect_to_iop_server(void)
{
    LgKbdTable *p = &GLibData;
    unsigned int i;
    int end;
    sceSifInitRpc(0);
    memset(p, 0, 0x28);
    while (1) {
        if (sceSifBindRpc(&GLibData, 0x61766973, 0) < 0) {
            while (1) {
            }
        }
        if (p->f24 != 0)
            break;
        end = -1;
        for (i = 0xFFFF; i != end; i -= 4) {
        }
    }
    return 0;
}

void *initialise_keyboard_state(LgKbdSlot *slot)
{
    return memset(slot->bufE0, 0, 0x20);
}

void *initialise_key_press_buffer(LgKbdSlot *slot)
{
    slot->f100 = 0;
    return memset(slot->buf104, 0, 8);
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

}
