// srs/VISpellEffectSystem.

class VILNode;

class VILList {
public:
    VILNode *RemHead();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

class VISpellEffectSystem {
public:
    VILNode *NewPlayback();
    char unknown0[0x64];
    VILList used;
    VILList free;
};

VILNode *VISpellEffectSystem::NewPlayback()
{
    VILNode *node = free.RemHead();
    if (node)
        used.AddTail(node);
    return node;
}
