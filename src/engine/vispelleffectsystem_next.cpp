// VISpellEffectSystem playback list step.
struct VISpellEffectPbNode {
    int active;
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi {
        VISpellEffectPbNode *next;
    };
    VISpellEffectPbNode *NextPlayback(VISpellEffectPbi *p);
};

VISpellEffectPbNode *VISpellEffectSystem::NextPlayback(VISpellEffectPbi *p)
{
    VISpellEffectPbNode *n = p->next;
    return n->active ? n : 0;
}
