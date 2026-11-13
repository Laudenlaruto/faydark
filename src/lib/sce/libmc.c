/* main/sceMcInit: Sony SDK libmc (memory cards). */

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
    void *serve;                /* 0x24: set once the server is bound */
} sceSifClientData;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u_int attr;
    u_int option;
};

/* a request by descriptor or by port/slot */
typedef struct {
    int fd;                     /* 0x00 */
    int port;                   /* 0x04 */
    int slot;                   /* 0x08 */
    int size;                   /* 0x0C */
    int offset;                 /* 0x10 */
    int origin;                 /* 0x14 */
    u_char *buffer;             /* 0x18 */
    void *param;                /* 0x1C */
    u_char data[16];            /* 0x20 */
} mc_param_ord;

/* a request with a file name */
typedef struct {
    int port;                   /* 0x00 */
    int slot;                   /* 0x04 */
    int flags;                  /* 0x08 */
    int maxent;                 /* 0x0C */
    void *table;                /* 0x10 */
    char name[1024];            /* 0x14 */
} mc_param_fname;

/* what the IOP hands back next to the result: the unaligned ends of a read, or the card information */
typedef struct {
    int size1;                  /* 0x00 */
    int size2;                  /* 0x04 */
    u_char *dest1;              /* 0x08 */
    u_char *dest2;              /* 0x0C */
    u_char buf1[64];            /* 0x10 */
    u_char buf2[64];            /* 0x50 */
    int format;                 /* 0x90 */
    int pad[11];
} mc_param_next;

typedef struct {
    u_char stat[32];
    char name[32];              /* 0x20 */
} sceMcTblGetDir;

extern int CreateSema(struct SemaParam *param);
extern int DeleteSema(int id);
extern int WaitSema(int id);
extern int PollSema(int id);
extern int SignalSema(int id);
extern int iSignalSema(int id);
extern void FlushCache(int mode);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern void sceSifWriteBackDCache(void *addr, int size);
extern int scePrintf(const char *fmt, ...);
extern char *strncpy(char *d, const char *s, size_t n);
extern size_t strlen(const char *s);
extern void *memcpy(void *d, const void *s, size_t n);

extern int mcRunCmdNo;
extern int semaidRegFunc;
extern int semaid_timerfunc;
extern sceSifClientData mcClientID;
extern int *typeAddr, *freeAddr, *formAddr;
extern sceMcTblGetDir buffFileInfo;
extern mc_param_ord sifParamOrd;
extern mc_param_fname sifParamFname;
extern mc_param_next sifParamNext;
extern char currentDir[1024];
extern int retval[16];
extern const char D_0047B9F8[], D_0047BA10[], D_0047BA38[], D_0047BA60[];

#define UNCACHED(p) ((u_int)(p) | 0x20000000)

int sceMcSync(int mode, int *cmd, int *result);
int sceMcOpen(int port, int slot, const char *name, int mode);
void mceSifRpcEndFunc(void *arg);

int sceMcInit(void)
{
    struct SemaParam sp;
    int ret, i;

    if (semaidRegFunc < 0) {
        sp.initCount = 1;
        sp.maxCount = 1;
        sp.option = 0;
        semaidRegFunc = CreateSema(&sp);
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = 0;
        semaid_timerfunc = CreateSema(&sp);
    }
    sceMcSync(0, 0, 0);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
            scePrintf(D_0047B9F8);
            while (1)
                ;
        }
        if (mcClientID.serve != 0)
            break;
        i = 0x100000;
        while (--i != 0)
            ;
    }
    ret = sceSifCallRpc(&mcClientID, 0xfe, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 12, 0, 0);
    SignalSema(semaidRegFunc);
    if (ret < 0) {
        mcClientID.serve = 0;
        return ret - 100;
    }
    if (retval[1] < 0x20a) {
        scePrintf(D_0047BA10);
        mcClientID.serve = 0;
        return -120;
    }
    if (retval[2] < 0x20e) {
        scePrintf(D_0047BA38);
        mcClientID.serve = 0;
        return -121;
    }
    return retval[0];
}

int sceMcEnd(void)
{
    if (semaidRegFunc >= 0) {
        DeleteSema(semaidRegFunc);
        semaidRegFunc = -1;
        DeleteSema(semaid_timerfunc);
    }
    return 1;
}

sceSifClientData *_lmcGetClientPtr(int **ret, int **cmd)
{
    *ret = retval;
    *cmd = &mcRunCmdNo;
    retval[15] = semaidRegFunc;
    return &mcClientID;
}

void mceSifRpcEndFunc(void *arg)
{
    iSignalSema(semaid_timerfunc);
}

int sceMcChangeThreadPriority(int level)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.origin = level;
    ret = sceSifCallRpc(&mcClientID, 0x14, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 0x14;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcGetSlotMax(int port)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.port = port;
    ret = sceSifCallRpc(&mcClientID, 0x15, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret != 0) {
        SignalSema(semaidRegFunc);
        return ret;
    }
    SignalSema(semaidRegFunc);
    return retval[0];
}

