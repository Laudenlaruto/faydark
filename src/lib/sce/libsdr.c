/* main/sceSdRemoteInit, main/sceSdRemoteCallbackInit: Sony SDK libsdr (sound, remote calls to the IOP's sdrdrv).
 * sceSdCallBack reads $gp, sceSdRemote and _sdrCB switch it: they stay asm. */

typedef unsigned int u_int;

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
    int pad[16];
} sceSifServeData;

typedef struct {
    int pad[6];
} sceSifQueueData;

typedef struct {
    u_int data;
    u_int addr;
    u_int size;
    u_int mode;
} sceSifDmaData;

struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    u_int attr;
    u_int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

extern void FlushCache(int mode);
extern int CreateThread(struct ThreadParam *param);
extern int StartThread(int id, void *arg);
extern int TerminateThread(int id);
extern int DeleteThread(int id);
extern int GetThreadId(void);
extern int scePrintf(const char *fmt, ...);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern u_int sceSifSetDma(sceSifDmaData *dma, int n);
extern int sceSifDmaStat(u_int id);
extern void sceSifSetRpcQueue(sceSifQueueData *qd, int key);
extern void sceSifRegisterRpc(sceSifServeData *sd, u_int sid, void *(*func)(u_int, void *, int), void *buff,
                              void *cfunc, void *cbuff, sceSifQueueData *qd);
extern sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd);
extern sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd);
extern void sceSifRpcLoop(sceSifQueueData *qd);
extern int sceSdRemote(int arg, int command, ...);
extern void *_sdrCB(u_int fno, void *data, int size);

extern sceSifClientData sceSd_gCd;
extern void *sceSdEndFunc;
extern void *sceSdEndGp;
extern void *_sce_sdr_transIntr0Hdr, *_sce_sdr_transIntr1Hdr, *_sce_sdr_spu2IntrHdr;
extern void *_sce_sdr_transIntr0Arg, *_sce_sdr_transIntr1Arg, *_sce_sdr_spu2IntrArg;
extern void *_sce_sdr_transIntr0Gp, *_sce_sdr_transIntr1Gp, *_sce_sdr_spu2IntrGp;
extern int _sce_sdr_cb_thid;
extern char stack_008E5A80[0x1000];
extern char gEECBData[];
extern sceSifQueueData _sce_sdr_qd;
extern sceSifServeData _sce_sdr_sd;
extern char D_004879F0[];               /* _gp */
extern const char D_0047B9A8[], D_0047B9D0[];

static void _sdrCBThread(void *arg);

int sceSdRemoteInit(void)
{
    int i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&sceSd_gCd, 0x80000701, 0) < 0) {
            scePrintf(D_0047B9A8);
            return -1;
        }
        i = 10000;
        while (--i != -1)
            ;
        if (sceSd_gCd.serve != 0)
            break;
    }
    sceSdEndFunc = 0;
    sceSdEndGp = 0;
    FlushCache(0);
    return 0;
}

int sceSdTransToIOP(void *buf, u_int iop, u_int size, int mode)
{
    static sceSifDmaData transData;
    u_int id;

    if (mode == 0)
        return -1;
    transData.data = (u_int)buf;
    transData.addr = iop;
    transData.size = size;
    transData.mode = 0;
    id = sceSifSetDma(&transData, 1);
    if (id == 0)
        return -1;
    if (mode == 1) {
        while (sceSifDmaStat(id) >= 0)
            ;
    }
    return 0;
}

#ifdef NONMATCHING
/* 53 of 60 aligned: retail keeps the thread id in a stack slot at sp+0x20, inside where a 48-byte
 * ThreadParam would be, and stores the priority after the stack fields; Sony's locals differ from these. */
int sceSdRemoteCallbackInit(int prio)
{
    struct ThreadParam tp;
    int thid;

    if (_sce_sdr_cb_thid >= 0)
        return -1;
    _sce_sdr_transIntr0Hdr = 0;
    _sce_sdr_transIntr1Hdr = 0;
    _sce_sdr_spu2IntrHdr = 0;
    _sce_sdr_transIntr0Arg = 0;
    _sce_sdr_transIntr1Arg = 0;
    _sce_sdr_spu2IntrArg = 0;
    _sce_sdr_transIntr0Gp = 0;
    _sce_sdr_transIntr1Gp = 0;
    _sce_sdr_spu2IntrGp = 0;
    sceSdRemote(1, 0xe620);
    tp.entry = _sdrCBThread;
    tp.stack = stack_008E5A80;
    tp.stackSize = sizeof(stack_008E5A80);
    tp.initPriority = prio;
    tp.gpReg = D_004879F0;
    _sce_sdr_cb_thid = thid = CreateThread(&tp);
    if (thid < 0)
        return -1;
    if (StartThread(thid, 0) < 0) {
        scePrintf(D_0047B9D0);
        return -1;
    }
    return thid;
}
#endif

int sceSdRemoteCallbackQuit(void)
{
    int ret;

    if (_sce_sdr_cb_thid < 0)
        return -1;
    sceSdRemote(1, 0x8170, 0, 0);
    sceSdRemote(1, 0x8160, 0, 0, 0);
    sceSdRemote(1, 0x8160, 1, 0, 0);
    sceSdRemote(1, 0xe630);
    _sce_sdr_transIntr0Hdr = 0;
    _sce_sdr_transIntr1Hdr = 0;
    _sce_sdr_spu2IntrHdr = 0;
    _sce_sdr_transIntr0Arg = 0;
    _sce_sdr_transIntr1Arg = 0;
    _sce_sdr_spu2IntrArg = 0;
    _sce_sdr_transIntr0Gp = 0;
    _sce_sdr_transIntr1Gp = 0;
    _sce_sdr_spu2IntrGp = 0;
    ret = 0;
    if (sceSifRemoveRpc(&_sce_sdr_sd, &_sce_sdr_qd) == 0)
        ret = -1;
    if (sceSifRemoveRpcQueue(&_sce_sdr_qd) == 0)
        ret = -1;
    if (TerminateThread(_sce_sdr_cb_thid) < 0)
        ret = -1;
    if (DeleteThread(_sce_sdr_cb_thid) < 0)
        ret = -1;
    _sce_sdr_cb_thid = -1;
    return ret;
}

static void _sdrCBThread(void *arg)
{
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&_sce_sdr_qd, GetThreadId());
    sceSifRegisterRpc(&_sce_sdr_sd, 0x80000704, _sdrCB, gEECBData, 0, 0, &_sce_sdr_qd);
    sceSifRpcLoop(&_sce_sdr_qd);
}
