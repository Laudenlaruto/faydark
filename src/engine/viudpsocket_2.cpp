// srs/VIUDPSocket.

extern "C" int sceInetAddress2String(void *context, int id, char *buffer, int size, void *address);
extern "C" int printf(const char *format, ...);

class VIInetAddress;

class VIUDPSocket {
public:
    int GetStringAddress(VIInetAddress *address, char *buffer);
    int port;
    int id;
    char context[1];
};

int VIUDPSocket::GetStringAddress(VIInetAddress *address, char *buffer)
{
    int result = sceInetAddress2String(context, id, buffer, 0x20, address);
    printf("My address: %s\n", buffer);
    return result;
}
