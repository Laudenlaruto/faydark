/* main/sceFsIobSemaMK: Sony SDK (libfs), the IOP file system RPC client. */

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
} Sema;

typedef struct {
    int fd;                 /* descriptor on the IOP side */
    int flags;              /* 0 when the entry is free */
    int pad8[2];
} Iob;

/* Request packets: each starts with the reply semaphore, result buffer and its size. */
typedef struct { int sid; void *result; int size; } FsHeader;
typedef struct { FsHeader h; int fd; int index; } CloseData;
typedef struct { FsHeader h; char from[1024]; char to[1024]; } NamePairData;
typedef struct { FsHeader h; int size; void *buf; char name[1024]; } ReadlinkData;
typedef struct { FsHeader h; char name[1024]; char dev[1024]; char arg[1024]; int flag; int arglen; } MountData;
typedef struct { FsHeader h; char name[1024]; char arg[1024]; int cmd; unsigned int arglen; void *buf; unsigned int buflen; } DevctlData;
typedef struct { int word[16]; } FsStat;
typedef struct { FsHeader h; void *buf; unsigned char name[1024]; } GetstatData;
typedef struct { FsHeader h; int cbit; FsStat stat; unsigned char name[1024]; } ChstatData;
typedef struct { FsHeader h; int fd; void *buf; } DreadData;
typedef struct { FsHeader h; int drv; } AddDrvData;
typedef struct { FsHeader h; int mode; char name[1024]; } MkdirData;
typedef struct { FsHeader h; char name[1024]; } PathData;
typedef struct { FsHeader h; int fd; int mode; char name[1024]; } SyncData;
typedef struct { FsHeader h; char dev[1024]; char blockdev[1024]; char arg[1024]; int arglen; } FormatData;
typedef struct { FsHeader h; int fd; int cmd; char arg[1024]; void *buf; int buflen; int arglen; } Ioctl2Data;
typedef struct { FsHeader h; int flags; int mode; char name[1024]; int index; } OpenData;

typedef char *va_list;
#define va_start(ap, last) \
    ((ap) = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : 8 - __builtin_args_info(2)) * 8)
#define va_arg(ap, type) (*(type *)(((ap) += 8) - 8))

/* Copies a path into a packet, truncating it at 1023 characters; i ends at its length. */

extern int _fs_semid[];     /* a static in the original (not gp-relative in retail) */
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
extern int _fs_init;
extern Iob _iob[32];
extern int _rcv_data_rpc[];
extern char _cd[];
extern char _fsversion[];
extern char D_0044494C[];
extern char *_fswildcard;
extern int _send_data[];

#define UNCACHED(p) ((int *)((unsigned int)(p) | 0x20000000))

extern int CreateSema(Sema *sema);
extern int DeleteSema(int semid);
extern int SignalSema(int semid);
extern int WaitSema(int semid);
extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                         void *end_func, void *end_para);
extern int sceFsInit(void);
extern int memcmp(const void *a, const void *b, int n);
extern void *memset(void *p, int c, int n);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void sceSifWriteBackDCache(void *p, int n);
void _sceFsSigSema(void);

extern int _sceCallCode(const char *name, int code);

void _sceFsIobSemaMK(void)
{
    Sema sema;

    if (_fs_iob_semid == -1) {
        sema.init_count = 1;
        sema.max_count = 1;
        sema.option = 0;
        _fs_iob_semid = CreateSema(&sema);
        _fs_fsq_semid = CreateSema(&sema);
    }
}

Iob *new_iob(void)
{
    Iob *iob;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    for (iob = _iob; iob < &_iob[32]; iob++) {
        if (iob->flags == 0) {
            iob->flags = 0x10000000;
            SignalSema(_fs_iob_semid);
            return iob;
        }
    }
    SignalSema(_fs_iob_semid);
    return 0;
}

Iob *get_iob(unsigned int fd)
{
    Iob *iob;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    if (fd >= 32) {
        SignalSema(_fs_iob_semid);
        return 0;
    }
    iob = &_iob[fd];
    SignalSema(_fs_iob_semid);
    return iob;
}

typedef struct { FsHeader h; int size; char data[1072]; } FsReceive;
typedef struct { int size1; int size2; unsigned char *dst1; unsigned char *dst2; unsigned char data1[64]; unsigned char data2[64]; } ReadIntr;
extern FsReceive _rcv_data_cmd[2];
extern int ee_retbuf_sel;
extern int _fs_rcv_bufdbl;
extern volatile int _sceFs_q[32];   /* semaphores of the requests under way, cleared by the receive interrupt */
extern int iSignalSema(int semid);

