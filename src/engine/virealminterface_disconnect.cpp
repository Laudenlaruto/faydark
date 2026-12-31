// VIRealmInterface: connection lost.
#include "service/virealminterface.h"

void VIRealmInterface::onDisconnect()
{
    connected = 0;
    printf("Disconnected from realm interface\n");
}
