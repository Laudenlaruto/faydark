// srs/VINetworkStatus.

extern "C" void *memset(void *dest, int value, unsigned int size);

class VINetworkStatus {
public:
    VINetworkStatus();
    char f0[0x3C];
    int f3C;
    char f40[0x28];
    int f68;
};

VINetworkStatus::VINetworkStatus()
{
    memset(f0, 0, sizeof(f0));
    f3C = 0;
    memset(f40, 0, sizeof(f40));
    f68 = 0;
}
