// VIRealmInterface::onGetGame: the answer to a search for a private game.
#include "service/virealminterface.h"
#include "viuitextscroll.h"         // the compiler's choice in onGetGame depends on how much it has read before
#include "viwndgenericrenderer.h"

static inline String Narrow(const WString &text)
{
    String narrow;
    narrow.resize(text.length());
    int i = 0;
    WString::const_iterator end = text.end();
    for (WString::const_iterator c = text.begin(); c != end; ++c)
        narrow[i++] = *c;
    return narrow;
}

void VIRealmInterface::onGetGame(int request, int result, const unsigned short *host, const unsigned short *name, int newGame, void *context)
{
    printf("VIRealmInterface::onGetGame(%i, %i)\n", request, result);
    if (result == 0) {
        renderer->AddPage("data/ui/GameClnt.xml");
        game = newGame;
        char *copy = __wrap_strdup(Narrow(WString(host)).c_str());
        char *colon = strstr(copy, ":");
        if (colon) {
            *colon = 0;
            hostPort = atoi(colon + 1);
            snprintf(hostIp, 1023, copy);
        }
        free(copy);
        doClientDiscovery(sessionId, game, 0, 0);
        renderer->GetCurrentPage()->SetStringValue("ServerStatus", VIWnd::mUI->GetString(1839), true);
        renderer->GetCurrentPage()->SetStringValue("GameName", gameName, false);
        renderer->GetDialog()->Hide();
    } else if (result == 1) {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1861), false);
    } else {
        renderer->GetDialog()->SetText(VIWnd::mUI->GetString(1853), false);
    }
}
