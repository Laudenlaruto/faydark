// srs/VISpellEffectSystem: stopping a playback. Partial classes.

class VISpellEffectDriver {
public:
    ~VISpellEffectDriver();
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi {
        char unknown0[0x1C];
        unsigned char slot;             // 0x1C
        char unknown1D[3];
        VISpellEffectDriver *driver;    // 0x20
    };

    void Stop(int id);
    static int MaxActive() { return 24; }
    VISpellEffectPbi *Playback(int id);
    void DeletePlayback(VISpellEffectPbi *pb);

    int unknown0;
    int active[24];                     // 0x04
};

void VISpellEffectSystem::Stop(int id)
{
    VISpellEffectPbi *pb = Playback(id);
    if (pb) {
        if (pb->driver)
            delete pb->driver;
        active[pb->slot % MaxActive()] = 0;
        DeletePlayback(pb);
    }
}
