/* main/CallRpc: Sony SDK (libnet) RPC helpers. */

/* The SIF client data each call goes through; the buffer it was bound with has this size. */
typedef struct {
    char pad00[0x24];
    int server;
    char pad28[0x8];
    int size;
} NetClient;

extern int scePrintf(const char *fmt, ...);
extern int sceSifMCallRpc(NetClient *client, int fno, int mode, void *send, int ssize, void *recv, int rsize, void *end, void *arg);
extern int sceSifMBindRpcParam(NetClient *client, unsigned int id, int mode, int size, int stack, int priority);
extern int sceSifMUnBindRpc(NetClient *client, int mode);
extern void *memcpy(void *dst, const void *src, int size);
extern char *strcpy(char *dst, const char *src);
extern int strlen(const char *s);

extern const char D_0047BE90[];
extern const char D_0047BEC8[];

int CallRpc(NetClient *client, int fno, int *buf, int ssize, int rsize);
int MemcpyD(NetClient *client, int *buf, int word, const void *src, int size);
int MemcpyS(NetClient *client, void *dst, int *buf, int word, int size);
int WaitGetAddressAutoUpIf(NetClient *client, int *buf, int *id, int count, void *address);
int WaitGetAddressNoAutoUpIf(NetClient *client, int *buf, int *id, int count, void *address);

#ifdef NONMATCHING
/* Not matching: the three size registers are allocated in another order. */
int CallRpc(NetClient *client, int fno, int *buf, int ssize, int rsize)
{
    int size;

    ssize = (ssize + 63) & ~63;
    rsize = (rsize + 63) & ~63;
    size = client->size;
    if (size < ssize || size < rsize) {
        scePrintf(D_0047BE90);
        scePrintf(D_0047BEC8, fno, ssize, rsize, size);
        return -0x21F;
    }
    return sceSifMCallRpc(client, fno, 0, buf, ssize, buf, rsize, 0, 0);
}
#endif

#ifdef NONMATCHING
/* Not matching: retail moves the arguments before loading the buffer size. */
int MemcpyD(NetClient *client, int *buf, int word, const void *src, int size)
{
    int offset = word * 4;
    int rest = client->size - offset;

    if (src != 0) {
        if (size < 0 || rest < size)
            return -0x21F;
        memcpy(buf + word, src, size);
    }
    return 0;
}
#endif

#ifdef NONMATCHING
/* Not matching: retail moves the arguments before loading the buffer size. */
int MemcpyS(NetClient *client, void *dst, int *buf, int word, int size)
{
    int offset = word * 4;
    int rest = client->size - offset;

    if (dst != 0) {
        if (size < 0 || rest < size)
            return -0x21F;
        memcpy(dst, buf + word, size);
    }
    return 0;
}
#endif

int StrcpyD(NetClient *client, int *buf, int word, const char *src)
{
    int offset = word * 4;
    int rest = client->size - offset;
    int length;

    if (src == 0)
        return 0;
    length = strlen(src) + 1;
    if (length < 0 || rest < length)
        return -0x21F;
    strcpy((char *)buf + offset, src);
    return length;
}

int StrcpyS(NetClient *client, char *dst, int *buf, int word)
{
    int offset = word * 4;

    if (dst == 0)
        return 0;
    strcpy(dst, (char *)buf + offset);
    return 0;
}

