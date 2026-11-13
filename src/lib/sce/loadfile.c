/* main/lf_bind: Sony SDK libkernl, loading modules and programs through the IOP (loadfile.c). */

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
    u_int epc;
    u_int gp;
    u_int sp;
    u_int dummy;
} sceExecData;

/* the 512-byte request/answer buffer, seen three ways */
typedef union {
    struct {                    /* module from a file: sceSifLoadModule, sceSifSearchModuleByName, sceSifLoadElfPart */
        int arg_len;            /* 0x000 */
        int pad;
        char name[252];         /* 0x008 */
        char args[252];         /* 0x104 */
    } f;
    struct {                    /* module from memory or by id: sceSifLoadModuleBuffer, sceSifStopModule... */
        u_int id;               /* 0x000 */
        int arg_len;            /* 0x004 */
        char pad[252];
        char args[252];         /* 0x104 */
    } b;
    struct {                    /* sceSifGetIopAddr, sceSifSetIopAddr */
        u_int addr;
        int type;
        u_int val;
    } a;
    struct {                    /* answers */
        int id;
        int res;
    } r;
} lf_data;

extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern int memcmp(const void *a, const void *b, size_t n);
extern void *memcpy(void *d, const void *s, size_t n);
extern void *memset(void *d, int c, size_t n);
extern char *strncpy(char *d, const char *s, size_t n);

extern int _bind_check;
extern char *_lfwildcard;
extern char D_0044494C[4];              /* the version this library was built for */
extern char D_0047B8E8[];               /* "all" */
extern lf_data _senddata;
extern sceSifClientData cd_008E2080;
extern char _lfversion[4];
#define cd cd_008E2080

#define SCE_LF_EBIND (-0x10000)
#define SCE_LF_ECALL 0xfffeffff
#define SCE_LF_ETYPE 0xfffefffe
#define SCE_LF_ELOAD 0xfffefffd
#define SCE_LF_EVERSION 0xfffefffc

int _lf_bind(void)
{
    int i;

    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&cd, 0x80000006, 0) < 0)
                return -1;
            if (cd.serve != 0) {
                _bind_check = 0;
                if (sceSifCallRpc(&cd, 0xff, 0, 0, 0, &_senddata, 4, 0, 0) < 0)
                    return SCE_LF_ECALL;
                memcpy(_lfversion, &_senddata, 4);
                return 0;
            }
            i = 0x100000;
            while (--i != -1)
                ;
        }
    }
    return 0;
}

int _lf_version(void)
{
    char *lib = D_0044494C;
    char *iop = _lfversion;
    int r = 0;

    if (memcmp(iop, lib, 4) != 0 && memcmp(iop, _lfwildcard, 4) != 0)
        r = memcmp(lib, _lfwildcard, 4) != 0;
    return r;
}

int sceSifLoadFileReset(void)
{
    _bind_check = -1;
    memset(_lfversion, 0, 4);
    return 0;
}

int _sceSifLoadModuleBuffer(void *addr, int args, const char *argp, int *result)
{
    int res, id;

    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    _senddata.b.id = (u_int)addr;
    if (argp) {
        if (args > 252) {
            memcpy(_senddata.b.args, argp, 252);
            _senddata.b.arg_len = 252;
        } else {
            memcpy(_senddata.b.args, argp, args);
            _senddata.b.arg_len = args;
        }
    } else {
        _senddata.b.arg_len = 0;
    }
    if (sceSifCallRpc(&cd, 6, 0, &_senddata, 0x200, &_senddata, 8, 0, 0) < 0)
        return SCE_LF_ECALL;
    res = _senddata.r.res;
    id = _senddata.r.id;
    *result = res;
    return id;
}

int sceSifStopModule(int mid, int args, const char *argp, int *result)
{
    int res, id;

    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    _senddata.b.id = mid;
    if (argp) {
        if (args > 252) {
            memcpy(_senddata.b.args, argp, 252);
            _senddata.b.arg_len = 252;
        } else {
            memcpy(_senddata.b.args, argp, args);
            _senddata.b.arg_len = args;
        }
    } else {
        _senddata.b.arg_len = 0;
    }
    if (sceSifCallRpc(&cd, 7, 0, &_senddata, 0x200, &_senddata, 8, 0, 0) < 0)
        return SCE_LF_ECALL;
    res = _senddata.r.res;
    id = _senddata.r.id;
    *result = res;
    return id;
}

int sceSifUnloadModule(int id)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    _senddata.b.id = id;
    if (sceSifCallRpc(&cd, 8, 0, &_senddata, 4, &_senddata, 4, 0, 0) < 0)
        return SCE_LF_ECALL;
    return _senddata.r.id;
}

