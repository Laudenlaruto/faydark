// SkillBlessed (main/SkillBlessed).
#include "skill.h"

extern const float D_00482AE8;

// The fields are written through a volatile view (f18 is the one plain field): retail's store order survives only that way.
struct BlessedRampView {
    char p00[0xE];
    volatile short f0E, f10, f12, f14, f16;
    short f18;
    volatile short f1A, f1C, f1E, f20;
    char p22[2];
    volatile float f24;
    volatile int f28;
    volatile float f2C, f30, f34;
};

void SkillBlessed::initRamps()
{
    BlessedRampView *o = (BlessedRampView *)this;
    float a = 10.0f;
    float b = D_00482AE8;
    float c = 1.0f;
    int one = 1;
    o->f18 = 90;
    o->f34 = c;
    o->f24 = a;
    o->f1A = 30;
    o->f2C = b;
    o->f20 = one;
    o->f0E = one;
    o->f10 = one;
    o->f28 = 0;
    o->f12 = one;
    o->f1C = one;
    o->f16 = one;
}

// The running spell, as far as its skill lookups go: the slot it was cast from and the skill that scales it. (skill.h's
// Spell is the skill base, so the running spell is declared here by what it reads.)
class SpellBlessed {
public:
    signed char slot;           // 0x00
    char pad01[7];
    Skill *skill;               // 0x08
    int getRegenAmount();
};

int SpellBlessed::getRegenAmount()
{
    return skill->getRankValue(0, slot);
}
