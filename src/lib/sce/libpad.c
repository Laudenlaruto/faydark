/* main/send_to_iop: Sony SDK libpad (controllers). */

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned int size_t;

typedef struct {
    int rpcd[4];
    u_int command;
    void *buff;
    void *gp;
    void *func;
    void *para;
    void *serve;                /* 0x24: set once the server is bound */
} sceSifClientData;

typedef struct {
    u_int data;
    u_int addr;
    u_int size;
    u_int mode;
} sceSifDmaData;

/* what the IOP module writes for one controller; two copies, the one with the higher frame is current */
typedef struct {
    u_char data[32];            /* 0x00: button data */
    u_char pad20[16];
    u_char actData[4][4];       /* 0x30: actuators */
    u_char combData[4][4];      /* 0x40: actuator combinations */
    u_short modeTable[4];       /* 0x50 */
    int frame;                  /* 0x58 */
    u_int pad5C;
    u_int length;               /* 0x60: valid bytes in data */
    u_char modeConfig;          /* 0x64 */
    u_char modeCurId;           /* 0x65 */
    u_char modeExt;             /* 0x66 */
    u_char pad67;
    u_char nrOfModes;           /* 0x68 */
    u_char modeCurOffs;         /* 0x69 */
    u_char nrOfActuators;       /* 0x6A */
    u_char nrOfComb;            /* 0x6B */
    u_char pad6C[4];
    u_char state;               /* 0x70 */
    u_char reqState;            /* 0x71 */
    u_char ok;                  /* 0x72: the fields above are valid */
    u_char pad73[6];
    u_char buttonMask[4];       /* 0x79 */
    u_char pad7D[3];
} pad_data;

/* what the EE sends by DMA for scePadSetActDirect */
typedef struct {
    u_int count;                /* 0x00 */
    u_int command;              /* 0x04 */
    u_int length;               /* 0x08 */
    u_char data[20];            /* 0x0C */
} pad_dma;

typedef struct {
    pad_data *pdata;            /* 0x00 */
    pad_dma *dma;               /* 0x04 */
    pad_dma *iopaddr;           /* 0x08: the two copies on the IOP */
    u_int dmaid;                /* 0x0C */
    int open;                   /* 0x10 */
    int unk14;
    int unk18;
} pad_info;

/* the RPC buffer as scePadPortOpen uses it */
typedef struct {
    int command;                /* 0x00: 1 */
    int port;                   /* 0x04 */
    int slot;                   /* 0x08 */
    int result;                 /* 0x0C */
    void *addr;                 /* 0x10: the pad_data pair of the EE */
    pad_dma *iopaddr;           /* 0x14: handed back by the IOP */
} pad_open;

extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *begin, void *end);
extern int sceSifDmaStat(u_int id);
extern u_int sceSifSetDma(sceSifDmaData *dma, int n);
extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern int scePrintf(const char *fmt, ...);
extern void *memset(void *d, int c, size_t n);
extern void *memcpy(void *d, const void *s, size_t n);
extern char *strcpy(char *d, const char *s);

extern int isInit;
extern int isWarning;
extern char *PadStateStr[8];
extern char *ReqStateStr[3];
extern sceSifClientData padsif[2];
extern pad_info PadInfo[2][4];
extern pad_dma dma_iop_data[2][4];
extern int buffer[32];
extern const char D_0047B3E0[], D_0047B428[], D_0047B450[], D_0047B478[], D_0047B4A8[], D_0047B500[];

int scePadInit2(int mode);
pad_data *scePadGetDmaStr(int port, int slot);
int scePadSetReqState(int port, int slot, int state);
int scePadGetButtonMask(int port, int slot);
int scePadSetButtonInfo(int port, int slot, int info);
int scePadGetModVersion(void);

#define CALL() sceSifCallRpc(&padsif[0], 1, 0, buffer, 0x80, buffer, 0x80, 0, 0)

int _send_to_iop(int port, int slot)
{
    sceSifDmaData sdd[16];
    pad_dma *p;
    u_int id, addr, count;

    p = PadInfo[port][slot].dma;
    if (PadInfo[port][slot].dmaid != 0 && sceSifDmaStat(PadInfo[port][slot].dmaid) >= 0) {
        if (isWarning)
            scePrintf(D_0047B3E0);
        return 0;
    }
    count = p->count + 1;
    addr = (u_int)(PadInfo[port][slot].iopaddr + (count & 1));
    p->count = count;
    SyncDCache(p, (u_char *)p + 31);
    sdd[0].addr = addr;
    sdd[0].data = (u_int)p;
    sdd[0].size = 32;
    sdd[0].mode = 0;
    id = sceSifSetDma(sdd, 1);
    if (id == 0) {
        if (isWarning)
            scePrintf(D_0047B3E0);
        return 0;
    }
    PadInfo[port][slot].dmaid = id;
    return 1;
}

