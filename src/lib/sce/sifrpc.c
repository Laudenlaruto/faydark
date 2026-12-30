/* main/sceSifInitRpc: Sony SDK libkernl, SIF remote procedure calls (sifrpc.c).
 * The end function runs with the caller's $gp: reading and setting that register is all the assembly there is. */

typedef unsigned int u_int;
typedef unsigned long u_long;

typedef struct {
    u_int psize : 8;
    u_int dsize : 24;
    void *daddr;
    u_int fcode;
    u_int opt;
} sceSifCmdHdr;

typedef struct {
    u_int data;
    u_int addr;
    u_int size;
    u_int mode;
} sceSifDmaData;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

typedef struct _sif_rpc_data {
    void *paddr;                /* 0x00: the packet of the request in progress */
    u_int pid;                  /* 0x04 */
    int tid;                    /* 0x08: semaphore the caller waits on, or -1 */
    u_int mode;                 /* 0x0C */
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void *);

typedef struct _sif_client_data {
    sceSifRpcData rpcd;
    u_int command;              /* 0x10 */
    void *buff;                 /* 0x14 */
    void *gp;                   /* 0x18 */
    sceSifEndFunc func;         /* 0x1C */
    void *para;                 /* 0x20 */
    struct _sif_serve_data *serve;      /* 0x24 */
} sceSifClientData;

typedef struct _sif_receive_data {
    sceSifRpcData rpcd;
    void *src;                  /* 0x10 */
    void *dest;                 /* 0x14 */
    int size;                   /* 0x18 */
} sceSifReceiveData;

typedef void *(*sceSifRpcFunc)(u_int fno, void *buff, int size);

typedef struct _sif_serve_data {
    u_int command;              /* 0x00 */
    sceSifRpcFunc func;         /* 0x04 */
    void *buff;                 /* 0x08 */
    int size;                   /* 0x0C */
    sceSifRpcFunc cfunc;        /* 0x10 */
    void *cbuff;                /* 0x14 */
    int size2;                  /* 0x18 */
    sceSifClientData *client;   /* 0x1C */
    void *paddr;                /* 0x20 */
    u_int fno;                  /* 0x24 */
    void *receive;              /* 0x28 */
    int rsize;                  /* 0x2C */
    int rmode;                  /* 0x30 */
    u_int rid;                  /* 0x34 */
    struct _sif_serve_data *link;       /* 0x38 */
    struct _sif_serve_data *next;       /* 0x3C */
    struct _sif_queue_data *base;       /* 0x40 */
} sceSifServeData;

typedef struct _sif_queue_data {
    int key;                    /* 0x00: the serving thread */
    int active;                 /* 0x04 */
    struct _sif_serve_data *link;      /* 0x08 */
    sceSifServeData *start;     /* 0x0C */
    sceSifServeData *end;       /* 0x10 */
    struct _sif_queue_data *next;       /* 0x14 */
} sceSifQueueData;

/* the packets: 64 bytes each, a common head and one tail per command */
typedef struct {
    sceSifCmdHdr chdr;
    u_int rec_id;               /* 0x10: bit 0 in use, bit 2 "has a client slot", slot number << 16 */
    void *pkt_addr;             /* 0x14 */
    u_int rpc_id;               /* 0x18 */
    union {
        struct {                /* 0x80000008: request end */
            void *cl;           /* 0x1C */
            u_int cid;          /* 0x20 */
            void *sd;           /* 0x24 */
            void *buf;          /* 0x28 */
            void *cbuf;         /* 0x2C */
        } end;
        struct {                /* 0x80000009: bind */
            sceSifClientData *cl;       /* 0x1C */
            u_int sid;          /* 0x20 */
        } bind;
        struct {                /* 0x8000000A: call */
            sceSifClientData *cl;       /* 0x1C */
            u_int fno;          /* 0x20 */
            int size;           /* 0x24 */
            void *receive;      /* 0x28 */
            int rsize;          /* 0x2C */
            int rmode;          /* 0x30 */
            sceSifServeData *sd;        /* 0x34 */
        } call;
        struct {                /* 0x8000000C: get other data */
            sceSifReceiveData *rd;      /* 0x1C */
            void *src;          /* 0x20 */
            void *dest;         /* 0x24 */
            int size;           /* 0x28 */
        } rdata;
        int pad[9];
    } u;
} sif_rpc_pkt;

