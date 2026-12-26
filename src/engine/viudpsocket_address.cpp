// VIUDPSocket::GetInetAddress.

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" int sceInetName2Address(void *cd, int nid, void *address, const char *name, int timeout, int retries,
                                   int flags);

class VIInetAddress {
public:
    char mData[0x10];
    int mValid;
};

class VIUDPSocket {
public:
    int GetInetAddress(VIInetAddress *address, const char *name, int timeout);

    int f0;
    int mNet;
    char mClient[0x100];
};

int VIUDPSocket::GetInetAddress(VIInetAddress *address, const char *name, int timeout)
{
    memset(address, 0, sizeof(*address));
    int result = sceInetName2Address(mClient, mNet, 0, (const char *)address, (int)name, timeout, 1);
    if (!result)
        address->mValid = 1;
    return result;
}
