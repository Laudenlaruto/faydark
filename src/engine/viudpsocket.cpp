// srs/VIUDPSocket.

extern "C" void *__wrap_memalign(int align, int size);
extern "C" int sceLibnetInitialize(void *data, int a, int b, int c);

class VIUDPSocket {
public:
    VIUDPSocket(int port);
    int port;
    void *buffer;
    char unknown8[0x44 - 8];
    int socket;
};

VIUDPSocket::VIUDPSocket(int p)
{
    port = p;
    socket = -1;
    buffer = __wrap_memalign(0x40, 0x5000);
    sceLibnetInitialize(unknown8, 0x800, 0x2000, 0x20);
}
