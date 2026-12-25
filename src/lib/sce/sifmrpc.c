/* main/sceSifMInitRpc: Sony SDK libkernl, SIF remote procedure calls for multi-thread servers (sifmrpc.c).
 * _request_end and sceSifMCallRpc read and switch $gp (inline assembly in the original): they stay asm. */

typedef unsigned int u_int;

typedef struct {
    u_int psize : 8;
    u_int dsize : 24;
    void *daddr;
    u_int fcode;
    u_int opt;
} sceSifCmdHdr;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    u_int value;
} sceSifCmdSRData;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

typedef struct {
    void *paddr;                /* 0x00 */
    u_int pid;                  /* 0x04 */
    int tid;                    /* 0x08 */
    u_int mode;                 /* 0x0C */
    u_int command;              /* 0x10 */
    void *buff;                 /* 0x14 */
    void *gp;                   /* 0x18 */
    void *func;                 /* 0x1C */
    void *para;                 /* 0x20 */
    void *serve;                /* 0x24 */
    int sema;                   /* 0x28: one call at a time */
    int unbind;                 /* 0x2C: answer to the unbind request */
    int buffersize;             /* 0x30 */
    int stacksize;              /* 0x34 */
    int prio;                   /* 0x38 */
} sceSifMClientData;

typedef struct {
    sceSifCmdHdr chdr;
    u_int rec_id;               /* 0x10 */
    void *pkt_addr;             /* 0x14 */
    u_int rpc_id;               /* 0x18 */
    sceSifMClientData *cl;      /* 0x1C */
    u_int sid;                  /* 0x20 */
    int arg[3];                 /* 0x24: buffer size, stack size, priority; or the server on unbind */
    int pad[4];
} sif_rpc_pkt;

typedef struct {
    int pid;
    sif_rpc_pkt *pkt_table;
    int npkt;
    int unused1;
    int unused2;
} sif_rpc_data;

extern int DIntr(void);
extern int EIntr(void);
extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int WaitSema(int id);
extern int scePrintf(const char *fmt, ...);
extern void sceSifAddCmdHandler(u_int fid, void *func, void *data);
extern void sceSifRemoveCmdHandler(u_int fid);
extern int sceSifAddRebootNotifyHandler(u_int pos, void *func, void *data);
extern int sceSifRemoveRebootNotifyHandler(u_int pos);
extern u_int sceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size);
extern u_int sceSifGetSreg(int no);
extern u_int sceSifSetSreg(int no, u_int value);
extern void _request_end_002E47C8(sif_rpc_pkt *p, sif_rpc_data *rd);

extern int _sceSifMInitCheck;
extern sif_rpc_pkt _packet_buffer_008E8400[32];
extern sif_rpc_data _data_table_008E8C00;
extern const char D_0047BDE8[];         /* the "only the wait mode is supported" message */
#define _rpc _data_table_008E8C00
#define _packet_buffer _packet_buffer_008E8400
#define _sceRpcGetPacket _sceRpcGetPacket_002E4700
#define _sceRpcFreePacket _sceRpcFreePacket_002E47A8

void _iopnotify(int mode, void *data);
int sceSifMBindRpcParam(sceSifMClientData *cd, u_int sid, u_int mode, int buffersize, int stacksize, int prio);

void sceSifMInitRpc(u_int mode)
{
    sceSifCmdSRData *sr;

    if (_sceSifMInitCheck)
        return;
    _sceSifMInitCheck = 1;
    DIntr();
    _rpc.pkt_table = (sif_rpc_pkt *)((u_int)_packet_buffer | 0x20000000);
    _rpc.npkt = 32;
    _rpc.pid = 1;
    _rpc.unused1 = 0;
    _rpc.unused2 = 0;
    sceSifAddCmdHandler(0x80000018, _request_end_002E47C8, &_rpc);
    EIntr();
    sr = (sceSifCmdSRData *)&_packet_buffer[1];
    sr->rno = 1;
    sr->value = 1;
    sceSifSendCmd(0x80000001, sr, sizeof(*sr), 0, 0, 0);
    while (sceSifGetSreg(1) == 0)
        ;
    sceSifAddRebootNotifyHandler(0x80000014, _iopnotify, 0);
}

void _iopnotify(int mode, void *data)
{
    if (mode == 1) {
        _sceSifMInitCheck = 0;
        sceSifSetSreg(1, 0);
    }
}

