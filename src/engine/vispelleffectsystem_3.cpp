// srs/VISpellEffectSystem.

struct VISpellEffectPlayback {
    char unknown0[0x1C];
    int id;
};

class VISpellEffectSystem {
public:
    VISpellEffectPlayback *Playback(int id);
    int count;
    VISpellEffectPlayback *playbacks[24];
};

VISpellEffectPlayback *VISpellEffectSystem::Playback(int id)
{
    VISpellEffectPlayback *playback = playbacks[(id & 0xFF) % 24];
    if (playback && playback->id == id)
        return playback;
    return 0;
}
