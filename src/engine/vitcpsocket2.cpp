// Small accessors of srs/VITCPSocket2. The classes are partial: only the members these functions touch.

struct sceInetPollFd;
extern "C" int sceInetPoll(void *, int, sceInetPollFd *, int, int);

extern "C" void __wrap_free(void *);
extern "C" char *__wrap_strdup(const char *);
extern "C" int sceInetRecv(void *, int, int, void *, int, int *, int);

class VITCPSocket2 {
public:
    void SetServer(const char *a0);
    int Recv(char *a0, int a1, int *a2, int a3);
    int Poll(sceInetPollFd *a0, int a1, int a2);
    void SetPort(int a0);
    int IsConnected();
    int CanWrite();
    int CanRead();

    char *f0;
    int f4;
    int f8;
    int fC;
    char f10[0x4C - 0x10];
    int f4C;
};

void VITCPSocket2::SetPort(int a0)
{
    f4 = a0;
}

int VITCPSocket2::IsConnected()
{
    return f8;
}

int VITCPSocket2::CanWrite()
{
    return ~f4C != 0;
}

int VITCPSocket2::CanRead()
{
    return ~f4C != 0;
}

int VITCPSocket2::Poll(sceInetPollFd *a0, int a1, int a2)
{
    return sceInetPoll(&f10, fC, a0, a1, a2);
}

void VITCPSocket2::SetServer(const char *a0)
{
    if (f0) {
        __wrap_free(f0);
        f0 = 0;
    }
    if (a0)
        f0 = __wrap_strdup(a0);
}

int VITCPSocket2::Recv(char *a0, int a1, int *a2, int a3)
{
    if (f4C == -1)
        return -1;
    return sceInetRecv(&f10, fC, f4C, a0, a1, a2, a3);
}
