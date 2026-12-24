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

extern int _fs_semid[];     /* a static in the original (not gp-relative in retail) */
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
extern int _fs_init;
extern Iob _iob[32];
extern int _rcv_data_rpc[];
extern char _cd[];
extern int _send_data[];

#define UNCACHED(p) ((int *)((unsigned int)(p) | 0x20000000))

extern int CreateSema(Sema *sema);
extern int DeleteSema(int semid);
extern int SignalSema(int semid);
extern int WaitSema(int semid);
extern int sceSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv, int rsize,
                         void *end_func, void *end_para);
extern int sceFsInit(void);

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

int sceRemove(const char *name) { return _sceCallCode(name, 6); }

int sceRmdir(const char *name) { return _sceCallCode(name, 8); }

int sceDelDrv(const char *name) { return _sceCallCode(name, 0x10); }

int sceChdir(const char *name) { return _sceCallCode(name, 0x12); }