typedef struct {
    int pid;                    /* 0x00 */
    sif_rpc_pkt *pkt_table;     /* 0x04 */
    int npkt;                   /* 0x08 */
    int unused1;                /* 0x0C */
    int unused2;                /* 0x10 */
    sif_rpc_pkt *rdata_table;   /* 0x14 */
    int nrdata;                 /* 0x18 */
    sif_rpc_pkt *client_table;  /* 0x1C */
    int nclient;                /* 0x20 */
    int rdata_idx;              /* 0x24 */
    sceSifQueueData *active_queue;      /* 0x28 */
} sif_rpc_data;

extern int DIntr(void);
extern int EIntr(void);
extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int WaitSema(int id);
extern int iWakeupThread(int id);
extern int SleepThread(void);
extern int iSetTimerAlarm(u_long count, u_long (*func)(int, u_long, u_long, void *), void *arg);
extern void sceSifInitCmd(void);
extern void sceSifExitCmd(void);
extern void sceSifAddCmdHandler(u_int fid, void *func, void *data);
extern u_int sceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size);
extern u_int isceSifSendCmd(u_int fid, void *pp, int ps, void *src, void *dst, int size);
extern u_int sceSifGetReg(u_int reg);
extern u_int sceSifSetReg(u_int reg, u_int value);
extern u_int sceSifGetSreg(int no);
extern u_int sceSifSetDma(sceSifDmaData *dma, int n);
extern void sceSifWriteBackDCache(void *addr, int size);
extern int iSignalSema(int id);

extern int _sceSifInitCheck;
extern sif_rpc_pkt _packet_buffer_008DEC40[32];
extern sif_rpc_pkt _free_buffer[32];
extern sif_rpc_pkt _free_buffer2[32];
extern sif_rpc_data _data_table_008E0440;
#define _rpc _data_table_008E0440
#define _packet_buffer _packet_buffer_008DEC40
#define _sceRpcGetPacket _sceRpcGetPacket_002D7AD0
#define _request_end _request_end_002D7C08
#define _sceRpcFreePacket _sceRpcFreePacket_002D7B78

void _request_end(sif_rpc_pkt *p, sif_rpc_data *rd);
void _request_bind(sif_rpc_pkt *p, sif_rpc_data *rd);
void _request_call(sif_rpc_pkt *p, sif_rpc_data *rd);
void _request_rdata(sif_rpc_pkt *p, sif_rpc_data *rd);

void sceSifInitRpc(int mode)
{
    sceSifCmdHdr *h;

    DIntr();
    if (_sceSifInitCheck) {
        EIntr();
        return;
    }
    _sceSifInitCheck = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    _rpc.pkt_table = (sif_rpc_pkt *)((u_int)_packet_buffer | 0x20000000);
    _rpc.npkt = 32;
    _rpc.unused1 = 0;
    _rpc.unused2 = 0;
    _rpc.rdata_table = (sif_rpc_pkt *)((u_int)_free_buffer | 0x20000000);
    _rpc.nrdata = 32;
    _rpc.client_table = (sif_rpc_pkt *)((u_int)_free_buffer2 | 0x20000000);
    _rpc.nclient = 32;
    _rpc.pid = 1;
    _rpc.rdata_idx = 0;
    sceSifAddCmdHandler(0x80000008, _request_end, &_rpc);
    sceSifAddCmdHandler(0x80000009, _request_bind, &_rpc);
    sceSifAddCmdHandler(0x8000000A, _request_call, &_rpc);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &_rpc);
    EIntr();
    if (sceSifGetReg(0x80000002))
        return;
    h = &_packet_buffer[1].chdr;
    h->opt = 1;
    sceSifSendCmd(0x80000002, h, sizeof(*h), 0, 0, 0);
    while (sceSifGetSreg(0) == 0)
        ;
    sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    _sceSifInitCheck = 0;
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

