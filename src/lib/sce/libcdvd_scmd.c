/* main/sceCdGetError .. main/sceCdStInit: Sony SDK libcdvd, the short "S" commands and streaming. */

typedef unsigned int u_int;
typedef unsigned char u_char;

typedef struct {
    int rpcd[4];
    u_int command;
    void *buff;
    void *gp;
    void *func;
    void *para;
    void *serve;
} sceSifClientData;

typedef struct {
    u_char stat;
    u_char second;
    u_char minute;
    u_char hour;
    u_char pad;
    u_char day;
    u_char month;
    u_char year;
} sceCdCLOCK;

typedef struct {
    u_char trycount;
    u_char spindlctrl;
    u_char datapattern;
    u_char pad;
} sceCdRMode;

/* the streaming request */
typedef struct {
    u_int lbn;                  /* 0x00 */
    u_int sectors;              /* 0x04 */
    void *buf;                  /* 0x08 */
    u_int cmd;                  /* 0x0C */
    sceCdRMode mode;            /* 0x10 */
} cd_stream_param;

extern int SignalSema(int id);
extern int DelayThread(int usec);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern void sceSifWriteBackDCache(void *addr, int size);
extern int scePrintf(const char *fmt, ...);
extern int _sceCd_scmd_prechk(int cmd);
extern int _sceCd_ncmd_prechk(int cmd);

extern int SCE_CD_debug;
extern int _sceCd_scmd_semid, _sceCd_ncmd_semid;
extern sceSifClientData _sceCd_cd_scmd, _sceCd_cd_ncmd;
extern u_int _sceCd_scmdsdata[2];
extern u_int _sceCd_scmdrdata[4];
extern cd_stream_param _sceCd_ncmdsdata;
extern u_int _sceCd_ncmdrdata[1];
extern int rpc_mmode, incnt_mmode, outcnt_mmode;
extern int stm_status;
extern sceCdRMode dum_mode;
extern const char D_0047BC88[], D_0047BCA8[], D_0047BCC8[], D_0047BCF8[], D_0047BD40[], D_0047BD60[], D_0047BD78[],
    D_0047BD90[], D_0047BDA8[], D_0047BDC0[], D_0047BDD8[];

#define UNCACHED(p) ((u_int *)((u_int)(p) | 0x20000000))

u_int sceCdStream(u_int lbn, u_int sectors, void *buf, u_int cmd, sceCdRMode *mode);

