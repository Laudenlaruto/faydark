// Small accessors of srs/VITCPSocket2. The classes are partial: only the members these functions touch.

class VITCPSocket2 {
public:
    void SetPort(int a0);
    int IsConnected();
    int CanWrite();
    int CanRead();

    char pad0[0x4 - 0x0];
    int f4;
    int f8;
    char padC[0x4C - 0xC];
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