void sceSifMExitRpc(void)
{
    _sceSifMInitCheck = 0;
    sceSifRemoveCmdHandler(0x80000018);
    sceSifRemoveRebootNotifyHandler(0x80000014);
}

sif_rpc_pkt *_sceRpcGetPacket(sif_rpc_data *rd)
{
    sif_rpc_pkt *p;
    int i, rid;

    DIntr();
    p = rd->pkt_table;
    for (i = 0; i < rd->npkt; i++, p++) {
        if (!(p->rec_id & 1)) {
            p->rec_id = (i << 16) | 5;
            if (++rd->pid == 1) {
                rd->pid++;
                rid = 1;
            } else {
                rid = rd->pid;
            }
            p->pkt_addr = p;
            p->rpc_id = rid;
            EIntr();
            return p;
        }
    }
    EIntr();
    return 0;
}

void _sceRpcFreePacket(sif_rpc_pkt *p)
{
    p->rpc_id = 0;
    p->rec_id &= 0xfffffffe;
}

int sceSifMBindRpc(sceSifMClientData *cd, u_int sid, u_int mode)
{
    return sceSifMBindRpcParam(cd, sid, mode, 0x800, 0x2000, 0x20);
}

int sceSifMBindRpcParam(sceSifMClientData *cd, u_int sid, u_int mode, int buffersize, int stacksize, int prio)
{
    struct SemaParam sp;
    sif_rpc_pkt *p;
    int tid;

    if (mode != 0) {
        scePrintf(D_0047BDE8);
        return -1;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    sp.option = 0;
    cd->sema = CreateSema(&sp);
    if (cd->sema < 0)
        return -3;
    WaitSema(cd->sema);
    cd->command = sid;
    cd->serve = 0;
    cd->buffersize = buffersize;
    cd->stacksize = stacksize;
    cd->prio = prio;
    p = _sceRpcGetPacket(&_rpc);
    if (!p) {
        DeleteSema(cd->sema);
        return -1;
    }
    cd->paddr = p;
    cd->pid = p->rpc_id;
    p->sid = sid;
    p->arg[0] = buffersize;
    p->arg[1] = stacksize;
    p->arg[2] = prio;
    p->pkt_addr = p;
    p->cl = cd;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    tid = CreateSema(&sp);
    cd->tid = tid;
    if (tid < 0) {
        _sceRpcFreePacket(p);
        DeleteSema(cd->sema);
        return -3;
    }
    if (!sceSifSendCmd(0x80000019, p, sizeof(*p), 0, 0, 0)) {
        _sceRpcFreePacket(p);
        DeleteSema(tid);
        DeleteSema(cd->sema);
        return -2;
    }
    WaitSema(tid);
    DeleteSema(tid);
    if (cd->serve == 0)
        DeleteSema(cd->sema);
    return 0;
}

#ifdef NONMATCHING
/* 61 of 71 aligned, same size: retail loads p->rpc_id, cd->command and 1 before the first store to cd;
 * ours stores cd->pid's neighbours first and picks another register for the 1. Reordering the
 * assignments does not help. */
int sceSifMUnBindRpc(sceSifMClientData *cd, u_int mode)
{
    struct SemaParam sp;
    sif_rpc_pkt *p;
    int tid;
    int ret;

    if (mode != 0) {
        scePrintf(D_0047BDE8);
        return -1;
    }
    WaitSema(cd->sema);
    p = _sceRpcGetPacket(&_rpc);
    ret = -1;
    if (p) {
        cd->pid = p->rpc_id;
        cd->paddr = p;
        p->sid = cd->command;
        p->pkt_addr = p;
        p->cl = cd;
        p->arg[0] = (int)cd->serve;
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = 0;
        tid = CreateSema(&sp);
        cd->tid = tid;
        if (tid < 0) {
            _sceRpcFreePacket(p);
            return -3;
        }
        if (!sceSifSendCmd(0x8000001D, p, sizeof(*p), 0, 0, 0)) {
            _sceRpcFreePacket(p);
            DeleteSema(tid);
            return -2;
        }
        WaitSema(tid);
        DeleteSema(tid);
        DeleteSema(cd->sema);
        ret = cd->unbind;
    }
    return ret;
}
#endif
