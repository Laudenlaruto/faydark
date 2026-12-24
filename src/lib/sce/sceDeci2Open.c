/* main/sceDeci2Open: Sony SDK wrappers over the DECI2 kernel call. */

extern int Deci2Call(int code, void *params);
extern int userarea[];

typedef struct {
    int port;
    void *opt;
    void (*handler)(int event, int param, void *opt);
    unsigned int area;
} Deci2OpenParam;

int sceDeci2Open(unsigned short port, void *opt, void (*handler)(int, int, void *))
{
    Deci2OpenParam p;

    p.port = port;
    p.opt = opt;
    p.handler = handler;
    p.area = (unsigned int)userarea | 0x20000000;
    return Deci2Call(1, &p);
}

int sceDeci2Close(int s)
{
    int p[4];

    p[0] = s;
    return Deci2Call(2, p);
}

int sceDeci2ReqSend(int s, char dest)
{
    int p[4];

    p[0] = s;
    p[1] = dest;
    return Deci2Call(3, p);
}

int sceDeci2Poll(int s)
{
    int p[4];

    p[0] = s;
    return Deci2Call(4, p);
}

int sceDeci2GrpOpen(unsigned char proto, void *opt, void *handler)
{
    void *p[8];

    p[0] = (void *)(int)proto;
    p[1] = opt;
    p[2] = handler;
    return Deci2Call(0x20, p);
}

int sceDeci2GrpClose(int s)
{
    int p[4];

    p[0] = s;
    return Deci2Call(0x21, p);
}

int sceDeci2ExRecv(int s, void *buf, unsigned short length)
{
    int p[4];

    p[0] = s;
    p[1] = (int)buf;
    p[2] = length;
    return Deci2Call(-5, p);
}

int sceDeci2ExSend(int s, void *buf, unsigned short length)
{
    int p[4];

    p[0] = s;
    p[1] = (int)buf;
    p[2] = length;
    return Deci2Call(-6, p);
}

int sceDeci2ExReqSend(int s, char dest)
{
    int p[4];

    p[0] = s;
    p[1] = dest;
    return Deci2Call(-7, p);
}

int sceDeci2ExLock(int s)
{
    int p[4];

    p[0] = s;
    return Deci2Call(-8, p);
}

int sceDeci2ExUnLock(int s)
{
    int p[4];

    p[0] = s;
    return Deci2Call(-9, p);
}

int kputs(const char *s)
{
    const char *p[4];

    p[0] = s;
    return Deci2Call(0x10, p);
}
