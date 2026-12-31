// VIRealmInterface::notifyGameDiscovered.
#include "service/virealminterface.h"

void VIRealmInterface::notifyGameDiscovered(const char *ip, int port)
{
    printf("VIRealmInterface::notifyGameDiscovered(%s, %i)\n", ip, port);
    strcpy(g_localIp, ip);
    g_localPort = port;
    strcpy(hostIp, ip);
    hostPort = port;
    state = REALM_HOST;
    socket.GetInetAddress(&discovered, g_localIp, 1000);
}
