// VITCPSocket2: looking up the server and opening the connection. The class is partial.

struct sceInetAddress {
    int reserved;
    unsigned char data[12];
};

struct sceInetParam {
    int type;                   // 0x00: 1 for a stream
    int localPort;              // 0x04: -1 for any
    sceInetAddress remoteAddress;   // 0x08
    int remotePort;             // 0x18
    int reserved[9];
};

extern "C" {
int printf(const char *format, ...);
void *memset(void *to, int value, unsigned int size);
int sceInetName2Address(void *net, void *buffer, int flags, sceInetAddress *address, const char *name, int timeout, int retry);
int sceInetCreate(void *net, void *buffer, sceInetParam *parameters);
int sceInetOpen(void *net, void *buffer, int id, int timeout);
}

class VITCPSocket2 {
public:
    int Open();

    char *server;               // 0x00
    int port;                   // 0x04
    int open;                   // 0x08
    void *buffer;               // 0x0C
    char net[60];               // 0x10
    int id;                     // 0x4C
    sceInetAddress address;     // 0x50
    int hasAddress;             // 0x60: no name to look up
};

int VITCPSocket2::Open()
{
    sceInetParam parameters;
    printf("Socket open\n");
    memset(&parameters, 0, sizeof(parameters));
    parameters.type = 1;
    parameters.localPort = -1;
    printf("Socket open 2\n");
    if (hasAddress) {
        parameters.remoteAddress = address;
    } else {
        if (sceInetName2Address(net, buffer, 0, &parameters.remoteAddress, server, 5000, 1) != 0) {
            printf("DNS lookup failed\n");
            return -2;
        }
    }
    printf("Socket open 3\n");
    parameters.remotePort = port;
    id = sceInetCreate(net, buffer, &parameters);
    printf("Socket open 4\n");
    int result = sceInetOpen(net, buffer, id, 1);
    if (result != 0 && result != -500) {
        printf("sceInetOpen failed\n");
        return -3;
    }
    printf("Socket opened succesfully\n");
    printf("Socket open 6\n");
    open = 1;
    return 0;
}
