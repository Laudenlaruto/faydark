// VIRealmInterface::notifyGameDiscovered.

extern "C" int printf(const char *, ...);
extern "C" char *strcpy(char *, const char *);

extern char g_localIp[];
extern int g_localPort[];

class VIInetAddress;

class VIUDPSocket {
public:
    int GetInetAddress(VIInetAddress *address, const char *host, int port);

    int f0;
};

class VIRealmInterface {
public:
    void notifyGameDiscovered(const char *ip, int port);

    char pad0[0x92C];
    char mIp[0x400];
    int mPort;
    char padD30[0x14];
    VIUDPSocket mSocket;
    char padD48[0x44];
    int mState;
    char padD90[0x947C - 0xD90];
    char mAddress[0x10];
};

void VIRealmInterface::notifyGameDiscovered(const char *ip, int port)
{
    printf("VIRealmInterface::notifyGameDiscovered(%s, %i)\n", ip, port);
    strcpy(g_localIp, ip);
    g_localPort[0] = port;
    strcpy(mIp, ip);
    mPort = port;
    mState = 2;
    mSocket.GetInetAddress((VIInetAddress *)mAddress, g_localIp, 1000);
}
