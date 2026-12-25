// lgAudAWrite (unit main/setup_kbd_device), on its own: the packet pointer is typed here, lgsetupkbd.cpp reads it as int *.
// NONMATCHING draft, 95/99 aligned (0x18c vs 0x184). With the packet pointer declared int the schedule matches retail: a printf
// declared under C++ linkage or another name gives 94/97, only the symbol differing; `extern "C" printf` makes reorg fill the
// size-check branch delay slots differently.
#ifdef NONMATCHING
struct AudPkt {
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
struct AudAux {
    int src;
    int size;
};

extern int D_00447F6C[];
extern int D_00447F74[];                    // the RPC packet's address (AudPkt *)
#define LG_AUD_PACKET ((AudPkt *)D_00447F74[0])
extern int D_00447F7C[];
extern char D_008EA780[];
extern AudAux D_008EA930[];
extern const char D_0047C810[];
extern const char D_0047C838[];
extern const char D_0047C868[];
extern const char D_0047C8A8[];

extern "C" int printf(const char *, ...);
extern "C" int WaitSema(int);
extern "C" int sceSifCheckStatRpc(void *);
extern "C" int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void func_002EAF10(void);

extern "C" {
int lgAudAWrite(int arg0, int arg1, void *data, int *size)
{
    int r;
    AudPkt *p;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C810);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C838);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C868);
        return 0x80000008;
    }
    WaitSema(D_00447F7C[0]);
    p = LG_AUD_PACKET;
    p->unkC = arg0;
    p->unk20 = *size;
    p->unk12 = arg1;
    D_008EA930[0].src = (int)data;
    D_008EA930[0].size = (int)size;
    memcpy(LG_AUD_PACKET->data, data, LG_AUD_PACKET->unk20);
    r = sceSifCallRpc(D_008EA780, 9, 1, LG_AUD_PACKET, ((*size + 0x3F) >> 4) << 4, LG_AUD_PACKET, 0x30, (void *)func_002EAF10,
                      D_008EA930);
    if (r != 0) {
        *size = 0;
        printf(D_0047C8A8);
        return 0x80000000;
    }
    return r;
}
}
#endif
