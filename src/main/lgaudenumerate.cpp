// lgAudEnumerate (unit main/setup_kbd_device), on its own: the packet is typed here, lgsetupkbd.cpp reads it as int *.
struct AudBlk {
    int w[83];
};
struct AudEnumPkt {
    int id;
    int pad4;
    int unk8;
    char padC[0x14];
    AudBlk blk;
};

extern int D_00447F7C[];
extern AudEnumPkt *D_00447F74[];
extern char D_008EA780[];
extern const char D_0047C2D8[];
extern const char D_0047C310[];

extern "C" int printf(const char *, ...);
extern "C" int WaitSema(int);
extern "C" int SignalSema(int);
extern "C" int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

// Asks the IOP audio driver for the list of devices (0x170 bytes), copying the answer into `out` and returning the driver's id.
extern "C" int lgAudEnumerate(int arg0, AudBlk *out)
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
    D_00447F74[0]->unk8 = arg0;
    if (sceSifCallRpc(D_008EA780, 1, 0, D_00447F74[0], 0x20, D_00447F74[0], 0x170, 0, 0) == 0) {
        p = D_00447F74[0];
        r = p->id;
        *out = p->blk;
        SignalSema(D_00447F7C[0]);
        return r;
    }
    printf(D_0047C310);
    SignalSema(D_00447F7C[0]);
    return 0x80000000;
}
