// Spells and skills (main/SkillDiseaseWeapons).
#include "skill.h"
#include "item.h"

extern const char D_00483EC8[];  // "enemy"
extern const char D_00483ED0[];  // "enemies"

unsigned short *getEnemyWord(int count)
{
    if (count == 1)
        return textGetString((char *)D_00483EC8);
    return textGetString((char *)D_00483ED0);
}

// The running spell (creature.h), declared here by what eRand reads.
class Spell {
public:
    char pad00[0x10];
    unsigned seed;          // 0x10: LCG state
    unsigned eRand();
};

unsigned Spell::eRand()
{
    seed = seed * 0x19660D + 0x3C6EF35F;
    return seed >> 16;
}

void SkillDiseaseWeapons::initRamps()
{
    f38 = 1;
    f42 = 4;
    f4C = 2.0f;
}

void SkillPoisonWeapons::initRamps()
{
    f38 = 1;
    f42 = 2;
    f4C = 2.0f;
}

void SkillHateBeam::initRamps()
{
    f38 = 1;
    f42 = 2;
    f4C = 2.0f;
}

void SkillBallOfHate::initRamps()
{
    f38 = 1;
    f42 = 2;
    f4C = 2.0f;
}

void SkillHateEffect::initRamps()
{
    f38 = 1;
    f42 = 2;
    f4C = 2.0f;
}

// Matched by the permuter farm (4 changed lines from the draft).
void SkillDiseaseEffect::initRamps() {
    f0E = 1;
    f24 = 1.0f;
    f4C = 1.0f;
    f38 = 1;
    f18 = 3;
    f42 = 1;
}

extern const char D_00463218[];  // "diseaseweapons"
extern const char D_00463228[];  // "poisonweapons"
extern const char D_00463238[];  // "hatebeam" (shared with Ball of Hate)
extern const char D_00463248[];  // "diseaseeffect"
extern const char D_00463258[];  // "hateeffect"

SkillDiseaseWeapons::SkillDiseaseWeapons() : Skill(30)
{
    name = D_00463218;
    f04 = 0;
    f08 = 0;
}

SkillPoisonWeapons::SkillPoisonWeapons() : Skill(30)
{
    name = D_00463228;
    f04 = 0;
    f08 = 0;
}

SkillHateBeam::SkillHateBeam() : Skill(30, 1)
{
    name = D_00463238;
    f04 = 0;
}

SkillBallOfHate::SkillBallOfHate() : Skill(30, 1)
{
    name = D_00463238;
    f04 = 0;
}

SkillDiseaseEffect::SkillDiseaseEffect() : Skill(30, 1)
{
    name = D_00463248;
    f04 = 0;
}

SkillHateEffect::SkillHateEffect() : Skill(30, 1)
{
    name = D_00463258;
    f04 = 0;
}


// The synchronised generator as a fraction in [0, 1).
static inline float syncFrand()
{
    return syncRand() * (1.0f / 65536.0f);
}

// Rounds half away from zero. The argument is evaluated twice.
#define ROUND(x) ((x) >= 0.0f ? (x) + 0.5f : (x) - 0.5f)

void Skill::getRampDamage(int index, int rank, float spread, int random, int *lo, int *hi)
{
    int value = getRankValue(index, rank);
    if (random) {
        *lo = (int)ROUND(value - value * syncFrand() * spread);
    } else {
        *lo = (int)ROUND(value - value * spread);
    }
    if (*lo <= 0) {
        *lo = 1;
    }
    if (random) {
        *hi = (int)ROUND(value + value * syncFrand() * spread);
    } else {
        *hi = (int)ROUND(value + value * spread);
    }
    if (*hi <= 0) {
        *hi = 1;
    }
}
