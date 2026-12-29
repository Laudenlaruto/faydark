/* main/sceSdRemoteInit, main/sceSdRemoteCallbackInit: Sony SDK libsdr (sound, remote calls to the IOP's sdrdrv).
 * The callbacks run with the $gp of the code that set them. */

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
extern int sceSdRemote(int arg, ...);
extern void *_sdrCB(u_int fno, void *data, int size);

extern sceSifClientData sceSd_gCd;
extern void (*sceSdEndFunc)(void *);
extern void *sceSdEndGp;
extern void (*_sce_sdr_transIntr0Hdr)(int channel, void *arg);
extern void (*_sce_sdr_transIntr1Hdr)(int channel, void *arg);
extern void (*_sce_sdr_spu2IntrHdr)(int core, void *arg);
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

extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *func, void *para);

/* The caller's global pointer: C has no word for the register. */
static inline void *GetGp(void)
{
    void *gp;

    asm volatile("move %0,$28" : "=r"(gp) : : "memory");
    return gp;
}

/* Sets the global pointer; returns the one before. */
static inline void *SetGp(void *gp)
{
    void *old;

    asm volatile("move %0,$28\n\tmove $28,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

void (*sceSdCallBack(void (*func)(void *)))(void *)
{
    void (*old)(void *) = sceSdEndFunc;

    sceSdEndFunc = func;
    sceSdEndGp = GetGp();
    return old;
}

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

#ifdef NONMATCHING
/* Not matching: 43 of 62; retail keeps the handler's address in a1, ours in a0. */
void *_sdrCB(u_int fno, void *buf, int size)
{
    u_int *data = buf;

    if ((data[0] & 0x100) && _sce_sdr_transIntr0Hdr) {
        void *gp = SetGp(_sce_sdr_transIntr0Gp);

        _sce_sdr_transIntr0Hdr(0, _sce_sdr_transIntr0Arg);
        SetGp(gp);
    }
    if ((data[0] & 0x200) && _sce_sdr_transIntr1Hdr) {
        void *gp = SetGp(_sce_sdr_transIntr1Gp);

        _sce_sdr_transIntr1Hdr(1, _sce_sdr_transIntr1Arg);
        SetGp(gp);
    }
    if ((data[0] & 0x400) && _sce_sdr_spu2IntrHdr) {
        void *gp = SetGp(_sce_sdr_spu2IntrGp);

        _sce_sdr_spu2IntrHdr(data[1], _sce_sdr_spu2IntrArg);
        SetGp(gp);
    }
    return 0;
}
#endif

extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *func, void *para);

typedef char *va_list;
#define va_start(ap, last) \
    ((ap) = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : 8 - __builtin_args_info(2)) * 8)
#define va_arg(ap, type) (*(type *)(((ap) += 8) - 8))

extern int sbuff_008E5A00[16];
#define sbuff sbuff_008E5A00

/* The remote call: (mode, command, arguments of the command). */
int sceSdRemote(int mode, ...)
{
    va_list ap;
    int ret[4];
    int i;
    int *p;
    int nowait;
    int command;
    int old;
    void *func;
    void *gp;

    func = 0;
    gp = 0;
    va_start(ap, mode);
    sbuff[0] = (int)sbuff;
    p = &sbuff[1];
    command = va_arg(ap, int);
    for (i = 0; i < 6; i++)
        *p++ = va_arg(ap, int);
    nowait = 0;
    if (mode == 0) {
        nowait = 1;
        func = (void *)sceSdEndFunc;
    }
    old = 0;
    if (command == 0x8160) {
        if (sbuff[1] == 0) {
            old = (int)_sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = (void *)sbuff[2];
            _sce_sdr_transIntr0Arg = (void *)sbuff[3];
            _sce_sdr_transIntr0Gp = GetGp();
        } else {
            old = (int)_sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = (void *)sbuff[2];
            _sce_sdr_transIntr1Arg = (void *)sbuff[3];
            _sce_sdr_transIntr1Gp = GetGp();
        }
    } else if (command == 0x8170) {
        old = (int)_sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = (void *)sbuff[1];
        _sce_sdr_spu2IntrArg = (void *)sbuff[2];
        _sce_sdr_spu2IntrGp = GetGp();
    }
    ret[0] = 0;
    if (command == 0x8130 || command == 0x81A0 || command == 0x81B0) {
        if (func)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command | sbuff[1], nowait, (void *)sbuff[2], 64, sbuff, 64, func, (void *)sbuff[0]);
        if (func)
            SetGp(gp);
        ret[0] = sbuff[0];
    } else if (command == 0x8140) {
        if (func)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, sbuff[1] | 0x8140, nowait, sbuff, 64, (void *)sbuff[2], 64, func, (void *)sbuff[2]);
        if (func)
            SetGp(gp);
    } else if (command == 0x81C0 || command == 0x81D0) {
        int *req;
        void *recv;
        int size;

        req = (int *)sbuff[1];
        ((unsigned short *)req)[1] = sbuff[2];
        if (command == 0x81D0)
            req[1] = sbuff[5];
        recv = (void *)sbuff[3];
        size = sbuff[4];
        if (!recv) {
            recv = ret;
            size = 4;
        }
        if (func)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, nowait, (void *)sbuff[1], (sbuff[2] + 1) << 3, recv, size, func, sbuff);
        if (func)
            SetGp(gp);
        if (sbuff[3])
            ret[0] = *(int *)sbuff[3];
    } else if (command >= 0x9000 && command <= 0x90F0) {
        if (func)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, nowait, (void *)sbuff[1], sbuff[2], sbuff, 16, func, sbuff);
        if (func)
            SetGp(gp);
        ret[0] = sbuff[0];
    } else {
        if (func)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, nowait, sbuff, 64, sbuff, 16, func, sbuff);
        if (func)
            SetGp(gp);
        ret[0] = sbuff[0];
    }
    if (command == 0x8160 || command == 0x8170)
        ret[0] = old;
    return ret[0];
}
