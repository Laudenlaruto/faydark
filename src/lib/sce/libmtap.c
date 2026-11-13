/* main/DPRINT: Sony SDK libmtap (multitap). The syscall stubs that follow it in the unit are klib.s (asm). */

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

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);
extern int scePrintf(const char *fmt, ...);

extern sceSifClientData port_open, port_close, get_connection, change_priority, module_version;
extern int sif_buffer[32];
extern const char D_0047B538[], D_0047B550[], D_0047B578[], D_0047B5A8[], D_0047B5C8[], D_0047B5E8[],
    D_0047B610[], D_0047B638[];

int sceMtapGetModVersion(void);

/* debug output, compiled out */
void DPRINT(const char *fmt, ...)
{
}

#define BIND(cd, sid)                                   \
    while (1) {                                         \
        if (sceSifBindRpc(&cd, sid, 0) < 0) {           \
            DPRINT(D_0047B538);                         \
            return 0;                                   \
        }                                               \
        if (cd.serve != 0)                              \
            break;                                      \
        i = 0x10000;                                    \
        while (--i != -1)                               \
            ;                                           \
    }

int sceMtapInit(void)
{
    int i, ver;

    sceSifInitRpc(0);
    BIND(port_open, 0x80000901);
    BIND(port_close, 0x80000902);
    BIND(get_connection, 0x80000903);
    BIND(change_priority, 0x80000904);
    BIND(module_version, 0x80000905);
    ver = sceMtapGetModVersion();
    if ((ver >> 8) != 3) {
        scePrintf(D_0047B550);
        scePrintf(D_0047B578, 3, 0, ver >> 8, ver & 0xff);
        return 0;
    }
    return 1;
}

int sceMtapPortOpen(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&port_open, 1, 0, sif_buffer, 0x80, sif_buffer, 0x80, 0, 0) < 0) {
        DPRINT(D_0047B5A8);
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapPortClose(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&port_close, 1, 0, sif_buffer, 0x80, sif_buffer, 0x80, 0, 0) < 0) {
        DPRINT(D_0047B5C8);
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapGetConnection(int port)
{
    sif_buffer[0] = port;
    if (sceSifCallRpc(&get_connection, 1, 0, sif_buffer, 0x80, sif_buffer, 0x80, 0, 0) < 0) {
        DPRINT(D_0047B5E8);
        return 0;
    }
    return sif_buffer[1];
}

int sceMtapChangeThreadPriority(int prio_high, int prio_low)
{
    sif_buffer[0] = prio_high;
    sif_buffer[1] = prio_low;
    if (sceSifCallRpc(&change_priority, 1, 0, sif_buffer, 0x80, sif_buffer, 0x80, 0, 0) < 0) {
        DPRINT(D_0047B610);
        return 0;
    }
    return sif_buffer[2];
}

int sceMtapGetModVersion(void)
{
    if (sceSifCallRpc(&module_version, 1, 0, sif_buffer, 0x80, sif_buffer, 0x80, 0, 0) < 0) {
        DPRINT(D_0047B638);
        return 0;
    }
    return sif_buffer[0];
}
