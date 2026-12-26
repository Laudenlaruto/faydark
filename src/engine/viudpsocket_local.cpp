// VIUDPSocket::GetLocalAddress.

extern "C" void *memset(void *s, int c, unsigned int n);

struct VIInetAddress {
    char address[0x10];
    int valid;
};

extern "C" int sceLibnetWaitGetAddress(void *client, int interfaceId, int *ids, int count, VIInetAddress *address, int flags);

class VIUDPSocket {
public:
    int GetLocalAddress(VIInetAddress *address);

    int f0;
    int mInterface;
    char mClient[0x10];
};

int VIUDPSocket::GetLocalAddress(VIInetAddress *address)
{
    int ids[4];

    memset(address, 0, sizeof(VIInetAddress));
    int result = sceLibnetWaitGetAddress(mClient, mInterface, ids, 1, address, 2);
    if (result == 0) {
        address->valid = 1;
    }
    return result;
}
