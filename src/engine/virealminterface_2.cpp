// srs/VIRealmInterface.
#include "service/virealminterface.h"
#include "viwndgenericrenderer.h"

void VIRealmInterface::SetGameDescription(const char *text)
{
    strcpy(description, text);
    UpdateNumPlayers(numPlayers);
}

void VIRealmInterface::onTouchSession(unsigned int request, int result, void *context)
{
    if (result != 1)
        touchTime = VITimer::GetTime();
}

void VIRealmInterface::ShowGameDescription(int index)
{
    renderer->page->SetStringValue("HelpText", descriptions[index], false);
}
