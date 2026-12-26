// lgAud, the Logitech USB audio library: the asynchronous writes (apart: they read the packet pointer as an int).
int printf(const char *, ...);
void *memcpy(void *, const void *, unsigned int);
int WaitSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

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
extern int D_00447F74[];                    // the RPC packet's address (LgAudPkt *)
extern int D_00447F7C[];
extern char D_008EA780[];
extern const char D_0047C8C8[];
extern const char D_0047C8F8[];
extern const char D_0047C930[];
extern const char D_0047C970[];

typedef struct AudAux {
    int src;
    int size;
} AudAux;

extern AudAux D_008EA930[];
extern const char D_0047C810[];
extern const char D_0047C838[];
extern const char D_0047C868[];
extern const char D_0047C8A8[];
extern void func_002EAF10(void);
int sceSifCheckStatRpc(void *);

int lgAudAWrite(int arg0, int arg1, void *data, int *size)
{
    int r;
    LgAudPkt *p;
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
    p = ((LgAudPkt *)D_00447F74[0]);
    p->unkC = arg0;
    p->unk20 = *size;
    p->unk12 = arg1;
    D_008EA930[0].src = (int)data;
    D_008EA930[0].size = (int)size;
    memcpy(((LgAudPkt *)D_00447F74[0])->data, data, ((LgAudPkt *)D_00447F74[0])->unk20);
    r = sceSifCallRpc(D_008EA780, 9, 1, ((LgAudPkt *)D_00447F74[0]), ((*size + 0x3F) >> 4) << 4, ((LgAudPkt *)D_00447F74[0]), 0x30, (void *)func_002EAF10,
                      D_008EA930);
    if (r != 0) {
        *size = 0;
        printf(D_0047C8A8);
        return 0x80000000;
    }
    return r;
}
int lgAudAWriteVag(int arg0, int arg1, void *data, int *size)
{
    int r;
    LgAudPkt *p;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C8C8);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C8F8);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C930);
        return 0x80000008;
    }
    WaitSema(D_00447F7C[0]);
    p = ((LgAudPkt *)D_00447F74[0]);
    p->unkC = arg0;
    p->unk20 = *size;
    p->unk12 = arg1;
    D_008EA930[0].src = (int)data;
    D_008EA930[0].size = (int)size;
    memcpy(((LgAudPkt *)D_00447F74[0])->data, data, ((LgAudPkt *)D_00447F74[0])->unk20);
    r = sceSifCallRpc(D_008EA780, 0x15, 1, ((LgAudPkt *)D_00447F74[0]), ((*size + 0x3F) >> 4) << 4, ((LgAudPkt *)D_00447F74[0]), 0x30, (void *)func_002EAF10,
                      D_008EA930);
    if (r != 0) {
        *size = 0;
        printf(D_0047C970);
        return 0x80000000;
    }
    return r;
}

extern const char D_0047C758[]; // "lgAudARead: invalid parameter (dest)\n"
extern const char D_0047C780[]; // "lgAudARead: invalid parameter (*size too big)\n"
extern const char D_0047C7B0[]; // "lgAudARead: error: another async call is in progress...\n"
extern const char D_0047C7F0[]; // "lgAudARead: rpc call failed\n"
extern void func_002EAEA8(void);

// NONMATCHING 84/93, same size: the D_008EA930 stores and the last loads are in another order (t4 for the block in retail).
#ifdef NONMATCHING
int lgAudARead(int arg0, int arg1, void *data, int *size)
{
    int r;
    LgAudPkt *p;
    if (D_00447F7C[0] == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C758);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C[0] < *size) {
        printf(D_0047C780);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C7B0);
        return 0x80000008;
    }
    WaitSema(D_00447F7C[0]);
    p = (LgAudPkt *)D_00447F74[0];
    p->unkC = arg0;
    p->unk20 = *size;
    p->unk12 = arg1;
    D_008EA930[0].src = (int)data;
    D_008EA930[0].size = (int)size;
    r = sceSifCallRpc(D_008EA780, 8, 1, (LgAudPkt *)D_00447F74[0], 0x30, (LgAudPkt *)D_00447F74[0], ((*size + 0x3F) >> 4) << 4,
                      (void *)func_002EAEA8, D_008EA930);
    if (r != 0) {
        *size = 0;
        printf(D_0047C7F0);
        return 0x80000000;
    }
    return r;
}
#endif
