// VISpellEffectSystem::NotifyActorWasDestroyed.
#include "vispelleffect.h"

void VISpellEffectSystem::NotifyActorWasDestroyed(int actor)
{
    for (VISpellEffectPbi *playback = FirstPlayback(); playback; playback = NextPlayback(playback)) {
        if (playback->driver)
            playback->driver->NotifyActorWasDestroyed(actor);
    }
}
