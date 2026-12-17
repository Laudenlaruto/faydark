// The Harm Touch spell (main/SkillHarmTouch).
#include "creature.h"


class SpellHarmTouch : public Spell {
public:
    float timer;                // 0x18: seconds left
    virtual void run(Point3 p, short heading);
};

#ifdef NONMATCHING
// Counts the timer down, glowing the caster brighter the more time is left; ends the spell at zero.
void SpellHarmTouch::run(Point3 p, short heading)
{
    float t = timer - 0.016666666f;
    timer = t;
    if (t < 0.0f) {
        delete this;
    } else {
        Creature *c = (Creature *)caster;
        c->glow.a = 0x71;
        int g = (int)(128.0f * (t <? 1.0f));
        c->glow.g2 = g;
        c->glow.g = g;
    }
}
#endif
