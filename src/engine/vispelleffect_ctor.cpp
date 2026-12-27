// VISpellEffect constructor.

class VIScene;
struct VISpellEvent;

// What the engine keeps users of: an id and how many there are.
struct VISpellEffectShare {
    int id;                     // 0x00
    int users;                  // 0x04
    VISpellEffectShare() { users = 0; id = 0; }
};

struct VISpellEventList {
    VIScene *scene;             // 0x00
    int count;                  // 0x04
    VISpellEvent *events;       // 0x08
    VISpellEventList() { scene = 0; count = 0; events = 0; }
};

class VISpellEffect : public VISpellEffectShare {
public:
    VISpellEffect();

    VIScene *scene;             // 0x08
    VISpellEventList fC;        // 0x0C
    VISpellEventList f18;       // 0x18
    VISpellEventList f24;       // 0x24
};

VISpellEffect::VISpellEffect()
{
    scene = 0;
}