void _request_end(sif_rpc_pkt *p, sif_rpc_data *rd)
{
    sceSifClientData *cl;

    switch (p->u.end.cid) {
    case 0x8000000A:
        cl = p->u.end.cl;
        if (cl->func) {
            void *gp = SetGp(cl->gp);

            cl->func(cl->para);
            SetGp(gp);
            cl = p->u.end.cl;
        }
        break;
    case 0x80000009:
        cl = p->u.end.cl;
        cl->serve = p->u.end.sd;
        cl->buff = p->u.end.buf;
        break;
    case 0x8000000C:
    default:
        cl = p->u.end.cl;
        break;
    }
    if (cl->rpcd.tid >= 0)
        iSignalSema(cl->rpcd.tid);
    _sceRpcFreePacket(cl->rpcd.paddr);
    cl->rpcd.paddr = 0;
}

int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *recv, int rsize,
                  sceSifEndFunc func, void *para)
{
    struct SemaParam sp;
    sif_rpc_pkt *p;

    p = _sceRpcGetPacket(&_rpc);
    if (!p)
        return -1;
    cd->para = para;
    cd->rpcd.pid = p->rpc_id;
    cd->rpcd.paddr = p;
    cd->func = func;
    cd->gp = GetGp();
    p->u.call.fno = fno;
    p->u.call.size = ssize;
    p->u.call.receive = recv;
    p->u.call.rsize = rsize;
    p->pkt_addr = p;
    p->u.call.sd = cd->serve;
    p->u.call.cl = cd;
    if (!(mode & 2)) {
        if (send == recv) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0)
                sceSifWriteBackDCache(send, ssize);
            if (rsize > 0)
                sceSifWriteBackDCache(recv, rsize);
        }
    }
    if (mode & 1) {
        if (!func)
            p->u.call.rmode = 0;
        else
            p->u.call.rmode = 1;
        cd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000A, p, sizeof(*p), send, cd->buff, ssize))
            return 0;
        _sceRpcFreePacket(p);
        return -2;
    }
    sp.maxCount = 1;
    sp.initCount = 0;
    cd->rpcd.tid = CreateSema(&sp);
    if (cd->rpcd.tid < 0) {
        _sceRpcFreePacket(p);
        return -3;
    }
    p->u.call.rmode = 1;
    if (!sceSifSendCmd(0x8000000A, p, sizeof(*p), send, cd->buff, ssize)) {
        DeleteSema(cd->rpcd.tid);
        _sceRpcFreePacket(p);
        return -2;
    }
    WaitSema(cd->rpcd.tid);
    DeleteSema(cd->rpcd.tid);
    return 0;
}

sif_rpc_pkt *_sceRpcGetFPacket(sif_rpc_data *rd)
{
    rd->rdata_idx = rd->rdata_idx % rd->nrdata;
    return &rd->rdata_table[rd->rdata_idx++];
}

sif_rpc_pkt *_sceRpcGetFPacket2(sif_rpc_data *rd, int rid)
{
    if (rid < 0 || rid >= rd->nclient)
        return _sceRpcGetFPacket(rd);
    return &rd->client_table[rid];
}

u_long _alarm_rdata(int id, u_long count, u_long now, void *arg)
{
    sif_rpc_pkt *e = arg;

    if (isceSifSendCmd(0x80000008, e, sizeof(*e), e->u.end.sd, e->u.end.buf, (int)e->u.end.cbuf))
        return 0;
    return 0x800;
}

void _request_rdata(sif_rpc_pkt *p, sif_rpc_data *rd)
{
    sif_rpc_pkt *e;
    void *paddr, *cl;

    if (p->rec_id & 4)
        e = _sceRpcGetFPacket2(rd, p->rec_id >> 16);
    else
        e = _sceRpcGetFPacket(rd);
    paddr = p->pkt_addr;
    cl = p->u.rdata.rd;
    e->pkt_addr = paddr;
    e->u.end.cl = cl;
    e->u.end.cid = 0x8000000C;
    e->u.end.sd = p->u.rdata.src;
    e->u.end.buf = p->u.rdata.dest;
    e->u.end.cbuf = (void *)p->u.rdata.size;
    if (!isceSifSendCmd(0x80000008, e, sizeof(*e), p->u.rdata.src, p->u.rdata.dest, p->u.rdata.size))
        iSetTimerAlarm(0x800, _alarm_rdata, e);
}

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, u_int mode)
{
    struct SemaParam sp;
    sif_rpc_pkt *p;

    p = _sceRpcGetPacket(&_rpc);
    if (!p)
        return -1;
    rd->rpcd.paddr = p;
    rd->rpcd.pid = p->rpc_id;
    p->u.rdata.src = src;
    p->u.rdata.dest = dest;
    p->u.rdata.size = size;
    p->pkt_addr = p;
    p->u.rdata.rd = rd;
    if (!(mode & 1)) {
        sp.maxCount = 1;
        sp.initCount = 0;
        rd->rpcd.tid = CreateSema(&sp);
        if (rd->rpcd.tid < 0) {
            _sceRpcFreePacket(p);
            return -3;
        }
        if (!sceSifSendCmd(0x8000000C, p, sizeof(*p), 0, 0, 0)) {
            _sceRpcFreePacket(p);
            DeleteSema(rd->rpcd.tid);
            return -2;
        }
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
        return 0;
    }
    rd->rpcd.tid = -1;
    if (!sceSifSendCmd(0x8000000C, p, sizeof(*p), 0, 0, 0)) {
        _sceRpcFreePacket(p);
        return -2;
    }
    return 0;
}

