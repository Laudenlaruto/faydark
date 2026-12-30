/* main/sceCdCallback .. main/sceCdReadIOPm: Sony SDK libcdvd, initialisation, callbacks, "N" commands.
 * The callbacks run with the $gp of the code that set them. */

typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned int size_t;

typedef struct {
    int rpcd[4];
    u_int command;
    void *buff;
    void *gp;
    void *func;
    void *para;
    void *serve;
} sceSifClientData;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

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

typedef struct {
    u_int lsn;
    u_int size;
    char name[16];
    u_char date[8];
    u_int flag;
} sceCdlFILE;

typedef struct {
    u_char trycount;
    u_char spindlctrl;
    u_char datapattern;
    u_char pad;
} sceCdRMode;

/* the unaligned ends of a read, handed back by the IOP */
typedef struct {
    int size1;
    int size2;
    u_char *dest1;
    u_char *dest2;
    u_char buf1[64];
    u_char buf2[64];
} cd_rd_intr;

typedef struct {
    u_int lbn;                  /* 0x00 */
    u_int sectors;              /* 0x04 */
    void *buf;                  /* 0x08 */
    sceCdRMode mode;            /* 0x0C */
    void *intr;                 /* 0x10 */
    void *pos;                  /* 0x14 */
} cd_read_param;

typedef struct {
    sceCdlFILE file;            /* 0x000 */
    char name[256];             /* 0x024 */
    void *dest;                 /* 0x124 */
    int layer;                  /* 0x128 */
} cd_search_param;

extern int DIntr(void);
extern int EIntr(void);
extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int PollSema(int id);
extern int SignalSema(int id);
extern int iSignalSema(int id);
extern int GetThreadId(void);
extern int ReferThreadStatus(int id, struct ThreadParam *info);
extern int CreateThread(struct ThreadParam *param);
extern int StartThread(int id, void *arg);
extern int ChangeThreadPriority(int id, int prio);
extern int DelayThread(int usec);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern int sceSifCheckStatRpc(sceSifClientData *cd);
extern void sceSifWriteBackDCache(void *addr, int size);
extern void sceSifAddCmdHandler(u_int fid, void *func, void *data);
extern void sceSifRemoveCmdHandler(u_int fid);
extern void scePrintf(const char *fmt, ...);
extern void *memcpy(void *d, const void *s, size_t n);
extern int WaitSema(int id);
extern void ExitDeleteThread(void);
extern void (*sceCdPoffCbfunc)(void *);
extern void *sceCdPoffCbdata;
extern void *sceCdCb_Gp, *sceCdCbPoff_Gp;
extern void _Cdvd_cbLoop(void *arg);
extern void _sceCd_Poff_Intr(void *pkt, void *data);

/* The callback _sceCd_cd_callback runs in the interrupt of the DMA; what it shares with the threads is volatile, as retail's
   repeated reads show (0x2E2414 to 0x2E2420). */
extern int SCE_CD_debug, cb_thid, scmd_sema_keep_cmd, ncmd_sema_keep_cmd;
extern volatile int Init_seq; /* read by _sceCd_Poff_Intr, a handler of the SIF's DMA interrupt */
extern volatile int cb_semid, _sceCd_ncmd_semid, _sceCd_scmd_semid, _sceCd_rcmd_semid, _sceCd_c_cb_sem, _sceCd_ee_read_mode;
extern int _ncmd_bind, _icmd_bind, _sf_bind, _scmd_dr_bind, _scmd_bind, _it_bind;
extern volatile int sceCdCbfunc_num;
extern volatile int sceCdCbfunc_number;
extern u_int _sceCd_ncmdrdata[24];
extern cd_read_param _sceCd_ncmdsdata;
extern cd_rd_intr _sceCd_rd_intr_data;
extern u_int _sceCd_Read_cur_pos;
extern sceSifClientData _sceCd_cd_ncmd, _sceCd_cd_scmd, cdrdsf, cdit, cddr;
extern u_int _sceCd_scmdrdata[4], _sceCd_scmdsdata[2], _sceCd_rcmdrdata[4];
extern void (*sceCdCbfunc)(int);
extern int my_thid;
extern struct ThreadParam my_th_info, cb_tp;
extern cd_search_param _sf_data;
extern u_int sfrdata;
extern int _i_mode, _dr_mode;
extern const char D_0047BAA8[], D_0047BAC8[], D_0047BAE0[], D_0047BAF0[], D_0047BB00[], D_0047BB18[], D_0047BB40[],
    D_0047BB58[], D_0047BB68[], D_0047BB78[], D_0047BBA0[], D_0047BBB8[], D_0047BBD8[], D_0047BBE8[], D_0047BC00[],
    D_0047BC20[], D_0047BC38[], D_0047BC50[], D_0047BC68[], D_0047BC78[];