int sceInetPoll(NetClient *client, int *buf, void *fds, int count, int timeout)
{
    int size = count * 8;
    int result;

    buf[1] = timeout;
    buf[0] = count;
    result = MemcpyD(client, buf, 2, fds, size);
    if (result < 0)
        return result;
    if (CallRpc(client, 0x14, buf, size + 8, size | 4) < 0)
        return -0x21E;
    result = MemcpyS(client, fds, buf, 2, size);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetName2Address(NetClient *client, int *buf, int flags, void *address, const char *name, int ms, int retry, ...)
{
    int result;
    char *ap;

    buf[1] = ms;
    buf[2] = retry;
    buf[0] = flags;
    buf[3] = 0;
    if (flags & 0x80) {
        ap = (char *)__builtin_next_arg(retry) - 8;
        buf[3] = *(int *)ap;
    }
    result = StrcpyD(client, buf, 5, name);
    if (result < 0)
        return result;
    buf[4] = result;
    if (CallRpc(client, 6, buf, result + 0x14, 0x14) < 0)
        return -0x21E;
    result = MemcpyS(client, address, buf, 1, 0x10);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetAddress2String(NetClient *client, int *buf, char *string, int length, const void *address)
{
    int result;

    buf[0] = length;
    result = MemcpyD(client, buf, 1, address, 0x10);
    if (result < 0)
        return result;
    if (CallRpc(client, 7, buf, 0x14, length + 0x14) < 0)
        return -0x21E;
    result = StrcpyS(client, string, buf, 5);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetAddress2Name(NetClient *client, int *buf, int flags, char *name, int length, const void *address, int ms, int retry, ...)
{
    int result;
    char *ap;

    buf[0] = flags;
    buf[1] = length;
    buf[2] = ms;
    buf[3] = retry;
    result = MemcpyD(client, buf, 4, address, 0x10);
    if (result < 0)
        return result;
    buf[8] = 0;
    if (flags & 0x80) {
        ap = (char *)__builtin_next_arg(retry);
        buf[8] = *(int *)ap;
    }
    if (CallRpc(client, 0x12, buf, 0x24, length + 0x20) < 0)
        return -0x21E;
    result = StrcpyS(client, name, buf, 8);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetCreate(NetClient *client, int *buf, const void *param)
{
    int result;

    result = MemcpyD(client, buf, 1, param, 0x40);
    if (result < 0)
        return result;
    if (CallRpc(client, 1, buf, 0x44, 4) < 0)
        return -0x21E;
    return buf[0] ? buf[0] : -0x21C;
}

int sceInetOpen(NetClient *client, int *buf, int a, int b)
{
    buf[0] = a;
    buf[1] = b;
    if (CallRpc(client, 2, buf, 8, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetClose(NetClient *client, int *buf, int a, int b)
{
    buf[0] = a;
    buf[1] = b;
    if (CallRpc(client, 3, buf, 8, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetRecv(NetClient *client, int *buf, int cid, void *data, int count, int *flags, int ms)
{
    int result;

    buf[0] = cid;
    if (flags != 0)
        buf[1] = *flags;
    else
        buf[1] = 0;
    buf[2] = count;
    buf[3] = ms;
    if (CallRpc(client, 4, buf, 0x10, count + 8) < 0)
        return -0x21E;
    result = buf[0];
    if (result < 0)
        return result;
    if (flags != 0)
        *flags = buf[1];
    result = MemcpyS(client, data, buf, 2, buf[0]);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetRecvFrom(NetClient *client, int *buf, int cid, void *data, int count, int *flags, void *address, int *port, int ms)
{
    int result;

    buf[0] = cid;
    if (flags != 0)
        buf[1] = *flags;
    else
        buf[1] = 0;
    buf[2] = count;
    buf[3] = ms;
    if (CallRpc(client, 0xD, buf, 0x10, count + 0x1C) < 0)
        return -0x21E;
    result = buf[0];
    if (result >= 0) {
        if (flags != 0)
            *flags = buf[1];
        result = MemcpyS(client, address, buf, 2, 0x10);
        if (result >= 0) {
            if (port != 0)
                *port = buf[6];
            result = MemcpyS(client, data, buf, 7, buf[0]);
            if (result >= 0)
                result = buf[0];
        }
    }
    return result;
}

int sceInetSend(NetClient *client, int *buf, int cid, const void *data, int count, int *flags, int ms)
{
    int result;

    buf[0] = cid;
    if (flags != 0)
        buf[1] = *flags;
    else
        buf[1] = 0;
    buf[2] = count;
    buf[3] = ms;
    result = MemcpyD(client, buf, 4, data, count);
    if (result < 0)
        return result;
    if (CallRpc(client, 5, buf, count + 0x10, 8) < 0)
        return -0x21E;
    if (flags != 0)
        *flags = buf[1];
    return buf[0];
}

int sceInetSendTo(NetClient *client, int *buf, int cid, const void *data, int count, int *flags, const void *address, int port, int ms)
{
    int result;

    buf[0] = cid;
    if (flags != 0)
        buf[1] = *flags;
    else
        buf[1] = 0;
    buf[2] = count;
    buf[3] = ms;
    buf[4] = port;
    result = MemcpyD(client, buf, 5, address, 0x10);
    if (result >= 0) {
        result = MemcpyD(client, buf, 9, data, count);
        if (result >= 0) {
            if (CallRpc(client, 0xE, buf, count + 0x24, 8) < 0)
                return -0x21E;
            if (flags != 0)
                *flags = buf[1];
            result = buf[0];
        }
    }
    return result;
}

int sceInetAbort(NetClient *client, int *buf, int a, int b)
{
    buf[0] = a;
    buf[1] = b;
    if (CallRpc(client, 0xF, buf, 8, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetControl(NetClient *client, int *buf, int cid, int code, void *data, int length)
{
    int result;

    buf[0] = cid;
    buf[1] = code;
    buf[2] = length;
    result = MemcpyD(client, buf, 3, data, length);
    if (result < 0)
        return result;
    if (CallRpc(client, 0x13, buf, length + 0xC, length + 0xC) < 0)
        return -0x21E;
    result = MemcpyS(client, data, buf, 3, length);
    if (result >= 0)
        result = buf[0];
    return result;
}

#ifdef NONMATCHING
/* Not matching: retail shifts the size one instruction later. */
int sceInetGetInterfaceList(NetClient *client, int *buf, int *list, int count)
{
    int result;

    buf[0] = count;
    if (CallRpc(client, 8, buf, 4, count * 4 + 4) < 0)
        return -0x21E;
    result = buf[0];
    if (result >= 0) {
        result = MemcpyS(client, list, buf, 1, result * sizeof(int));
        if (result >= 0)
            result = buf[0];
    }
    return result;
}
#endif

int sceInetInterfaceControl(NetClient *client, int *buf, int id, int code, void *data, int length)
{
    int result;

    buf[0] = id;
    buf[1] = code;
    buf[2] = length;
    result = MemcpyD(client, buf, 3, data, length);
    if (result >= 0) {
        if (CallRpc(client, 9, buf, length + 0xC, length + 0xC) < 0)
            return -0x21E;
        result = MemcpyS(client, data, buf, 3, length);
        if (result >= 0)
            result = buf[0];
    }
    return result;
}

int sceInetGetRoutingTable(NetClient *client, int *buf, void *table, int count)
{
    int result;

    buf[0] = count;
    if (CallRpc(client, 0xA, buf, 4, (count * 72) | 4) < 0)
        return -0x21E;
    result = buf[0];
    if (result >= 0) {
        result = MemcpyS(client, table, buf, 1, result * 72);
        if (result >= 0)
            result = buf[0];
    }
    return result;
}

typedef struct {
    char address[16];
} NameServer;

#ifdef NONMATCHING
/* Not matching: retail shifts the size one instruction later. */
int sceInetGetNameServers(NetClient *client, int *buf, void *servers, int count)
{
    int result;

    buf[0] = count;
    if (CallRpc(client, 0xB, buf, 4, (count * 16) | 4) < 0)
        return -0x21E;
    result = buf[0];
    if (result >= 0) {
        result = MemcpyS(client, servers, buf, 1, result * sizeof(NameServer));
        if (result >= 0)
            result = buf[0];
    }
    return result;
}
#endif

int sceInetChangeThreadPriority(NetClient *client, int *buf, int priority)
{
    buf[0] = priority;
    if (CallRpc(client, 0xC, buf, 4, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetGetLog(NetClient *client, int *buf, char *log, int length, int ms)
{
    int result;

    buf[1] = ms;
    buf[0] = length;
    if (CallRpc(client, 0x11, buf, 8, length + 4) < 0)
        return -0x21E;
    result = MemcpyS(client, log, buf, 1, length);
    if (result >= 0)
        result = buf[0];
    return result;
}

int sceInetAbortLog(NetClient *client, int *buf)
{
    if (CallRpc(client, 0x10, buf, 0, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetCtlUpInterface(NetClient *client, int *buf, int id)
{
    buf[0] = id;
    if (CallRpc(client, 0x32, buf, 4, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetCtlDownInterface(NetClient *client, int *buf, int id)
{
    buf[0] = id;
    if (CallRpc(client, 0x33, buf, 4, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetCtlSetAutoMode(NetClient *client, int *buf, int mode)
{
    buf[0] = mode;
    if (CallRpc(client, 0x34, buf, 4, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceInetCtlGetState(NetClient *client, int *buf, int id, int *state)
{
    buf[0] = id;
    if (state != 0)
        buf[1] = *state;
    else
        buf[1] = 0;
    if (CallRpc(client, 0x35, buf, 8, 8) < 0)
        return -0x21E;
    if (state != 0)
        *state = buf[1];
    return buf[0];
}

int sceLibnetInitialize(NetClient *client, int size, int stack, int priority)
{
    int i;

    if (size < 0x100 || size != ((size + 63) & ~63))
        return -0x21F;
    while (1) {
        if (sceSifMBindRpcParam(client, 0x80001201, 0, size, stack, priority) < 0)
            return -0x21C;
        if (client->server != 0)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    return 0;
}

int sceLibnetTerminate(NetClient *client)
{
    int result;
    int i;

    while (1) {
        result = sceSifMUnBindRpc(client, 0);
        if (result < 0)
            return -0x21C;
        if (result == 1)
            break;
        i = 0x10000;
        while (i--)
            ;
    }
    return 0;
}

int sceLibnetRegisterHandler(NetClient *client, int *buf)
{
    if (CallRpc(client, 0x1E, buf, 0, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceLibnetUnregisterHandler(NetClient *client, int *buf)
{
    if (CallRpc(client, 0x1F, buf, 0, 4) < 0)
        return -0x21E;
    return buf[0];
}

int sceLibnetSetConfiguration(NetClient *client, int *buf, int config)
{
    buf[0] = config;
    if (CallRpc(client, 0x20, buf, 4, 4) < 0)
        return -0x21E;
    return buf[0];
}

int WaitInterface(NetClient *client, int *buf, int *ids, int count, int fno)
{
    int i;

    if (CallRpc(client, fno, buf, 0, count * 4 + 4) < 0)
        return -0x21E;
    for (i = 0; i < count; i++)
        ids[i] = buf[i + 1];
    return buf[0];
}

int WaitInterfaceAttached(NetClient *client, int *buf, int *ids, int count)
{
    return WaitInterface(client, buf, ids, count, 33);
}

int WaitInterfaceStarted(NetClient *client, int *buf, int *ids, int count)
{
    return WaitInterface(client, buf, ids, count, 34);
}

int GetInterfaceID(NetClient *client, int *buf, int *id)
{
    int ids[256];
    int flags;
    int count;
    int i;

    count = sceInetGetInterfaceList(client, buf, ids, 256);
    if (count < 0)
        return -1;
    if (count == 0)
        return -2;
    for (i = 0; i < count; i++) {
        if (sceInetInterfaceControl(client, buf, ids[i], 8, &flags, 4) < 0)
            return -1;
        if (flags & 2)
            break;
    }
    if (i == count)
        return -2;
    *id = ids[i];
    return 0;
}

int GetMyAddress(NetClient *client, int *buf, int id, void *address)
{
    return sceInetInterfaceControl(client, buf, id, 9, address, 16);
}

#ifdef NONMATCHING
/* Not matching: retail tests the result against -1, ours against 1. */
int WaitGetAddressAutoUpIf(NetClient *client, int *buf, int *id, int count, void *address)
{
    int result;

    if (GetInterfaceID(client, buf, id) < 0) {
        result = WaitInterfaceStarted(client, buf, id, count);
        if (result < 0)
            return result;
    }
    result = GetMyAddress(client, buf, *id, address);
    if (result >= 0)
        return 0;
    return result;
}
#endif

#ifdef NONMATCHING
/* Not matching: retail tests the result against -1, ours against 1. */
int WaitGetAddressNoAutoUpIf(NetClient *client, int *buf, int *id, int count, void *address)
{
    int result;

    result = WaitInterfaceStarted(client, buf, id, count);
    if (result < 0)
        return result;
    result = GetMyAddress(client, buf, *id, address);
    if (result >= 0)
        return 0;
    return result;
}
#endif

#ifdef NONMATCHING
/* Not matching: retail keeps a branch where ours uses a conditional move. */
int sceLibnetWaitGetInterfaceID(NetClient *client, int *buf, int *id, int count)
{
    int result;

    if (id == 0)
        return -0x21C;
    if (GetInterfaceID(client, buf, id) >= 0)
        return 0;
    result = WaitInterfaceAttached(client, buf, id, count);
    if (result >= 0)
        result = 0;
    return result;
}
#endif

int sceLibnetWaitGetAddress(NetClient *client, int *buf, int *id, int count, void *address, int flags)
{
    if (flags & 2)
        return WaitGetAddressAutoUpIf(client, buf, id, count, address);
    return WaitGetAddressNoAutoUpIf(client, buf, id, count, address);
}

int sceLibnetWaitGetInterfaceEvent(NetClient *client, int *buf, int *id, int *event)
{
    if (CallRpc(client, 0x23, buf, 0, 0xC) < 0)
        return -0x21E;
    if (id != 0)
        *id = buf[1];
    if (event != 0)
        *event = buf[2];
    return buf[0];
}
