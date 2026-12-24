// SpellHarmTouch::run (main/SpellHarmTouch).
#include "creature.h"
#include "vec.h"

class SpellHarmTouch : public Spell {
public:
    float left;                 // 0x18: seconds the glow lasts
    void run(Point3 p, short heading);
};

// Near miss: 33/42 aligned, same size. Retail emits min.s with 1.0f as the first
// operand and loads 128.0f before it; ternary, <? and inline forms all gave ours.
#ifdef NONMATCHING
void SpellHarmTouch::run(Point3 p, short heading)
{
    left -= 0.01666666567f;
    if (left < 0.0f) {
        delete this;
    } else {
        float t = 1.0f < left ? 1.0f : left;
        ((Creature *)caster)->glow.a = 0x71;
        int v = (int)(t * 128.0f);
        ((Creature *)caster)->glow.g = v;
        ((Creature *)caster)->glow.g2 = v;
    }
}
#endif