int sceCdGetError(void)
{
    int ret;

    if (_sceCd_scmd_prechk(3) == 0)
        return -1;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 4, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    ret = UNCACHED(_sceCd_scmdrdata)[0];
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int _sceCdSetTimeout(int param, int timeout)
{
    u_int *sdata = _sceCd_scmdsdata;
    int ret;

    if (_sceCd_scmd_prechk(0x25) == 0)
        return 0;
    sdata[0] = param;
    sdata[1] = timeout;
    sceSifWriteBackDCache(sdata, 8);
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x25, 0, sdata, 8, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    ret = UNCACHED(_sceCd_scmdrdata)[0];
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdReadDvdDualInfo(int *on_dual, u_int *layer1_start)
{
    int ret;

    if (_sceCd_scmd_prechk(0x27) == 0)
        return 0;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x27, 0, 0, 0, _sceCd_scmdrdata, 12, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    *on_dual = *UNCACHED(&_sceCd_scmdrdata[1]);
    *layer1_start = *UNCACHED(&_sceCd_scmdrdata[2]);
    ret = *UNCACHED(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdPowerOff(int *stat)
{
    int ret;

    if (_sceCd_scmd_prechk(0x21) == 0)
        return 0;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 0x21, 0, 0, 0, _sceCd_scmdrdata, 8, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    *stat = *UNCACHED(&_sceCd_scmdrdata[1]);
    ret = *UNCACHED(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdMmode(int media)
{
    u_int *sdata = _sceCd_scmdsdata;
    int ret;

    if (_sceCd_scmd_prechk(0x22) == 0)
        return 0;
    sdata[0] = media;
    sceSifWriteBackDCache(sdata, 4);
    if (sceSifCallRpc(&_sceCd_cd_scmd, rpc_mmode, 0, sdata, outcnt_mmode, _sceCd_scmdrdata,
                      incnt_mmode, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    ret = UNCACHED(_sceCd_scmdrdata)[0];
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdReadClock(sceCdCLOCK *rtc)
{
    int ret;

    if (_sceCd_scmd_prechk(15) == 0)
        return 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BC88);
    if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, _sceCd_scmdrdata, 16, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    *rtc = *(sceCdCLOCK *)UNCACHED(&_sceCd_scmdrdata[1]);
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BCA8);
    ret = *UNCACHED(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

int sceCdStInit(u_int bufmax, u_int bankmax, u_int iop_bufaddr)
{
    stm_status = 0;
    return sceCdStream(bufmax, bankmax, (void *)iop_bufaddr, 5, &dum_mode);
}

int sceCdStStart(u_int lbn, sceCdRMode *mode)
{
    stm_status = 1;
    return sceCdStream(lbn, 0, 0, 1, mode);
}

int sceCdStSeekF(u_int lbn)
{
    return sceCdStream(lbn, 0, 0, 9, &dum_mode);
}

int sceCdStSeek(u_int lbn)
{
    return sceCdStream(lbn, 0, 0, 4, &dum_mode);
}

int sceCdStStop(void)
{
    stm_status = 0;
    return sceCdStream(0, 0, 0, 3, &dum_mode);
}

int sceCdStRead(u_int size, u_int *buf, u_int mode, u_int *err)
{
    u_int r, rsize, cnt, err_keep, e;

    if (SCE_CD_debug > 0)
        scePrintf(D_0047BCC8, size);
    if (stm_status == 0)
        return 0;
    err_keep = 0;
    cnt = 0;
    sceSifWriteBackDCache(buf, size << 11);
    if (mode != 0) {
        do {
            r = sceCdStream(0, size - cnt, (u_char *)buf + (cnt << 11), 2, &dum_mode);
            rsize = r & 0xffff;
            e = r >> 16;
            cnt += rsize;
            if (e != 0) {
                err_keep = e;
                if (SCE_CD_debug > 0)
                    scePrintf(D_0047BCF8, cnt, rsize, size, e);
            } else if (rsize == 0) {
                DelayThread(600);
            }
        } while (cnt != size && (e == 0 || rsize != 0));
        if (SCE_CD_debug > 0)
            scePrintf(D_0047BD40);
        *err = err_keep;
    } else {
        r = sceCdStream(0, size, buf, 2, &dum_mode);
        e = r >> 16;
        cnt = r & 0xffff;
        *err = e;
    }
    return cnt;
}

int sceCdStPause(void)
{
    stm_status = 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BD60);
    return sceCdStream(0, 0, 0, 7, &dum_mode);
}

int sceCdStResume(void)
{
    stm_status = 1;
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BD78);
    return sceCdStream(0, 0, 0, 8, &dum_mode);
}

int sceCdStStat(void)
{
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BD90);
    return sceCdStream(0, 0, 0, 6, &dum_mode);
}

u_int sceCdStream(u_int lbn, u_int sectors, void *buf, u_int cmd, sceCdRMode *mode)
{
    cd_stream_param *p = &_sceCd_ncmdsdata;
    u_int ret;

    if (_sceCd_ncmd_prechk(15) == 0)
        return 0;
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BDA8);
    p->lbn = lbn;
    p->sectors = sectors;
    p->buf = buf;
    p->cmd = cmd;
    if (mode) {
        p->mode.trycount = mode->trycount;
        p->mode.spindlctrl = mode->spindlctrl;
        p->mode.datapattern = mode->datapattern;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BDC0);
    sceSifWriteBackDCache(p, 0x14);
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 9, 0, p, 0x14, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0)
        scePrintf(D_0047BDD8);
    ret = UNCACHED(_sceCd_ncmdrdata)[0];
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}
