// srs/VISpellEffectSystem.
#include "vilist.h"

class VISpellEffectSystem {
public:
    class VISpellEffectPbi : public VILNode {
    };
    void DeletePlayback(VISpellEffectPbi *playback);
    char unknown0[0x70];
    VILList freePlaybacks;
};

void VISpellEffectSystem::DeletePlayback(VISpellEffectPbi *playback)
{
    playback->Remove();
    freePlaybacks.AddTail(playback);
}
