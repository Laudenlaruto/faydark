// srs/VISpellEffectSystem.

class VILNode {
public:
    VILNode();
    void Remove();
    char unknown0[0x10];
};

class VILList {
public:
    VILList();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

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
