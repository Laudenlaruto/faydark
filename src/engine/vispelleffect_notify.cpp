// VISpellEffectSystem::NotifyActorWasDestroyed.

class VISpellEffectDriver {
public:
    void NotifyActorWasDestroyed(int actor);
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi {
        char pad0[0x20];
        VISpellEffectDriver *mDriver;
    };

    VISpellEffectPbi *FirstPlayback();
    VISpellEffectPbi *NextPlayback(VISpellEffectPbi *playback);
    void NotifyActorWasDestroyed(int actor);
};

void VISpellEffectSystem::NotifyActorWasDestroyed(int actor)
{
    for (VISpellEffectPbi *playback = FirstPlayback(); playback; playback = NextPlayback(playback)) {
        if (playback->mDriver)
            playback->mDriver->NotifyActorWasDestroyed(actor);
    }
}