/* Interrupt handler of the replies: copies the data the IOP sent and wakes the caller. */
void _sceFs_Rcv_Intr(int *pkt)
{
    int sid;
    int code;
    void *result;
    int size;
    void *addr;
    unsigned int len;
    unsigned char *p;
    unsigned char *body;
    int i;

    ee_retbuf_sel = _fs_rcv_bufdbl ? pkt[3] : 0;
    p = (unsigned char *)UNCACHED(&_rcv_data_cmd[ee_retbuf_sel]);
    memcpy(&sid, p, 4);
    memcpy(&code, p + 4, 4);
    memcpy(&result, p + 8, 4);
    memcpy(&size, p + 12, 4);
    if (sid >= 0)
        memcpy(result, p + 16, size);
    switch (code) {
    case 2: {
        ReadIntr *r = (ReadIntr *)(p + 20);
        unsigned char *d;
        unsigned char *dst;

        if (r->size1 > 0) {
            dst = r->dst1;
            d = (unsigned char *)UNCACHED(dst);
            for (i = 0; i < r->size1; i++)
                dst[i] = d[i] = r->data1[i];
        }
        if (r->size2 > 0) {
            dst = r->dst2;
            d = (unsigned char *)UNCACHED(dst);
            for (i = 0; i < r->size2; i++)
                dst[i] = d[i] = r->data2[i];
        }
        break;
    }
    case 11:
        if (*(int *)result > 0) {
            memcpy(&addr, p + 20, 4);
            memcpy(addr, p + 24, 324);
        }
        break;
    case 12:
        memcpy(&addr, p + 20, 4);
        memcpy(addr, p + 24, 64);
        break;
    case 23:
    case 25:
    case 26:
        memcpy(&addr, p + 20, 4);
        memcpy(&len, p + 24, 4);
        if (len > 1024)
            len = 1024;
        memcpy(addr, p + 28, len);
        break;
    }
    if (sid < 0) {
        sid = -sid;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == sid) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(sid);
    }
}

void _sceFsSemInit(void)
{
    Sema sema;

    if (_fs_semid[0] == -1) {
        sema.init_count = 1;
        sema.max_count = 1;
        sema.option = 0;
        _fs_semid[0] = CreateSema(&sema);
    }
}

int _sceFsWaitS(int code)
{
    _sceFsSemInit();
    WaitSema(_fs_semid[0]);
    return 0;
}

/* void: ee-gcc 2.9 turns a final void call into a bare `j` (it keeps the frame when the value is returned) */
void _sceFsSigSema(void) { SignalSema(_fs_semid[0]); }

typedef struct { void (*func)(void *); void *arg; } PoffData;
extern PoffData _sif_FsPoff_Data;
extern void *sceCbPoff_Gp;
extern int DIntr(void);
extern int EIntr(void);

/* The global pointer goes to and comes from memory directly: C has no word for the register. */
#define StoreGp(var) asm volatile("sw $28,%0" : "=m"(var))
#define SwapGp(old, var) asm volatile("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(var))
#define RestoreGp(old) asm volatile("move $28,%0" : : "r"(old))

void (*scePowerOffHandler(void (*func)(void *), void *arg))(void *)
{
    PoffData *poff = &_sif_FsPoff_Data;
    void (*old)(void *);
    int on;

    _sceFsWaitS(0x1B);
    if (!_fs_init)
        sceFsInit();
    on = DIntr();
    old = poff->func;
    poff->arg = arg;
    poff->func = func;
    StoreGp(sceCbPoff_Gp);
    if (on)
        EIntr();
    _sceFsSigSema();
    return old;
}

/* Interrupt handler of the power button. */
void _sceFs_Poff_Intr(void *pkt, void *data)
{
    PoffData *poff = data;
    void *gp;

    if (poff->func) {
        SwapGp(gp, sceCbPoff_Gp);
        poff->func(poff->arg);
        RestoreGp(gp);
    }
    asm volatile("sync");
    asm volatile("ei");
}

typedef struct { int pad[9]; void *serve; } FsClient;
extern int sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *cd, unsigned int id, int mode);
extern void sceSifAddCmdHandler(unsigned int id, void *handler, void *data);
extern int _sif_FsRcv_Data[];

