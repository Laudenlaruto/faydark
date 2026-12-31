// VIRealmInterface: the numbers of players.
#include "service/virealminterface.h"
#include "viwndgenericrenderer.h"

void VIRealmInterface::onGetRealmStats(unsigned int request, int result, unsigned int players, unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f, unsigned int g, void *context)
{
    printf("VIRealmInterface::onGetRealmStats(%i, %i)\n", request, result);
    if (result == 0) {
        char text[32];
        sprintf(text, "%i", players);
        renderer->page->SetStringValue("PlayersConnected", text, false);
    }
}