int sceMcOpen(int port, int slot, const char *name, int mode)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.port = port;
    sifParamFname.flags = mode;
    sifParamFname.slot = slot;
    sifParamFname.name[1023] = 0;
    ret = sceSifCallRpc(&mcClientID, 2, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 2;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcMkdir(int port, int slot, const char *name)
{
    int ret = sceMcOpen(port, slot, name, 0x40);

    if (ret == 0)
        mcRunCmdNo = 11;
    return ret;
}

int sceMcClose(int fd)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.fd = fd;
    ret = sceSifCallRpc(&mcClientID, 3, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 3;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcSeek(int fd, int offset, int origin)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.origin = origin;
    ret = sceSifCallRpc(&mcClientID, 4, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 4;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

void mceIntrReadFixAlign(void *arg)
{
    mc_param_next *p = (mc_param_next *)UNCACHED(arg);
    u_char *d;
    int i;

    if (p->size1 != 0) {
        d = p->dest1;
        for (i = 0; i < p->size1; i++)
            *d++ = p->buf1[i];
    }
    if (p->size2 != 0) {
        d = p->dest2;
        for (i = 0; i < p->size2; i++)
            *d++ = p->buf2[i];
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcRead(int fd, void *buf, int size)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.fd = fd;
    sifParamOrd.param = &sifParamNext;
    sifParamOrd.buffer = buf;
    sifParamOrd.size = size;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    ret = sceSifCallRpc(&mcClientID, 5, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceIntrReadFixAlign, &sifParamNext);
    if (ret == 0)
        mcRunCmdNo = 5;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcWrite(int fd, const void *buf, int size)
{
    const u_char *b = buf;
    int ret;
    u_int i, n, e;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.fd = fd;
    if (size < 17) {
        sifParamOrd.origin = size;
        sifParamOrd.size = 0;
        sifParamOrd.buffer = 0;
    } else {
        e = (u_int)b - 16;
        n = (((u_int)b - 1) & 0xfffffff0) - e;
        sifParamOrd.size = size - n;
        sifParamOrd.origin = n;
        sifParamOrd.buffer = (u_char *)b + n;
    }
    for (i = 0; i < (u_int)sifParamOrd.origin; i++)
        sifParamOrd.data[i] = b[i];
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 6, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 6;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcSync(int mode, int *cmd, int *result)
{
    int r;

    if (mcRunCmdNo == 0)
        return -1;
    r = 0;
    if (PollSema(semaid_timerfunc) < 0)
        r = 1;
    if (mode == 0 && r) {
        WaitSema(semaid_timerfunc);
        r = 0;
    }
    r = !r;
    if (cmd)
        *cmd = mcRunCmdNo;
    if (r) {
        mcRunCmdNo = 0;
        if (result)
            *result = retval[0];
        SignalSema(semaidRegFunc);
    }
    return r;
}

void mceGetInfoApdx(void *arg)
{
    mc_param_next *p = (mc_param_next *)UNCACHED(arg);

    if (typeAddr)
        *typeAddr = p->size1;
    if (freeAddr)
        *freeAddr = p->size2;
    if (formAddr)
        *formAddr = p->format;
    iSignalSema(semaid_timerfunc);
}

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.param = &sifParamNext;
    if (type)
        sifParamOrd.origin = 1;
    else
        sifParamOrd.origin = 0;
    if (free)
        sifParamOrd.offset = 1;
    else
        sifParamOrd.offset = 0;
    if (format)
        sifParamOrd.size = 1;
    else
        sifParamOrd.size = 0;
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    ret = sceSifCallRpc(&mcClientID, 1, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceGetInfoApdx, &sifParamNext);
    if (ret == 0)
        mcRunCmdNo = 1;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, 0x35, 0, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0)) {
        scePrintf(D_0047BA60);
        return -1;
    }
    return retval[0];
}

int sceMcGetDir(int port, int slot, const char *name, unsigned mode, int maxent, sceMcTblGetDir *table)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = mode;
    sifParamFname.maxent = maxent;
    sifParamFname.table = table;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    if (maxent >= 0)
        sceSifWriteBackDCache(table, maxent * sizeof(*table));
    ret = sceSifCallRpc(&mcClientID, 13, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 13;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

void mceStorePwd(void *arg)
{
    char *dst = arg;
    int n;

    if (dst) {
        if (strlen((char *)UNCACHED(currentDir)) < 1024)
            n = strlen((char *)UNCACHED(currentDir));
        else
            n = 1023;
        memcpy(dst, (char *)UNCACHED(currentDir), n);
        dst[n] = 0;
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcChdir(int port, int slot, const char *name, char *pwd)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.table = currentDir;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    sceSifWriteBackDCache(currentDir, sizeof(currentDir));
    ret = sceSifCallRpc(&mcClientID, 12, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceStorePwd, pwd);
    if (ret == 0)
        mcRunCmdNo = 12;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcFormat(int port, int slot)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, 16, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 16;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcDelete(int port, int slot, const char *name)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.name[1023] = 0;
    sifParamFname.flags = 0;
    ret = sceSifCallRpc(&mcClientID, 15, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 15;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcFlush(int fd)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.fd = fd;
    ret = sceSifCallRpc(&mcClientID, 10, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 10;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcSetFileInfo(int port, int slot, const char *name, const sceMcTblGetDir *info, unsigned valid)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    valid &= 7;
    sifParamFname.flags = valid;
    memcpy(&buffFileInfo, info, sizeof(buffFileInfo));
    sifParamFname.table = &buffFileInfo;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 14;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcRename(int port, int slot, const char *name, const char *newname)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0 || newname == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = 0x10;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    strncpy(buffFileInfo.name, newname, 32);
    buffFileInfo.name[31] = 0;
    sifParamFname.table = &buffFileInfo;
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 19;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcUnformat(int port, int slot)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, 17, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 17;
    else
        SignalSema(semaidRegFunc);
    return ret;
}

int sceMcGetEntSpace(int port, int slot, const char *name)
{
    int ret;

    if (mcClientID.serve == 0)
        return -100;
    if (PollSema(semaidRegFunc) < 0)
        return -200;
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    ret = sceSifCallRpc(&mcClientID, 18, 1, &sifParamFname, sizeof(sifParamFname), retval, 4, mceSifRpcEndFunc, 0);
    if (ret == 0)
        mcRunCmdNo = 18;
    else
        SignalSema(semaidRegFunc);
    return ret;
}
