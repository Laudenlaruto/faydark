// Spells and skills (main/SkillDiseaseWeapons).
#include "skill.h"

extern const char D_00483EC8[];  // "enemy"
extern const char D_00483ED0[];  // "enemies"

unsigned short *getEnemyWord(int count)
{
    if (count == 1)
        return textGetString((char *)D_00483EC8);
    return textGetString((char *)D_00483ED0);
}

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

