// lgAudAWrite (unit main/setup_kbd_device), on its own: the packet pointer is typed here, lgsetupkbd.cpp reads it as int *.
// NONMATCHING draft, same size (0x184); only the schedule differs: retail stores both aux words before reloading the packet pointer for memcpy, ours hoists that load above the second store.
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
extern AudPkt *D_00447F74[];
extern int D_00447F7C[];
extern char D_008EA780[];
extern AudAux D_008EA930[];
extern const char D_0047C810[];
extern const char D_0047C838[];
extern const char D_0047C868[];
extern const char D_0047C8A8[];

int printf(const char *, ...);
int WaitSema(int);
int sceSifCheckStatRpc(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern "C" void *memcpy(void *, const void *, unsigned int);
void func_002EAF10(void);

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
    p = D_00447F74[0];
    p->unkC = arg0;
    p->unk20 = *size;
    p->unk12 = arg1;
    D_008EA930[0].src = (int)data;
    D_008EA930[0].size = (int)size;
    memcpy(D_00447F74[0]->data, data, D_00447F74[0]->unk20);
    r = sceSifCallRpc(D_008EA780, 9, 1, D_00447F74[0], ((*size + 0x3F) >> 4) << 4, D_00447F74[0], 0x30, (void *)func_002EAF10,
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