int sceFsInit(void)
{
    static void *rcv_adr[2];
    int kind;
    PoffData *poff = &_sif_FsPoff_Data;
    int oi;
    int i;
    Iob *iob;

    sceSifInitRpc(0);
    poff->func = 0;
    poff->arg = 0;
    oi = DIntr();
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, _sif_FsRcv_Data);
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, poff);
    if (oi)
        EIntr();
    while (1) {
        if (sceSifBindRpc(_cd, 0x80000001, 0) < 0)
            return -1;
        if (((FsClient *)_cd)->serve)
            break;
        i = 0x100000;
        while (i--)
            ;
    }
    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    for (iob = _iob; iob < &_iob[32]; iob++)
        iob->flags = 0;
    SignalSema(_fs_iob_semid);
    rcv_adr[0] = &_rcv_data_cmd[0];
    rcv_adr[1] = &_rcv_data_cmd[1];
    if (sceSifCallRpc(_cd, 0xFF, 0, rcv_adr, 8, _rcv_data_rpc, 8, 0, 0) < 0)
        return -0x10001;
    memcpy(_fsversion, (void *)((unsigned int)_rcv_data_rpc | 0x20000000), 4);
    memcpy(&kind, (void *)((unsigned int)&_rcv_data_rpc[1] | 0x20000000), 4);
    _fs_rcv_bufdbl = kind == 2;
    _fs_init = 1;
    return 0;
}

typedef struct { FsHeader h; int fd; int offset; int whence; int index; } LseekData;
typedef struct { FsHeader h; int fd; void *buf; int size; int pad18; int index; } ReadData;
typedef struct { FsHeader h; int fd; const void *buf; int size; int alignsize; unsigned char aligndata[16]; int index; } WriteData;
typedef struct { FsHeader h; int fd; int cmd; char arg[1024]; int pad414; int pad418; int arglen; } IoctlData;

