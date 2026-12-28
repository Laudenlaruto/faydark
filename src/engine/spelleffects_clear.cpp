// VISpellEffectSystem: Clear. The classes are partial.

class VIDictionary;

class VIScene {
public:
    char pad0[19352];
    VIDictionary *dictionary;   // 0x4B98
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi {
        char pad0[28];
        int id;                 // 0x1C
    };

    int Clear();
    VISpellEffectPbi *FirstPlayback();
    VISpellEffectPbi *NextPlayback(VISpellEffectPbi *playback);
    int Stop(int id);
    int ReleaseAllSpellEffects(VIDictionary &dictionary);

    VIScene *scene;             // 0x000
    char pad4[1092 - 4];
    int ready;                  // 0x444
    char pad448[1104 - 1096];
    int f1104;                  // 0x450
};

int VISpellEffectSystem::Clear()
{
    if (ready) {
        VISpellEffectPbi *playback = FirstPlayback();
        while (playback) {
            VISpellEffectPbi *next = NextPlayback(playback);
            Stop(playback->id);
            playback = next;
        }
        ReleaseAllSpellEffects(*scene->dictionary);
        ready = 0;
    }
    f1104 = 0;
    return 0;
}