int scePadInit(int mode)
{
    int i, ver;

    isInit = 1;
    while (1) {
        sceSifBindRpc(&padsif[0], 0x80000100, 0);
        if (padsif[0].serve != 0)
            break;
        i = 0x10000;
        while (--i != -1)
            ;
    }
    while (1) {
        sceSifBindRpc(&padsif[1], 0x80000101, 0);
        if (padsif[1].serve != 0)
            break;
        i = 0x10000;
        while (--i != -1)
            ;
    }
    ver = scePadGetModVersion();
    if ((ver >> 8) != 4) {
        if (isWarning) {
            scePrintf(D_0047B428);
            scePrintf(D_0047B450, 4, 0, ver >> 8, ver & 0xff);
        }
        return 0;
    }
    return scePadInit2(mode);
}

int scePadInit2(int mode)
{
    int i;

    for (i = 0; i < 4; i++) {
        PadInfo[0][i].open = 0;
        PadInfo[0][i].unk18 = 0;
        PadInfo[0][i].unk14 = 0;
        PadInfo[1][i].open = 0;
        PadInfo[1][i].unk18 = 0;
        PadInfo[1][i].unk14 = 0;
    }
    buffer[0] = 0x10;
    buffer[4] = 0;
    if (CALL() < 0)
        return 0;
    return buffer[3];
}

int scePadEnd(void)
{
    int r;

    buffer[0] = 0xf;
    if (CALL() < 0)
        return 0;
    r = buffer[3];
    if (r == 1)
        isInit = 0;
    return r;
}

#define OPEN_BUF ((pad_open *)buffer)

int scePadPortOpen(int port, int slot, void *addr)
{
    pad_data *p;
    pad_dma *d;
    int i;

    if ((u_int)addr & 0x3f) {
        if (isWarning)
            scePrintf(D_0047B478, addr);
        return 0;
    }
    if (PadInfo[port][slot].open == 1) {
        if (isWarning)
            scePrintf(D_0047B4A8, port, slot);
        return 0;
    }
    p = addr;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->pad67 = 0;
        memset(p->data, 0xff, 32);
        p->length = 0;
        p++;
    }
    OPEN_BUF->command = 1;
    OPEN_BUF->port = port;
    OPEN_BUF->slot = slot;
    OPEN_BUF->addr = addr;
    if (CALL() < 0)
        return 0;
    d = &dma_iop_data[port][slot];
    PadInfo[port][slot].open = 1;
    PadInfo[port][slot].pdata = addr;
    PadInfo[port][slot].iopaddr = OPEN_BUF->iopaddr;
    PadInfo[port][slot].dma = d;
    d->count = 0;
    PadInfo[port][slot].dmaid = 0;
    return OPEN_BUF->result;
}

int scePadPortClose(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    buffer[0] = 0xe;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = 1;
    if (CALL() < 0)
        return 0;
    PadInfo[port][slot].open = 0;
    return buffer[3];
}

pad_data *scePadGetDmaStr(int port, int slot)
{
    pad_data *p = PadInfo[port][slot].pdata;
    int i;

    SyncDCache(p, (u_char *)p + 0xff);
    i = p[0].frame < p[1].frame ? 1 : 0;
    return p + i;
}

u_int scePadGetFrameCount(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    return scePadGetDmaStr(port, slot)->frame;
}

int scePadRead(int port, int slot, u_char *rdata)
{
    pad_data pdata;
    pad_data *p;
    int intr;

    if (PadInfo[port][slot].open == 0)
        return 0;
    intr = DIntr();
    p = &pdata;
    memcpy(p, scePadGetDmaStr(port, slot), sizeof(pdata));
    memcpy(rdata, p->data, p->length);
    if (intr == 1)
        EIntr();
    return p->length;
}

int scePadGetState(int port, int slot)
{
    pad_data *p;

    if (PadInfo[port][slot].open == 0)
        return 99;
    p = scePadGetDmaStr(port, slot);
    if (p->state == 6) {
        if (p->reqState == 2)
            return 5;
    }
    return p->state;
}

void scePadStateIntToStr(int state, char *str)
{
    if ((u_int)state < 8)
        strcpy(str, PadStateStr[state]);
    else
        *str = D_0047B500[0];
}

int scePadSetReqState(int port, int slot, int state)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    scePadGetDmaStr(port, slot)->reqState = state;
    return 1;
}

int scePadGetReqState(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    return scePadGetDmaStr(port, slot)->reqState;
}

void scePadReqIntToStr(int state, char *str)
{
    if ((u_int)state < 4)
        strcpy(str, ReqStateStr[state]);
    else
        *str = D_0047B500[0];
}

int scePadInfoAct(int port, int slot, int actno, int term)
{
    pad_data *p;

    if (PadInfo[port][slot].open == 0)
        return 0;
    p = scePadGetDmaStr(port, slot);
    if (p->ok != 1)
        return 0;
    if (p->modeConfig < 2)
        return 0;
    if (actno >= p->nrOfActuators)
        return 0;
    if (actno == -1)
        return p->nrOfActuators;
    switch (term) {
    case 1:
        return p->actData[actno][0];
    case 2:
        return p->actData[actno][1];
    case 3:
        return p->actData[actno][2];
    case 4:
        return p->actData[actno][3];
    }
    return 0;
}