sceSifServeData *_search_svdata(u_int sid, sif_rpc_data *rd)
{
    sceSifQueueData *q;
    sceSifServeData *s;

    for (q = rd->active_queue; q; q = q->next)
        for (s = q->link; s; s = s->link)
            if (s->command == sid)
                return s;
    return 0;
}

u_long _alarm_bind(int id, u_long count, u_long now, void *arg)
{
    if (isceSifSendCmd(0x80000008, arg, sizeof(sif_rpc_pkt), 0, 0, 0))
        return 0;
    return 0x800;
}

void _request_bind(sif_rpc_pkt *p, sif_rpc_data *rd)
{
    sif_rpc_pkt *e;
    sceSifServeData *s;
    void *paddr, *cl;

    e = _sceRpcGetFPacket(rd);
    paddr = p->pkt_addr;
    cl = p->u.bind.cl;
    e->pkt_addr = paddr;
    e->u.end.cl = cl;
    e->u.end.cid = 0x80000009;
    s = _search_svdata(p->u.bind.sid, rd);
    if (!s) {
        e->u.end.sd = 0;
        e->u.end.buf = 0;
    } else {
        e->u.end.sd = s;
        e->u.end.buf = s->buff;
    }
    if (!isceSifSendCmd(0x80000008, e, sizeof(*e), 0, 0, 0))
        iSetTimerAlarm(0x800, _alarm_bind, e);
}

int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode)
{
    struct SemaParam sp;
    sif_rpc_pkt *p;

    cd->command = 0;
    cd->serve = 0;
    p = _sceRpcGetPacket(&_rpc);
    if (!p)
        return -1;
    cd->rpcd.paddr = p;
    cd->rpcd.pid = p->rpc_id;
    p->u.bind.sid = sid;
    p->pkt_addr = p;
    p->u.bind.cl = cd;
    if (!(mode & 1)) {
        sp.maxCount = 1;
        sp.initCount = 0;
        cd->rpcd.tid = CreateSema(&sp);
        if (cd->rpcd.tid < 0) {
            _sceRpcFreePacket(p);
            return -3;
        }
        if (!sceSifSendCmd(0x80000009, p, sizeof(*p), 0, 0, 0)) {
            _sceRpcFreePacket(p);
            DeleteSema(cd->rpcd.tid);
            return -2;
        }
        WaitSema(cd->rpcd.tid);
        DeleteSema(cd->rpcd.tid);
        return 0;
    }
    cd->rpcd.tid = -1;
    if (!sceSifSendCmd(0x80000009, p, sizeof(*p), 0, 0, 0)) {
        _sceRpcFreePacket(p);
        return -2;
    }
    return 0;
}

void _request_call(sif_rpc_pkt *p, sif_rpc_data *rd)
{
    sceSifServeData *sd = p->u.call.sd;
    sceSifQueueData *q = sd->base;
    void *paddr;
    sceSifClientData *cl;

    if (!q->start)
        q->start = sd;
    else
        q->end->next = sd;
    q->end = sd;
    paddr = p->pkt_addr;
    cl = p->u.call.cl;
    sd->paddr = paddr;
    sd->client = cl;
    sd->fno = p->u.call.fno;
    sd->size = p->u.call.size;
    sd->receive = p->u.call.receive;
    sd->rsize = p->u.call.rsize;
    sd->rmode = p->u.call.rmode;
    sd->rid = p->rec_id;
    if (q->key >= 0 && !q->active)
        iWakeupThread(q->key);
}

