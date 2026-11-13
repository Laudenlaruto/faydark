/* main/sceSifInitIopHeap: Sony SDK libkernl, memory allocation on the IOP (iopheap.c). */

typedef unsigned int u_int;

/* sceSifClientData of sifrpc.h; only `serve` is read here */
typedef struct {
    int rpcd[4];
    u_int command;
    void *buff;
    void *gp;
    void *func;
    void *para;
    void *serve;                /* 0x24: set once the server is bound */
    int pad[6];
} sceSifClientData;

extern int sceSifBindRpc(sceSifClientData *cd, u_int sid, u_int mode);
extern int sceSifCallRpc(sceSifClientData *cd, u_int fno, u_int mode, void *send, int ssize, void *receive,
                         int rsize, void *end_func, void *end_para);

extern sceSifClientData cd_008E1CC0;
extern int _bind;
extern u_int sdata[3];
extern u_int rdata_008E1D00;
extern struct {
    void *addr;
    char name[252];
} _lih_data;
#define cd cd_008E1CC0
#define rdata rdata_008E1D00

int sceSifFreeSysMemory(void *addr);

#ifdef NONMATCHING
/* 27 of 30: retail takes _bind's address in v0 (in the loop branch's delay slot) and stores before `move v0,zero`;
 * nine loop shapes all give v1 and the other order. _lf_bind, the same loop, matches. */
int sceSifInitIopHeap(void)
{
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, 0x80000003, 0) < 0)
            return -1;
        if (cd.serve != 0)
            break;
        i = 0x100000;
        while (--i != -1)
            ;
    }
    _bind = 0;
    return 0;
}
#endif

void *sceSifAllocIopHeap(u_int size)
{
    if (_bind < 0)
        return 0;
    sdata[0] = size;
    if (sceSifCallRpc(&cd, 1, 0, sdata, 4, &rdata, 4, 0, 0) < 0)
        return 0;
    return (void *)rdata;
}

void *sceSifAllocSysMemory(int type, u_int size, void *addr)
{
    if (_bind < 0)
        return 0;
    sdata[0] = size;
    sdata[1] = type;
    sdata[2] = (u_int)addr;
    if (sceSifCallRpc(&cd, 4, 0, sdata, 12, &rdata, 4, 0, 0) < 0)
        return 0;
    return (void *)rdata;
}

int sceSifFreeSysMemory(void *addr)
{
    if (_bind < 0)
        return 0;
    sdata[0] = (u_int)addr;
    if (sceSifCallRpc(&cd, 2, 0, sdata, 4, &rdata, 4, 0, 0) < 0)
        return -1;
    return rdata;
}

int sceSifFreeIopHeap(void *addr)
{
    return sceSifFreeSysMemory(addr);
}

int sceSifLoadIopHeap(const char *name, void *addr)
{
    int i;

    if (_bind < 0)
        return 0;
    for (i = 0; i < 252; i++) {
        if ((_lih_data.name[i] = name[i]) == 0)
            break;
    }
    if (i == 252) {
        _lih_data.name[251] = 0;
        i = 251;
    }
    _lih_data.addr = addr;
    _lih_data.name[251] = 0;
    if (sceSifCallRpc(&cd, 3, 0, &_lih_data, i + 5, &rdata, 4, 0, 0) < 0)
        return -1;
    return rdata;
}

u_int sceSifQueryMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 5, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xffffffff;
    return rdata;
}

u_int sceSifQueryMaxFreeMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 6, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xffffffff;
    return rdata;
}

u_int sceSifQueryTotalFreeMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 7, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xffffffff;
    return rdata;
}

void *sceSifQueryBlockTopAddress(void *addr)
{
    if (_bind < 0)
        return 0;
    sdata[0] = (u_int)addr;
    if (sceSifCallRpc(&cd, 8, 0, sdata, 4, &rdata, 4, 0, 0) < 0)
        return (void *)0xffffffff;
    return (void *)rdata;
}

u_int sceSifQueryBlockSize(void *addr)
{
    if (_bind < 0)
        return 0;
    sdata[0] = (u_int)addr;
    if (sceSifCallRpc(&cd, 9, 0, sdata, 4, &rdata, 4, 0, 0) < 0)
        return 0xffffffff;
    return rdata;
}
