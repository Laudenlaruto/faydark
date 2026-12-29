// lgAud, the Logitech USB audio library: the asynchronous calls (-G0 as lgaud.c).
int printf(const char *, ...);
void *memcpy(void *, const void *, unsigned int);
int WaitSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

typedef struct LgOpenParam {
    unsigned char mode;
    char rest[11];
    short tail;
} LgOpenParam;

typedef struct LgAudMixer {
    unsigned short w[6];
    unsigned short wC;
    unsigned short wE;
} LgAudMixer;

/* the packet that goes to the IOP driver and comes back; the same as in lgaud.c */
typedef struct LgAudPkt {
    int r0;
    int p4;
    int p8;
    int unkC;
    unsigned char left;
    unsigned char right;
    char unk12;
    char pad13[0xD];
    union {
        int size;
        LgOpenParam param;
        LgAudMixer mixer;
    } u;
    char data[1];
} LgAudPkt;

extern int D_00447F6C;
extern LgAudPkt *D_00447F74;                    // the RPC packet's address (LgAudPkt *)
extern int D_00447F7C;
extern char D_008EA780[];
extern const char D_0047C8C8[];
extern const char D_0047C8F8[];
extern const char D_0047C930[];
extern const char D_0047C970[];

typedef struct AudAux {
    void *data;
    int *size;
    int result;                 /* what lgAudASync hands on */
} AudAux;

extern AudAux D_008EA930;
extern const char D_0047C810[];
extern const char D_0047C838[];
extern const char D_0047C868[];
extern const char D_0047C8A8[];
int iSignalSema(int);
void func_002EAF10(AudAux *aux);
int sceSifCheckStatRpc(void *);

/* called in the interrupt when the asynchronous call has ended */
void func_002EAEA8(AudAux *aux)
{
    memcpy(aux->data, D_00447F74->data, D_00447F74->u.size);
    *aux->size = D_00447F74->u.size;
    aux->result = D_00447F74->r0;
    iSignalSema(D_00447F7C);
}

void func_002EAF10(AudAux *aux)
{
    *aux->size = D_00447F74->u.size;
    aux->result = D_00447F74->r0;
    iSignalSema(D_00447F7C);
}

int lgAudAWrite(int arg0, int arg1, void *data, int *size)
{
    int r;
    if (D_00447F7C == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C810);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C < *size) {
        printf(D_0047C838);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C868);
        return 0x80000008;
    }
    WaitSema(D_00447F7C);
    D_00447F74->unkC = arg0;
    D_00447F74->u.size = *size;
    D_00447F74->unk12 = arg1;
    D_008EA930.data = data;
    D_008EA930.size = size;
    memcpy(D_00447F74->data, data, D_00447F74->u.size);
    r = sceSifCallRpc(D_008EA780, 9, 1, D_00447F74, ((*size + 0x3F) >> 4) << 4, D_00447F74, 0x30, (void *)func_002EAF10,
                      &D_008EA930);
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
    if (D_00447F7C == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C8C8);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C < *size) {
        printf(D_0047C8F8);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C930);
        return 0x80000008;
    }
    WaitSema(D_00447F7C);
    D_00447F74->unkC = arg0;
    D_00447F74->u.size = *size;
    D_00447F74->unk12 = arg1;
    D_008EA930.data = data;
    D_008EA930.size = size;
    memcpy(D_00447F74->data, data, D_00447F74->u.size);
    r = sceSifCallRpc(D_008EA780, 0x15, 1, D_00447F74, ((*size + 0x3F) >> 4) << 4, D_00447F74, 0x30, (void *)func_002EAF10,
                      &D_008EA930);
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
void func_002EAEA8(AudAux *aux);

int lgAudARead(int arg0, int arg1, void *data, int *size)
{
    int r;
    if (D_00447F7C == -1)
        return 0x8000000A;
    if (data == 0) {
        printf(D_0047C758);
        return 0x80000004;
    }
    if (size == 0 || D_00447F6C < *size) {
        printf(D_0047C780);
        return 0x80000004;
    }
    if (sceSifCheckStatRpc(D_008EA780) != 0) {
        printf(D_0047C7B0);
        return 0x80000008;
    }
    WaitSema(D_00447F7C);
    D_00447F74->unkC = arg0;
    D_00447F74->u.size = *size;
    D_00447F74->unk12 = arg1;
    D_008EA930.data = data;
    D_008EA930.size = size;
    r = sceSifCallRpc(D_008EA780, 8, 1, D_00447F74, 0x30, D_00447F74, ((*size + 0x3F) >> 4) << 4,
                      (void *)func_002EAEA8, &D_008EA930);
    if (r != 0) {
        *size = 0;
        printf(D_0047C7F0);
        return 0x80000000;
    }
    return r;
}
