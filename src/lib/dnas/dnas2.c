/* The DNAS2 library's outer interface (0x1229B60 to 0x122B43C). Only the functions that call neither a scrambled function nor the layer that works on them:
   the ones that start something, sceDNAS2Shutdown and the start itself (0x1229B78) stay as they are. */
#include "dnas2_work.inc"

extern int __sce_dnas2_symbol11163(void);
extern int func_01229B78(void *data, int priority, int a, int b, int nohdd, int c, int d);

int sceDNAS2NetSifRebootIop(void) { return __sce_dnas2_symbol11163(); }

int sceDNAS2InitNoHDD(void *data, int priority, int a, int b, int c) { return func_01229B78(data, priority, a, b, 1, 0, c); }

static inline void set_aborting(void)
{
    WaitSema(work.lock);
    work.aborting = 1;
    SignalSema(work.lock);
}

int sceDNAS2Abort(void)
{
    struct ThreadStatus status;

    if (!initialised)
        return -8;
    if (_sce_dnas2_symbol20() > 0 || _sce_dnas2_symbol19() > 0) {
        int r = ReferThreadStatus(work.thread, &status);

        if (r < 0)
            return r;
        if (status.status != 2)
            return -6;
        set_aborting();
        return 0;
    }
    set_aborting();
    if (PollSema(work.f106D0) >= 0) {
        if (work.cancel() < 0)
            return -6;
    }
    return 0;
}

static inline void copy_bytes(void *to, void *from, int n)
{
    unsigned int i;
    unsigned char *t = to;
    unsigned char *f = from;

    for (i = 0; i < n; i++)
        t[i] = f[i];
}

int sceDNAS2GetStatus(sceDNAS2Status *status)
{
    int f0C = status->f0C;

    if (!initialised)
        return -8;
    copy_bytes(status, &work.status, sizeof(sceDNAS2Status));
    status->f0C = f0C;
    return 0;
}

int sceDNAS2SetProxy(int use, const char *host, unsigned short port)
{
    if (!initialised)
        return -8;
    if (use == 1) {
        strncpy(work.proxy_host, host, sizeof(work.proxy_host));
        work.proxy_port = port;
        if (work.proxy_host[sizeof(work.proxy_host) - 1])
            return -5;
        work.proxy = use;
    } else {
        work.proxy = 0;
    }
    return 0;
}

int sceDNAS2GetProxy(int *use, char *host, int size, unsigned short *port)
{
    if (!initialised)
        return -8;
    if (work.proxy) {
        *use = work.proxy;
        strncpy(host, work.proxy_host, size);
        *port = work.proxy_port;
    } else {
        *use = 0;
    }
    return 0;
}