int sceLseek(int fd, int offset, int whence)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int flags;
    int sid;
    int ret;
    int i;
    LseekData *sd = (LseekData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(4);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    flags = iob->flags;
    sd->fd = iob->fd;
    sd->offset = offset;
    sd->whence = whence;
    sd->index = iob - _iob;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    _send_data[0] = sid;
    if (flags & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = sd->h.sid;
                sd->h.sid = -sd->h.sid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if (sceSifCallRpc(_cd, 4, 0, _send_data, 0x1C, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceRead(int fd, void *buf, int size)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int flags;
    int sid;
    int ret;
    int i;
    ReadData *sd = (ReadData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(2);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    flags = iob->flags;
    sd->fd = iob->fd;
    sd->buf = buf;
    sd->size = size;
    sd->index = iob - _iob;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    _send_data[0] = sid;
    if (flags & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = sd->h.sid;
                sd->h.sid = -sd->h.sid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if (!(flags & 0x20000000))
        sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(sd, 0x20);
    if (sceSifCallRpc(_cd, 2, 0, _send_data, 0x20, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceWrite(int fd, const void *buf, int size)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int flags;
    int sid;
    int ret;
    int i;
    int align;
    int n;
    WriteData *sd = (WriteData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(3);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    flags = iob->flags;
    sd->fd = iob->fd;
    sd->size = size;
    sd->buf = buf;
    sd->index = iob - _iob;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    _send_data[0] = sid;
    if (flags & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = sd->h.sid;
                sd->h.sid = -sd->h.sid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if (((unsigned int)buf & 0xF) == 0)
        align = 0;
    else
        align = (((unsigned int)buf >> 4 << 4) + 16) - (unsigned int)buf;
    if (size < align)
        align = size;
    if (!(flags & 0x20000000))
        sceSifWriteBackDCache((void *)buf, size);
    buf = (const void *)((unsigned int)buf | 0x20000000);
    sd->alignsize = align;
    for (n = 0; n < align; n++)
        sd->aligndata[n] = ((unsigned char *)buf)[n];
    if (sceSifCallRpc(_cd, 3, 0, _send_data, 0x30, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

/* Retail sets a saved register to 1 before the first call and compares cmd with it; a flag that is
   1 and tested around the switch gives exactly that, but nothing in the code shows the test: it is a guess.
   Accepted by the owner on 2026-12-30. */
int sceIoctl(int fd, int cmd, void *arg)
{
    static int *ip0;
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int sid;
    int ret;
    int i;
    IoctlData *sd = (IoctlData *)_send_data;
    int one = 1;

    iob = get_iob(fd);
    _sceFsWaitS(5);
    ip0 = arg;
    if (!_fs_init)
        sceFsInit();
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    sd->pad414 = 0;
    sd->pad418 = 0;
    if (one)
    switch (cmd) {
    case 1:
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++)
            if (_sceFs_q[i] != -1)
                break;
        if (i == 32)
            *ip0 = 0;
        else
            *ip0 = 1;
        SignalSema(_fs_fsq_semid);
        _sceFsSigSema();
        return 0;
    case 2:
        *(int *)arg = *UNCACHED(_rcv_data_cmd[ee_retbuf_sel].data);
        _sceFsSigSema();
        return 0;
    case 3:
        *(long *)arg = *(long *)UNCACHED(_rcv_data_cmd[ee_retbuf_sel].data);
        _sceFsSigSema();
        return 0;
    }
    sd->fd = iob->fd;
    sd->cmd = cmd;
    if (!arg) {
        sd->arglen = 0;
    } else {
        sd->arglen = 1024;
        memcpy(sd->arg, arg, 1024);
    }
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.sid = sid;
    sd->h.result = &result;
    sd->h.size = 4;
    sceSifWriteBackDCache(_send_data, 0x420);
    if (sceSifCallRpc(_cd, 5, 0, _send_data, 0x420, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceClose(int fd)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int sid;
    int ret;
    int value;
    CloseData *sd = (CloseData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(1);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    sd->fd = iob->fd;
    sema.max_count = 1;
    sd->index = iob - _iob;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    _send_data[0] = sid;
    sd->h.result = &result;
    sd->h.size = 4;
    if (sceSifCallRpc(_cd, 1, 0, sd, 0x14, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    iob->flags = 0;
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    value = 0;          /* only errors are passed on */
    if (result < 0)
        value = result;
    return value;
}

int _fs_version(void)
{
    int ret = 0;

    const char *lib = D_0044494C;
    char *iop = _fsversion;

    if (memcmp(iop, lib, 4) && memcmp(iop, _fswildcard, 4))
        ret = memcmp(lib, _fswildcard, 4) != 0;
    return ret;
}

int sceFsReset(void)
{
    _fs_init = 0;
    memset(_fsversion, 0, 4);
    return 0;
}

int sceOpen(const char *name, int flags, ...)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    va_list ap;
    Iob *iob;
    int sid;
    int ret;
    int i;
    int mode;
    int index;
    OpenData *sd = (OpenData *)_send_data;

    va_start(ap, flags);
    _sceFsWaitS(0);
    if (!_fs_init)
        sceFsInit();
    if (_fs_version()) {
        _sceFsSigSema();
        return 0xFFFEFFFC;
    }
    iob = new_iob();
    if (!iob) {
        _sceFsSigSema();
        return -19;
    }
    mode = va_arg(ap, int);
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    index = iob - _iob;
    sd->flags = flags & 0x7FFFFFFF;
    sd->mode = mode;
    sd->index = index;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 0, 0, _send_data, 0x418, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        iob->flags = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    ret = index;
    WaitSema(_fs_iob_semid);
    iob->fd = result;
    iob->flags |= flags;
    SignalSema(_fs_iob_semid);
    return ret;
}

int sceIoctl2(int fd, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int sid;
    int ret;
    Ioctl2Data *sd = (Ioctl2Data *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (!_fs_init)
        sceFsInit();
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -22;
    }
    if (!arg)
        sd->arglen = 0;
    else
        memcpy(sd->arg, arg, arglen);
    sd->fd = iob->fd;
    sd->cmd = cmd;
    sd->arglen = arglen;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->buflen = buflen;
    sd->h.result = &result;
    sd->h.size = 4;
    sd->buf = buf;
    sd->h.sid = sid;
    sceSifWriteBackDCache(_send_data, 0x420);
    if (sceSifCallRpc(_cd, 0x1A, 0, _send_data, 0x420, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int _sceCallCode(const char *name, int code)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    PathData *sd = (PathData *)_send_data;

    _sceFsWaitS(code);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.sid = sid;
    sd->h.size = 4;
    if (sceSifCallRpc(_cd, code, 0, _send_data, i + 0xD, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceMkdir(const char *name, int mode)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    MkdirData *sd = (MkdirData *)_send_data;

    _sceFsWaitS(7);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    sd->mode = mode;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.size = 4;
    sd->h.result = &result;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 7, 0, _send_data, i + 0x11, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceFormat(const char *dev, const char *blockdev, const void *arg, int arglen)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    FormatData *sd = (FormatData *)_send_data;

    _sceFsWaitS(0xE);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->dev[i] = dev[i]) == '\0')
            break;
    if (i == 1024) {
        sd->dev[1023] = '\0';
        i = 1023;
    }
    if (!blockdev)
        sd->blockdev[0] = '\0';
    else {
        for (i = 0; i < 1024; i++)
            if ((sd->blockdev[i] = blockdev[i]) == '\0')
                break;
        if (i == 1024) {
            sd->blockdev[1023] = '\0';
            i = 1023;
        }
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++)
        sd->arg[i] = ((const char *)arg)[i];
    sd->arglen = arglen;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.size = 4;
    sd->h.result = &result;
    sd->h.sid = sid;
    sceSifWriteBackDCache(_send_data, 0xC10);
    if (sceSifCallRpc(_cd, 0xE, 0, _send_data, 0xC10, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceAddDrv(int drv)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    AddDrvData *sd = (AddDrvData *)_send_data;

    _sceFsWaitS(0xF);
    if (!_fs_init)
        sceFsInit();
    sd->drv = drv;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    _send_data[0] = sid;
    sd->h.size = 4;
    if (sceSifCallRpc(_cd, 0xF, 0, _send_data, 0x10, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -1;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -1;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceDopen(const char *name)
{
    Iob *iob;
    int fd;

    _sceFsWaitS(9);
    if (!_fs_init)
        sceFsInit();
    _sceFsSigSema();
    iob = new_iob();
    if (!iob)
        return -19;
    fd = _sceCallCode(name, 9);
    if (fd < 0) {
        WaitSema(_fs_iob_semid);
        iob->flags = 0;
        SignalSema(_fs_iob_semid);
        return fd;
    }
    WaitSema(_fs_iob_semid);
    iob->fd = fd;
    fd = iob - _iob;
    SignalSema(_fs_iob_semid);
    return fd;
}

int sceDclose(int fd)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int sid;
    int ret;
    int value;
    CloseData *sd = (CloseData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(0xA);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    sd->fd = iob->fd;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    _send_data[0] = sid;
    sd->h.size = 4;
    if (sceSifCallRpc(_cd, 0xA, 0, _send_data, 0x14, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    iob->flags = 0;
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    value = 0;          /* only errors are passed on */
    if (result < 0)
        value = result;
    return value;
}

int sceDread(int fd, void *buf)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    Iob *iob;
    int sid;
    int ret;
    DreadData *sd = (DreadData *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(0xB);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    sd->fd = iob->fd;
    sd->buf = buf;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    _send_data[0] = sid;
    sd->h.result = &result;
    sd->h.size = 4;
    if (sceSifCallRpc(_cd, 0xB, 0, sd, 0x20, _rcv_data_rpc, 4, 0, 0) < 0) {
        WaitSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceSync(const char *name, int mode)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    SyncData *sd = (SyncData *)_send_data;

    _sceFsWaitS(0x13);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    sd->mode = mode;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 0x13, 0, _send_data, 0x414, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceRename(const char *oldname, const char *newname)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    NamePairData *sd = (NamePairData *)_send_data;

    _sceFsWaitS(0x11);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->from[i] = oldname[i]) == '\0')
            break;
    if (i == 1024) {
        sd->from[1023] = '\0';
        i = 1023;
    }
    for (i = 0; i < 1024; i++)
        if ((sd->to[i] = newname[i]) == '\0')
            break;
    if (i == 1024) {
        sd->to[1023] = '\0';
        i = 1023;
    }
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.sid = sid;
    sd->h.size = 4;
    sceSifWriteBackDCache(_send_data, 0x80C);
    if (sceSifCallRpc(_cd, 0x11, 0, _send_data, 0x80C, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceSymlink(const char *existing, const char *link)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    NamePairData *sd = (NamePairData *)_send_data;

    _sceFsWaitS(0x11);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->from[i] = existing[i]) == '\0')
            break;
    if (i == 1024) {
        sd->from[1023] = '\0';
        i = 1023;
    }
    for (i = 0; i < 1024; i++)
        if ((sd->to[i] = link[i]) == '\0')
            break;
    if (i == 1024) {
        sd->to[1023] = '\0';
        i = 1023;
    }
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 0x18, 0, _send_data, 0x80C, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceReadlink(const char *path, char *buf, unsigned int size)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    ReadlinkData *sd = (ReadlinkData *)_send_data;

    _sceFsWaitS(0x11);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = path[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    if (size >= 0x400)
        size = 0x3FF;
    sd->buf = buf;
    sd->size = size;
    sceSifWriteBackDCache(buf, size);
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 0x19, 0, _send_data, 0x80C, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceMount(const char *name, const char *devname, int flag, const void *arg, int arglen)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    MountData *sd = (MountData *)_send_data;

    _sceFsWaitS(0x14);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    for (i = 0; i < 1024; i++)
        if ((sd->dev[i] = devname[i]) == '\0')
            break;
    if (i == 1024) {
        sd->dev[1023] = '\0';
        i = 1023;
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++)
        sd->arg[i] = ((const char *)arg)[i];
    sd->arglen = arglen;
    sd->flag = flag;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.sid = sid;
    sd->h.size = 4;
    sceSifWriteBackDCache(_send_data, 0xC14);
    if (sceSifCallRpc(_cd, 0x14, 0, _send_data, 0xC14, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceDevctl(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf, unsigned int buflen)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    DevctlData *sd = (DevctlData *)_send_data;

    _sceFsWaitS(0x17);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -22;
    }
    for (i = 0; i < arglen; i++)
        sd->arg[i] = ((const char *)arg)[i];
    sd->arglen = arglen;
    sd->cmd = cmd;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    sd->buf = buf;
    sd->buflen = buflen;
    sceSifWriteBackDCache(_send_data, 0x81C);
    if (sceSifCallRpc(_cd, 0x17, 0, _send_data, 0x81C, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceGetstat(const char *name, void *buf)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    GetstatData *sd = (GetstatData *)_send_data;

    _sceFsWaitS(0xC);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    sd->buf = buf;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 4;
    sd->h.sid = sid;
    if (sceSifCallRpc(_cd, 0xC, 0, _send_data, i + 0x11, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceChstat(const char *name, const FsStat *stat, int cbit)
{
    Sema sema;
    int result __attribute__((aligned(16)));
    int sid;
    int ret;
    int i;
    ChstatData *sd = (ChstatData *)_send_data;

    _sceFsWaitS(0xD);
    if (!_fs_init)
        sceFsInit();
    for (i = 0; i < 1024; i++)
        if ((sd->name[i] = name[i]) == '\0')
            break;
    if (i == 1024) {
        sd->name[1023] = '\0';
        i = 1023;
    }
    sd->stat = *stat;
    sd->cbit = cbit;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.sid = sid;
    sd->h.size = 4;
    sceSifWriteBackDCache(_send_data, 0x450);
    if (sceSifCallRpc(_cd, 0xD, 0, _send_data, i + 0x51, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}

int sceRemove(const char *name) { return _sceCallCode(name, 6); }

int sceRmdir(const char *name) { return _sceCallCode(name, 8); }

int sceDelDrv(const char *name) { return _sceCallCode(name, 0x10); }

int sceChdir(const char *name) { return _sceCallCode(name, 0x12); }

typedef struct { FsHeader h; int fd; long offset; int whence; int index; } Lseek64Data;

long sceLseek64(int fd, long offset, int whence)
{
    Sema sema;
    long result __attribute__((aligned(16)));
    Iob *iob;
    int flags;
    int sid;
    int ret;
    int i;
    Lseek64Data *sd = (Lseek64Data *)_send_data;

    iob = get_iob(fd);
    _sceFsWaitS(0x16);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!iob || !iob->flags) {
        _sceFsSigSema();
        return -9;
    }
    flags = iob->flags;
    sd->fd = iob->fd;
    sd->offset = offset;
    sd->whence = whence;
    sd->index = iob - _iob;
    sema.max_count = 1;
    sema.init_count = 0;
    sema.option = 0;
    sid = CreateSema(&sema);
    sd->h.result = &result;
    sd->h.size = 8;
    _send_data[0] = sid;
    if (flags & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = sd->h.sid;
                sd->h.sid = -sd->h.sid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if (sceSifCallRpc(_cd, 0x16, 0, _send_data, 0x20, _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sid);
        _sceFsSigSema();
        return -11;
    }
    ret = *UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!ret) {
        DeleteSema(sid);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}