int scePadInfoComb(int port, int slot, int listno, int offs)
{
    pad_data *p;

    if (PadInfo[port][slot].open == 0)
        return 0;
    p = scePadGetDmaStr(port, slot);
    if (p->ok != 1)
        return 0;
    if (p->modeConfig < 2)
        return 0;
    if (listno == -1)
        return p->nrOfComb;
    if (listno >= p->nrOfComb)
        return 0;
    switch (offs) {
    case -1:
        return p->combData[listno][0];
    case 0:
        return p->combData[listno][1];
    case 1:
        return p->combData[listno][2];
    case 2:
        return p->combData[listno][3];
    }
    return 0;
}

int scePadInfoMode(int port, int slot, int term, int offs)
{
    pad_data *p;

    if (PadInfo[port][slot].open == 0)
        return 0;
    p = scePadGetDmaStr(port, slot);
    if (p->ok != 1)
        return 0;
    if (p->reqState == 2)
        return 0;
    switch (term) {
    case 1:
        if (p->modeCurId == 0xf3)
            return 0;
        return p->modeCurId >> 4;
    case 2:
        if (p->modeConfig == 1)
            return 0;
        return p->modeTable[p->modeCurOffs];
    case 3:
        if (p->modeConfig == 1)
            return 0;
        return p->modeCurOffs;
    case 4:
        if (p->modeConfig == 1)
            return 0;
        if (offs == -1)
            return p->nrOfModes;
        if (offs >= p->nrOfModes)
            return 0;
        return p->modeTable[offs];
    }
    return 0;
}

int scePadSetMainMode(int port, int slot, int offs, int lock)
{
    buffer[0] = 6;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = offs;
    buffer[4] = lock;
    if (CALL() < 0)
        return 0;
    if (buffer[5] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[5];
}

int scePadSetActDirect(int port, int slot, const u_char *data)
{
    pad_dma *dma;
    int i;

    if (scePadGetDmaStr(port, slot)->ok != 1)
        return 0;
    dma = PadInfo[port][slot].dma;
    for (i = 0; i < 6; i++)
        dma->data[i] = data[i];
    dma->command = 1;
    dma->length = 6;
    if (_send_to_iop(port, slot) == 1)
        return 1;
    return 0;
}

int scePadSetActAlign(int port, int slot, const u_char *data)
{
    int *b = buffer;
    u_char *d;
    int i;

    b[0] = 8;
    b[1] = port;
    b[2] = slot;
    d = (u_char *)&b[3];
    for (i = 0; i < 6; i++)
        d[i] = data[i];
    if (sceSifCallRpc(&padsif[0], 1, 0, b, 0x80, b, 0x80, 0, 0) < 0)
        return 0;
    if (b[5] == 1)
        scePadSetReqState(port, slot, 2);
    return b[5];
}

int scePadGetButtonMask(int port, int slot)
{
    pad_data *p;

    if (PadInfo[port][slot].open == 0)
        return 0;
    p = scePadGetDmaStr(port, slot);
    if (p->ok != 1)
        return 0;
    if (p->modeConfig < 2)
        return 0;
    if (p->modeExt < 2)
        return 0;
    return p->buttonMask[0] + ((long)p->buttonMask[1] << 8) + ((long)p->buttonMask[2] << 16)
           + ((long)p->buttonMask[3] << 24);
}

int scePadSetButtonInfo(int port, int slot, int info)
{
    buffer[0] = 0xa;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = info;
    if (CALL() < 0)
        return 0;
    if (buffer[4] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[4];
}

int scePadInfoPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    return scePadGetButtonMask(port, slot) == 0x3ffff;
}

int scePadEnterPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    return scePadSetButtonInfo(port, slot, 0xfff);
}

int scePadExitPressMode(int port, int slot)
{
    if (PadInfo[port][slot].open == 0)
        return 0;
    return scePadSetButtonInfo(port, slot, 0);
}

int scePadSetVrefParam(int port, int slot, const void *vparam)
{
    buffer[0] = 0xb;
    buffer[1] = port;
    buffer[2] = slot;
    memcpy(&buffer[3], vparam, 12);
    if (CALL() < 0)
        return 0;
    if (buffer[7] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[7];
}

int scePadGetPortMax(void)
{
    buffer[0] = 0xc;
    if (CALL() < 0)
        return 0;
    return buffer[3];
}

int scePadGetSlotMax(int port)
{
    buffer[0] = 0xd;
    buffer[1] = port;
    if (CALL() < 0)
        return 0;
    return buffer[3];
}

int scePadGetModVersion(void)
{
    buffer[0] = 0x12;
    if (CALL() < 0)
        return 0;
    return buffer[3];
}

int scePadSetWarningLevel(int level)
{
    buffer[0] = 0x14;
    buffer[1] = level;
    if (CALL() < 0)
        return 0;
    return buffer[2];
}