int sceSifSearchModuleByName(const char *name)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    strncpy(_senddata.f.name, name, 252);
    _senddata.f.name[251] = 0;
    if (sceSifCallRpc(&cd, 9, 0, &_senddata, 0x200, &_senddata, 4, 0, 0) < 0)
        return SCE_LF_ECALL;
    return _senddata.r.id;
}

int sceSifSearchModuleByAddress(const void *addr)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    _senddata.b.id = (u_int)addr;
    if (sceSifCallRpc(&cd, 10, 0, &_senddata, 4, &_senddata, 4, 0, 0) < 0)
        return SCE_LF_ECALL;
    return _senddata.r.id;
}

int sceSifLoadModuleBuffer(void *addr, int args, const char *argp)
{
    int result;

    return _sceSifLoadModuleBuffer(addr, args, argp, &result);
}

int sceSifLoadStartModuleBuffer(void *addr, int args, const char *argp, int *result)
{
    return _sceSifLoadModuleBuffer(addr, args, argp, result);
}

int _sceSifLoadModule(const char *name, int args, const char *argp, int *result, int fno)
{
    int res, id;

    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    strncpy(_senddata.f.name, name, 252);
    _senddata.f.name[251] = 0;
    if (argp) {
        if (args > 252) {
            memcpy(_senddata.f.args, argp, 252);
            _senddata.f.arg_len = 252;
        } else {
            memcpy(_senddata.f.args, argp, args);
            _senddata.f.arg_len = args;
        }
    } else {
        _senddata.f.args[0] = 0;
        _senddata.f.arg_len = 0;
    }
    if (sceSifCallRpc(&cd, fno, 0, &_senddata, 0x200, &_senddata, 8, 0, 0) < 0)
        return SCE_LF_ECALL;
    res = _senddata.r.res;
    id = _senddata.r.id;
    *result = res;
    return id;
}

int sceSifLoadModule(const char *name, int args, const char *argp)
{
    int result;

    return _sceSifLoadModule(name, args, argp, &result, 0);
}

int sceSifLoadStartModule(const char *name, int args, const char *argp, int *result)
{
    return _sceSifLoadModule(name, args, argp, result, 0);
}

int _sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data, int fno)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (_lf_version())
        return SCE_LF_EVERSION;
    strncpy(_senddata.f.name, name, 252);
    _senddata.f.name[251] = 0;
    strncpy(_senddata.f.args, secname, 252);
    _senddata.f.args[251] = 0;
    if (sceSifCallRpc(&cd, fno, 0, &_senddata, 0x200, &_senddata, 16, 0, 0) < 0)
        return SCE_LF_ECALL;
    if (_senddata.r.id == 0)
        return SCE_LF_ELOAD;
    data->epc = _senddata.r.id;
    data->gp = _senddata.r.res;
    return 0;
}

int sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data)
{
    return _sceSifLoadElfPart(name, secname, data, 1);
}

int sceSifLoadElf(const char *name, sceExecData *data)
{
    return _sceSifLoadElfPart(name, D_0047B8E8, data, 1);
}

int sceSifGetIopAddr(u_int addr, void *data, u_int type)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    if (type > 2)
        return SCE_LF_ETYPE;
    _senddata.a.addr = addr;
    _senddata.a.type = type;
    if (sceSifCallRpc(&cd, 3, 0, &_senddata, 0x20, &_senddata, 0x20, 0, 0) < 0)
        return SCE_LF_ECALL;
    if (type == 0)
        *(u_char *)data = *(u_char *)&_senddata;
    else if (type == 1)
        *(u_short *)data = *(u_short *)&_senddata;
    else if (type == 2)
        *(u_int *)data = *(u_int *)&_senddata;
    else
        return SCE_LF_ETYPE;
    return 0;
}

int sceSifSetIopAddr(u_int addr, void *data, u_int type)
{
    if (_lf_bind() < 0)
        return SCE_LF_EBIND;
    _senddata.a.addr = addr;
    _senddata.a.type = type;
    if (type == 0)
        *(u_char *)&_senddata.a.val = *(u_char *)data;
    else if (type == 1)
        *(u_short *)&_senddata.a.val = *(u_short *)data;
    else if (type == 2)
        _senddata.a.val = *(u_int *)data;
    else
        return SCE_LF_ETYPE;
    if (sceSifCallRpc(&cd, 2, 0, &_senddata, 0x20, &_senddata, 0x10, 0, 0) < 0)
        return SCE_LF_ECALL;
    return 0;
}
