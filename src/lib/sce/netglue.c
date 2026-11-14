/* srs/sceNetGlueErrnoLoc: Sony SDK netglue (libinsck), the BSD-style names over libinsck. */

typedef unsigned int u_int;
typedef unsigned short u_short;

struct sockaddr;
struct hostent;
struct in_addr {
    u_int s_addr;
};

extern int *__sceInsockErrnoLoc(void);
extern int *__sceInsockHErrnoLoc(void);
extern int sceInsockAbort(int s, int flags);
extern int sceInsockAbortGethostbyname(const char *name);
extern int sceInsockAbortGethostbyaddr(const char *addr, int len, int type);
extern int sceInsockTerminate(int thid);
extern struct hostent *sceInsockGethostbyaddr(const char *addr, int len, int type);
extern struct hostent *sceInsockGethostbyname(const char *name);
extern u_int sceInsockInetAddr(const char *cp);
extern int sceInsockInetAton(const char *cp, struct in_addr *addr);
extern u_int sceInsockInetLnaof(struct in_addr in);
extern struct in_addr sceInsockInetMakeaddr(u_int net, u_int host);
extern u_int sceInsockInetNetof(struct in_addr in);
extern u_int sceInsockInetNetwork(const char *cp);
extern char *sceInsockInetNtoa(struct in_addr in);
extern u_int sceInsockHtonl(u_int x);
extern u_short sceInsockHtons(u_short x);
extern int sceInsockAccept(int s, struct sockaddr *addr, int *len);
extern int sceInsockBind(int s, const struct sockaddr *addr, int len);
extern int sceInsockConnect(int s, const struct sockaddr *addr, int len);
extern int sceInsockGetpeername(int s, struct sockaddr *addr, int *len);
extern int sceInsockGetsockname(int s, struct sockaddr *addr, int *len);
extern int sceInsockGetsockopt(int s, int level, int optname, void *optval, int *optlen);
extern int sceInsockListen(int s, int backlog);
extern int sceInsockSetRecvTimeout(int s, int ms);
extern int sceInsockRecv(int s, void *buf, int len, int flags);
extern int sceInsockRecvfrom(int s, void *buf, int len, int flags, struct sockaddr *from, int *fromlen);
extern int sceInsockSend(int s, const void *buf, int len, int flags);
extern int sceInsockSendto(int s, const void *buf, int len, int flags, const struct sockaddr *to, int tolen);
extern int sceInsockSetsockopt(int s, int level, int optname, const void *optval, int optlen);
extern int sceInsockShutdown(int s, int how);
extern int sceInsockSocket(int family, int type, int protocol);

int *__sceNetGlueErrnoLoc(void)
{
    return __sceInsockErrnoLoc();
}

int *__sceNetGlueHErrnoLoc(void)
{
    return __sceInsockHErrnoLoc();
}

int sceNetGlueAbort(int s)
{
    return sceInsockAbort(s, 0);
}

int sceNetGlueAbortResolver(int thid)
{
    sceInsockAbortGethostbyname(0);
    sceInsockAbortGethostbyaddr(0, 0, 0);
    return 0;
}

int sceNetGlueThreadInit(int thid)
{
    return 0;
}

int sceNetGlueThreadTerminate(int thid)
{
    return sceInsockTerminate(thid);
}

struct hostent *sceNetGlueGethostbyaddr(const char *addr, int len, int type)
{
    return sceInsockGethostbyaddr(addr, len, type);
}

struct hostent *sceNetGlueGethostbyname(const char *name)
{
    return sceInsockGethostbyname(name);
}

u_int sceNetGlueInetAddr(const char *cp)
{
    return sceInsockInetAddr(cp);
}

int sceNetGlueInetAton(const char *cp, struct in_addr *addr)
{
    return sceInsockInetAton(cp, addr);
}

u_int sceNetGlueInetLnaof(struct in_addr in)
{
    return sceInsockInetLnaof(in);
}

struct in_addr sceNetGlueInetMakeaddr(u_int net, u_int host)
{
    return sceInsockInetMakeaddr(net, host);
}

u_int sceNetGlueInetNetof(struct in_addr in)
{
    return sceInsockInetNetof(in);
}

u_int sceNetGlueInetNetwork(const char *cp)
{
    return sceInsockInetNetwork(cp);
}

char *sceNetGlueInetNtoa(struct in_addr in)
{
    return sceInsockInetNtoa(in);
}

u_int sceNetGlueHtonl(u_int x)
{
    return sceInsockHtonl(x);
}

u_short sceNetGlueHtons(u_short x)
{
    return sceInsockHtons(x);
}

u_int sceNetGlueNtohl(u_int x)
{
    return sceInsockHtonl(x);
}

u_short sceNetGlueNtohs(u_short x)
{
    return sceInsockHtons(x);
}

int sceNetGlueAccept(int s, struct sockaddr *addr, int *len)
{
    return sceInsockAccept(s, addr, len);
}

int sceNetGlueBind(int s, const struct sockaddr *addr, int len)
{
    return sceInsockBind(s, addr, len);
}

int sceNetGlueConnect(int s, const struct sockaddr *addr, int len)
{
    return sceInsockConnect(s, addr, len);
}

int sceNetGlueGetpeername(int s, struct sockaddr *addr, int *len)
{
    return sceInsockGetpeername(s, addr, len);
}

int sceNetGlueGetsockname(int s, struct sockaddr *addr, int *len)
{
    return sceInsockGetsockname(s, addr, len);
}

int sceNetGlueGetsockopt(int s, int level, int optname, void *optval, int *optlen)
{
    int val, len, r;

    if (level == 0 && (u_int)(optname - 10) < 2 && optval && optlen && *optlen == 1) {
        len = 4;
        r = sceInsockGetsockopt(s, 0, optname, &val, &len);
        if (r == 0)
            *(char *)optval = *(char *)&val;
        return r;
    }
    return sceInsockGetsockopt(s, level, optname, optval, optlen);
}

int sceNetGlueListen(int s, int backlog)
{
    return sceInsockListen(s, backlog);
}

int sceNetGlueRecv(int s, void *buf, int len, int flags)
{
    sceInsockSetRecvTimeout(s, 600000);
    return sceInsockRecv(s, buf, len, flags);
}

int sceNetGlueRecvfrom(int s, void *buf, int len, int flags, struct sockaddr *from, int *fromlen)
{
    sceInsockSetRecvTimeout(s, 600000);
    return sceInsockRecvfrom(s, buf, len, flags, from, fromlen);
}

int sceNetGlueSend(int s, const void *buf, int len, int flags)
{
    return sceInsockSend(s, buf, len, flags);
}

int sceNetGlueSendto(int s, const void *buf, int len, int flags, const struct sockaddr *to, int tolen)
{
    return sceInsockSendto(s, buf, len, flags, to, tolen);
}

int sceNetGlueSetsockopt(int s, int level, int optname, const void *optval, int optlen)
{
    int val;

    if (level == 0 && (u_int)(optname - 10) < 2 && optval && optlen == 1) {
        val = *(char *)optval;
        return sceInsockSetsockopt(s, 0, optname, &val, 4);
    }
    return sceInsockSetsockopt(s, level, optname, optval, optlen);
}

int sceNetGlueShutdown(int s, int how)
{
    return sceInsockShutdown(s, how);
}

int sceNetGlueSocket(int family, int type, int protocol)
{
    return sceInsockSocket(family, type, protocol);
}
