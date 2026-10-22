// Spells and skills (main/SkillDiseaseWeapons). Layout is offset-exact for the fields touched so far.
#ifndef SKILL_H
#define SKILL_H

extern "C" {
}
unsigned short *textGetString(char *name);

class Spell {
public:
    char pad00[0x0E];
    short f0E;              // 0x0E
    unsigned seed;          // 0x10: LCG state for eRand()
    char pad14[4];
    short f18;              // 0x18
    char pad1A[0x24 - 0x1A];
    float f24;              // 0x24
    char pad28[0x38 - 0x28];
    short f38;              // 0x38
    char pad3A[0x42 - 0x3A];
    short f42;              // 0x42
    char pad44[0x4C - 0x44];
    float f4C;              // 0x4C

    unsigned eRand();
};

class SkillDiseaseWeapons : public Spell { public: void initRamps(); };
class SkillPoisonWeapons : public Spell { public: void initRamps(); };
class SkillHateBeam : public Spell { public: void initRamps(); };
class SkillBallOfHate : public Spell { public: void initRamps(); };
class SkillDiseaseEffect : public Spell { public: void initRamps(); };
class SkillHateEffect : public Spell { public: void initRamps(); };

unsigned short *getEnemyWord(int count);

#endif
