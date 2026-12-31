// VIRealmInterface: the client left the game.
#include "service/virealminterface.h"

void VIRealmInterface::clientLeaveGame()
{
    state = REALM_IDLE;
    Reset();
}
