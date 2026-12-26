// Small accessors of srs/VITCPSocket2. The classes are partial: only the members these functions touch.

struct sceInetPollFd;
extern "C" int sceInetPoll(void *, int, sceInetPollFd *, int, int);

class VITCPSocket2 {
public:
    int Poll(sceInetPollFd *a0, int a1, int a2);
    void SetPort(int a0);
    int IsConnected();
    int CanWrite();
    int CanRead();

    char pad0[0x4 - 0x0];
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
