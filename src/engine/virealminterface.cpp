// VIRealmInterface: small members.
#include "service/virealminterface.h"

unsigned short *VIRealmInterface::GetSessionId()
{
    return sessionId;
}

void VIRealmInterface::onUpdateGameData(unsigned int request, int result, void *context)
{
}

void VIRealmInterface::SetGameName(const char *name)
{
    snprintf(gameName, sizeof(gameName), name);
}