#define UNCACHED(p) ((u_int *)((u_int)(p) | 0x20000000))
#define DELAY() \
    { \
        int n = 0x100000; \
        while (--n != -1) \
            ; \
    }

int sceCdSync(int mode);
int sceCdSyncS(int mode);
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);
int sceCdDiskReady_old(int mode);
int _sceCd_ncmd_prechk(int cmd);
int sceCdNcmdDiskReady(void);
int PowerOffCB(void);

/* The global pointer goes to and comes from memory directly: C has no word for the register. */
#define StoreGp(var) asm volatile("sw $28,%0" : "=m"(var))
#define SwapGp(old, var) asm volatile("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(var))
#define RestoreGp(old) asm volatile("move $28,%0" : : "r"(old))

void (*sceCdCallback(void (*func)(int)))(int)
{
    void (*old)(int);
    int on;

    if (sceCdSync(1))
        return 0;
    on = DIntr();
    old = sceCdCbfunc;
    sceCdCbfunc = func;
    StoreGp(sceCdCb_Gp);
    if (on)
        EIntr();
    return old;
}

#ifdef NONMATCHING
/* Not matching: the order of the four stores before ExitDeleteThread; it is retail's when sceCdPoffCbfunc_num is volatile,
   but nothing else shows that it is. */
extern int sceCdPoffCbfunc_num;
/* The callback thread: waits for the end of a command and calls the callback with its global pointer. */
void _Cdvd_cbLoop(void *arg)
{
    void *gp;

    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            sceCdPoffCbfunc_num = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0)
            scePrintf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", sceCdCbfunc, sceCdCbfunc_number);
        if (sceCdCbfunc && sceCdCbfunc_number) {
            SwapGp(gp, sceCdCb_Gp);
            sceCdCbfunc(sceCdCbfunc_number);
            RestoreGp(gp);
        }
        _sceCd_c_cb_sem = 0;
    }
}
#endif

void (*sceCdPOffCallback(void (*func)(void *), void *data))(void *)
{
    void (*old)(void *);
    int on;

    if (_icmd_bind < 0)
        PowerOffCB();
    on = DIntr();
    old = sceCdPoffCbfunc;
    sceCdPoffCbdata = data;
    sceCdPoffCbfunc = func;
    StoreGp(sceCdCbPoff_Gp);
    if (on)
        EIntr();
    return old;
}

void _sceCd_Poff_Intr(void *pkt, void *data)
{
    void *gp;

    if (sceCdPoffCbfunc && !Init_seq) {
        SwapGp(gp, sceCdCbPoff_Gp);
        sceCdPoffCbfunc(sceCdPoffCbdata);
        RestoreGp(gp);
    }
}

/* 13 of 40: retail reloads sceCdCbfunc_num after each store (the volatile here reproduces part of it). */
void _sceCd_cd_callback(void *arg)
{
    sceCdCbfunc_num = *(int *)arg;
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(_sceCd_ncmd_semid);
    if (cb_thid != 0 && sceCdCbfunc != 0)
        iSignalSema(cb_semid);
    else
        _sceCd_c_cb_sem = 0;
    sceCdCbfunc_num = 0;
}

int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size)
{
    int ret = 1;

    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        cb_tp.stackSize = stack_size;
        cb_tp.entry = _Cdvd_cbLoop;
        cb_tp.stack = stack_addr;
        cb_tp.initPriority = cb_prio;
        cb_tp.gpReg = 0;
        cb_thid = CreateThread(&cb_tp);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, cb_prio);
        ret = 0;
    }
    return ret;
}

void _sceCd_cd_read_intr(void *arg)
{
    cd_rd_intr *p = (cd_rd_intr *)UNCACHED(arg);
    int i;

    if (p->size1 > 0) {
        u_char *d = p->dest1;
        u_char *ud = (u_char *)UNCACHED(d);

        for (i = 0; i < p->size1; i++)
            d[i] = ud[i] = p->buf1[i];
    }
    if (p->size2 > 0) {
        u_char *d = p->dest2;
        u_char *ud = (u_char *)UNCACHED(d);

        for (i = 0; i < p->size2; i++)
            d[i] = ud[i] = p->buf2[i];
    }
    _sceCd_cd_callback((void *)&sceCdCbfunc_num);
}

/* 37 of 46: retail sets the semaphore parameters inside each branch of the -1 tests. */
void cmd_sem_init(void)
{
    struct SemaParam sp;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        sp.initCount = 1;
        sp.maxCount = 1;
        sp.option = 0;
        _sceCd_ncmd_semid = CreateSema(&sp);
        _sceCd_scmd_semid = CreateSema(&sp);
        _sceCd_rcmd_semid = CreateSema(&sp);
        sp.initCount = 0;
        cb_semid = CreateSema(&sp);
        _sceCd_c_cb_sem = 0;
    }
}