int sceSifCheckStatRpc(sceSifRpcData *cd)
{
    sif_rpc_pkt *p = cd->paddr;

    if (!p || cd->pid != p->rpc_id || !(p->rec_id & 1))
        return 0;
    return 1;
}

void sceSifSetRpcQueue(sceSifQueueData *qd, int key)
{
    sceSifQueueData *q;

    DIntr();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    if (!_rpc.active_queue) {
        _rpc.active_queue = qd;
    } else {
        q = _rpc.active_queue;
        while (q->next)
            q = q->next;
        q->next = qd;
    }
    EIntr();
}

void sceSifRegisterRpc(sceSifServeData *sd, u_int sid, sceSifRpcFunc func, void *buff, sceSifRpcFunc cfunc,
                       void *cbuff, sceSifQueueData *qd)
{
    sceSifServeData *s;

    DIntr();
    sd->next = 0;
    sd->link = 0;
    sd->command = sid;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (!qd->link) {
        qd->link = sd;
    } else {
        s = qd->link;
        while (s->link)
            s = s->link;
        s->link = sd;
    }
    EIntr();
}

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd)
{
    sceSifServeData *s;

    DIntr();
    s = qd->link;
    if (s == sd) {
        qd->link = s->link;
    } else {
        while (s) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd)
{
    sceSifQueueData *q;

    DIntr();
    q = _rpc.active_queue;
    if (q == qd) {
        _rpc.active_queue = q->next;
    } else {
        while (q) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd)
{
    sceSifServeData *sd;

    DIntr();
    sd = qd->start;
    if (!sd) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = sd->next;
    }
    EIntr();
    return sd;
}

/* the request-end packet as a type of its own: through the union every field may overlap every load, and retail reads
   sd->client ahead of the store of cid */
typedef struct {
    sceSifCmdHdr chdr;
    u_int rec_id;               /* 0x10 */
    void *pkt_addr;             /* 0x14 */
    u_int rpc_id;               /* 0x18 */
    sceSifClientData *cl;       /* 0x1C */
    u_int cid;                  /* 0x20 */
    sceSifServeData *sd;        /* 0x24 */
    void *buf;                  /* 0x28 */
    void *cbuf;                 /* 0x2C */
    int pad[4];
} sif_end_pkt;

void sceSifExecRequest(sceSifServeData *sd)
{
    sceSifDmaData dma[2];
    sif_end_pkt *e;
    void *rec;
    int size, n, i;
    u_int r;

    size = 0;
    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec)
        size = sd->rsize;
    if (sd->size > 0)
        sceSifWriteBackDCache(sd->buff, sd->size);
    if (size > 0)
        sceSifWriteBackDCache(rec, size);
    DIntr();
    if (sd->rid & 4)
        e = (sif_end_pkt *)_sceRpcGetFPacket2(&_rpc, sd->rid >> 16);
    else
        e = (sif_end_pkt *)_sceRpcGetFPacket(&_rpc);
    EIntr();
    e->cid = 0x8000000A;
    e->cl = sd->client;
    if (sd->rmode) {
        while (!sceSifSendCmd(0x80000008, e, sizeof(*e), rec, sd->receive, size))
            ;
        return;
    }
    e->rpc_id = 0;
    e->rec_id = 0;
    n = 0;
    if (size > 0) {
        n = 1;
        dma[0].data = (u_int)rec;
        dma[0].addr = (u_int)sd->receive;
        dma[0].size = size;
        dma[0].mode = 0;
    }
    dma[n].data = (u_int)e;
    dma[n].addr = (u_int)sd->paddr;
    dma[n].size = sizeof(*e);
    dma[n].mode = 0;
    n++;
    do {
        r = sceSifSetDma(dma, n);
        if (r)
            break;
        i = 0x100000;
        while (--i != -1)
            ;
    } while (r == 0);
}

void sceSifRpcLoop(sceSifQueueData *qd)
{
    sceSifServeData *sd;

    while (1) {
        while ((sd = sceSifGetNextRequest(qd)))
            sceSifExecRequest(sd);
        SleepThread();
    }
}
