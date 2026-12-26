// Small members of srs/VIUDPSocket. The class is partial: only the members these functions touch.

class VIUDPSocket {
public:
    int IsConnected();

    char pad0[0x44 - 0x0];
    int f44;
};

int VIUDPSocket::IsConnected()
{
    return ~f44 != 0;
}