/* 35 of 40: retail loads cb_semid's address before the branch. */
void cdvd_exit(void)
{
    int intr;

    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(cb_semid);
    intr = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (intr)
        EIntr();
}

int PowerOffCB(void)
{
    int intr;

    Init_seq = 1;
    intr = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (intr)
        EIntr();
    Init_seq = 0;
    _icmd_bind = 1;
    return 1;
}

/* 130 of 189 aligned: first pass, the name copy and retry loops differ. */
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)
{
    int i, ret;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid))
        return 0;
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0)
                    scePrintf(D_0047BAA8);
                DELAY();
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            DELAY();
        }
    }
    for (i = 0; i < 256; i++) {
        if ((_sf_data.name[i] = name[i]) == 0)
            break;
    }
    if (i == 256)
        _sf_data.name[255] = 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BAC8, _sf_data.name);
    _sf_data.layer = layer;
    _sf_data.dest = &_sf_data;
    sceSifWriteBackDCache(&_sf_data, sizeof(_sf_data));
    if (sceSifCallRpc(&cdrdsf, 0, 0, &_sf_data, sizeof(_sf_data), &sfrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy(fp, (void *)((u_int)&_sf_data | 0x20000000), sizeof(*fp));
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BAE0, fp->name);
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BAF0, fp->size);
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BB00, fp->lsn);
    ret = *UNCACHED(&sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

int sceCdSearchFile(sceCdlFILE *fp, const char *name)
{
    return sceCdLayerSearchFile(fp, name, 0);
}

/* 79 of 84 aligned: first pass. */
int _sceCd_ncmd_prechk(int cmd)
{
    int i;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BB18, cmd, ncmd_sema_keep_cmd);
        return 0;
    }
    ncmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_ncmd_bind >= 0)
        return 1;
    while (1) {
        if (sceSifBindRpc(&_sceCd_cd_ncmd, 0x80000595, 0) < 0) {
            if (SCE_CD_debug > 0)
                scePrintf(D_0047BB40);
            DELAY();
            continue;
        }
        if (_sceCd_cd_ncmd.serve != 0)
            break;
        DELAY();
    }
    _ncmd_bind = 0;
    return 1;
}

int sceCdNcmdDiskReady(void)
{
    int ret;

    if (_sceCd_ncmd_prechk(2) == 0)
        return 0;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 14, 0, 0, 0, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    ret = UNCACHED(_sceCd_ncmdrdata)[0];
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

int sceCdSync(int mode)
{
    if (mode == 0) {
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BB58);
        while (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd) != 0)
            DelayThread(4000);
        return 0;
    }
    if (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd) != 0)
        return 1;
    return 0;
}

int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BB68);
        while (sceSifCheckStatRpc(&_sceCd_cd_scmd) != 0)
            DelayThread(4000);
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCd_cd_scmd);
}

/* 79 of 84 aligned: first pass. */
int _sceCd_scmd_prechk(int cmd)
{
    int i;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BB78, cmd, scmd_sema_keep_cmd);
        return 0;
    }
    scmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind >= 0)
        return 1;
    while (1) {
        if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
            if (SCE_CD_debug > 0)
                scePrintf(D_0047BBA0);
            DELAY();
            continue;
        }
        if (_sceCd_cd_scmd.serve != 0)
            break;
        DELAY();
    }
    _scmd_bind = 0;
    return 1;
}

int _sceCdSC(int code, int *param)
{
    *param = code == 0x8001 ? _sceCd_ncmd_semid
           : code == 0x8003 ? (int)_sceCd_ncmdrdata
           : code == 0x8002 ? (int)&_sceCd_ncmdsdata
           : code == 0x8004 ? (int)&_sceCd_cd_ncmd
           : code == 0x8011 ? _sceCd_scmd_semid
           : code == 0x8013 ? (int)_sceCd_scmdrdata
           : code == 0x8012 ? (int)_sceCd_scmdsdata
           : code == 0x8014 ? (int)&_sceCd_cd_scmd
           : 0;
    return 1;
}

