// SpellHateEffect::run (main/Innoruuk). The constructor is in spellhateeffectctor.cpp.
#include "creature.h"
#include "item.h"

extern int frameNm;
void fxRunCreatureShock(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                        float scale, float drift, unsigned int color);

#include "skill.h"

// The hate spell on a creature: remembers its victim and the object that cast it, and ends after `seconds`.
class SpellHateEffect : public Spell {
public:
    ListHead target;            // 0x18
    ListHead source;            // 0x1C
    int endFrame;               // 0x20
    int seconds;                // 0x24
    int power;                  // 0x28
    Skill *hateSkill;           // 0x2C

    virtual void run(Point3 p, short heading);
};

// Shocks the victim in dark red every frame and hurts it twice a second for half the skill's value (plus a random bit).
void SpellHateEffect::run(Point3 p, short heading)
{
    if (frameNm < endFrame && source.first) {
        Creature *c = (Creature *)source.first->object;
        c->glow.r2 = 100;
        c->glow.g2 = 10;
        c->glow.pad = 20;
        c->glow.b2 = 0;
        fxRunCreatureShock(c->getModel(), &c->animation, c->pos, c->heading, &c->fx, 4.0f, c->speedScale, 0.0f,
                           0xFF000FDC);
        if (frameNm % 30 == 0) {
            item::description desc;
            float v = (float)hateSkill->vfn11(0, power);
            float r = (float)(int)eRand() * 1.52587890625e-05f;
            gameAttackResolver(c, 0, v * 0.5f, (v + v * r * 0.1999999881f) * 0.5f, 100000,
                               0, 0, 0x40, &desc, false);
        }
    } else {
        delete this;
    }
}
