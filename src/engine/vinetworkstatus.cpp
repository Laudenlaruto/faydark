// srs/VINetworkStatus.
#include "vinetworkstatus.h"

extern "C" void *memset(void *dest, int value, unsigned int size);

VINetworkStatus::VINetworkStatus()
{
    memset(net, 0, sizeof(net));
    buffer = 0;
    memset(interfaces, 0, sizeof(interfaces));
    interfaceCount = 0;
}