int sceCdInit(int init_mode)
{
    static int c_cnt;
    int r, ret, v1, v2, v3;
    u_int *p;

    if (sceCdSyncS(1))
        return 0;
    sceSifInitRpc(0);
    my_thid = GetThreadId();
    Init_seq = 1;
    _sf_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    _it_bind = -1;
    _icmd_bind = -1;
    _sceCd_ee_read_mode = 0;
    c_cnt++;
    while (1) {
        r = sceSifBindRpc(&cdit, 0x80000592, 0);
        if (r < 0) {
            if (SCE_CD_debug > 0)
                scePrintf(D_0047BBB8, r, c_cnt);
            DELAY();
            continue;
        }
        if (cdit.serve != 0) {
            _i_mode = init_mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&_i_mode, 4);
            p = _sceCd_scmdrdata;
            if (sceSifCallRpc(&cdit, 0, 0, &_i_mode, 4, p, 16, 0, 0) < 0) {
                Init_seq = 0;
                return 0;
            }
            break;
        }
        DELAY();
    }
    v1 = *UNCACHED(&p[1]);
    v2 = *UNCACHED(&p[2]);
    v3 = *UNCACHED(&p[3]);
    ret = 1;
    if (v3 != 0xff) {
        if (v3 == 0xfe)
            SCE_CD_debug = 1;
        else if (v1 / 256 < 2 || v2 / 256 < 2)
            ret = 2;
    }
    Init_seq = 0;
    switch (init_mode) {
    case 5:
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BBD8);
        cdvd_exit();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        cb_semid = -1;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }
    return ret;
}

int sceCdDiskReady_old(int mode)
{
    int i, ret;

    if (SCE_CD_debug > 0)
        scePrintf(D_0047BBE8);
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid))
        return 6;
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        if (mode == 8)
            return -1;
        return 6;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059A, 0) < 0) {
                if (SCE_CD_debug > 0)
                    scePrintf(D_0047BC00);
                i = 0x100000;
                while (--i != -1)
                    ;
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            i = 0x100000;
            while (--i != -1)
                ;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        if (mode == 8)
            return -1;
        return 6;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC20);
    ret = UNCACHED(_sceCd_scmdrdata)[0];
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdDiskReady(int mode)
{
    int i, n, ret;

    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC38);
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        if (mode == 8)
            return -1;
        return 6;
    }
    sceSifInitRpc(0);
    n = 0;
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059C, 0) < 0) {
                if (SCE_CD_debug > 0)
                    scePrintf(D_0047BC00);
                i = 0x100000;
                while (--i != -1)
                    ;
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            if (n > 16) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            i = 0x100000;
            while (--i != -1)
                ;
            n++;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        if (mode == 8)
            return -1;
        return 6;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC20);
    ret = UNCACHED(_sceCd_rcmdrdata)[0];
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}

/* 106 of 120: first pass; the sector-size switch is close. */
int sceCdRead(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode)
{
    cd_read_param *p = &_sceCd_ncmdsdata;
    int size;

    if (!(_sceCd_ee_read_mode & 1)) {
        if (sceCdNcmdDiskReady() == 6)
            return 0;
    }
    if (_sceCd_ncmd_prechk(4) == 0)
        return 0;
    p->lbn = lbn;
    p->sectors = sectors;
    p->buf = buf;
    p->mode.trycount = mode->trycount;
    p->mode.spindlctrl = mode->spindlctrl;
    p->mode.datapattern = mode->datapattern;
    p->intr = &_sceCd_rd_intr_data;
    p->pos = &_sceCd_Read_cur_pos;
    switch (mode->datapattern) {
    case 1:
        size = sectors * 2328;
        break;
    case 2:
        size = sectors * 2340;
        break;
    case 0:
    default:
        size = sectors * 2048;
        break;
    }
    _sceCd_Read_cur_pos = 0;
    if (!(_sceCd_ee_read_mode & 2))
        sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&_sceCd_rd_intr_data, sizeof(_sceCd_rd_intr_data));
    sceSifWriteBackDCache(p, sizeof(*p));
    sceSifWriteBackDCache(&_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC50);
    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 1, 1, p, sizeof(*p), 0, 0, _sceCd_cd_read_intr, &_sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC68);
    return 1;
}

/* 71 of 85: first pass. */
int sceCdReadIOPm(u_int lbn, u_int sectors, void *buf, sceCdRMode *mode)
{
    cd_read_param *p = &_sceCd_ncmdsdata;

    if (!(_sceCd_ee_read_mode & 1)) {
        if (sceCdNcmdDiskReady() == 6)
            return 0;
    }
    if (_sceCd_ncmd_prechk(5) == 0)
        return 0;
    p->lbn = lbn;
    p->sectors = sectors;
    p->buf = buf;
    p->mode.trycount = mode->trycount;
    p->mode.spindlctrl = mode->spindlctrl;
    p->mode.datapattern = mode->datapattern;
    p->intr = &_sceCd_rd_intr_data;
    p->pos = &_sceCd_Read_cur_pos;
    sceSifWriteBackDCache(p, sizeof(*p));
    sceCdCbfunc_num = 1;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 13, 1, p, sizeof(*p), 0, 0, _sceCd_cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC78);
    return 1;
}
