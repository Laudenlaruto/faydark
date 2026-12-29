// VITCPSocket2 constructor and destructor.

extern "C" int printf(const char *, ...);
extern "C" void *__wrap_memalign(int, int);
extern "C" void free(void *);
extern "C" void sceLibnetInitialize(void *, int, int, int);
extern "C" void sceLibnetTerminate(void *);

struct sceInetAddress {
    int reserved;
    unsigned char data[12];
};

class VITCPSocket2 {
public:
    VITCPSocket2(sceInetAddress newAddress, int port);
    VITCPSocket2(const char *server, int port);
    ~VITCPSocket2();
    void SetServer(const char *server);
    void SetPort(int port);

    char *f0;
    int f4;
    int f8;
    void *fC;
    char f10[0x4C - 0x10];
    int f4C;
    sceInetAddress address;     // 0x50
    int f60;
};

VITCPSocket2::VITCPSocket2(const char *server, int port)
{
    f0 = 0;
    f4 = -1;
    f4C = -1;
    f8 = 0;
    printf("TCPSocket <%s:%i>\n");
    fC = __wrap_memalign(0x40, 0x800);
    sceLibnetInitialize(f10, 0x800, 0x2000, 0x20);
    SetServer(server);
    SetPort(port);
    f60 = 0;
}

VITCPSocket2::~VITCPSocket2()
{
    if (f0) {
        free(f0);
        f0 = 0;
    }
    if (fC) {
        free(fC);
        fC = 0;
        sceLibnetTerminate(f10);
    }
    f4 = -1;
    f4C = -1;
}

VITCPSocket2::VITCPSocket2(sceInetAddress newAddress, int port)
{
    address = newAddress;
    f60 = 1;
    f8 = 0;
    f4 = -1;
    f4C = -1;
    f0 = 0;
    fC = __wrap_memalign(0x40, 0x800);
    sceLibnetInitialize(f10, 0x800, 0x2000, 0x20);
    SetPort(port);
}
