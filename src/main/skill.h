// Spells and skills (main/SkillDiseaseWeapons). Layout is offset-exact for the fields touched so far.
#ifndef SKILL_H
#define SKILL_H

extern "C" {
}
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f,
              float g, float h);

class Spell {
public:
    char pad00[0x0E];
    short f0E;              // 0x0E
    unsigned seed;          // 0x10: LCG state for eRand()
    char pad14[2];
    short f16;              // 0x16
    short f18;              // 0x18
    char pad1A[0x20 - 0x1A];
    short f20;              // 0x20
    char pad22[2];
    float f24;              // 0x24
    char pad28[0x34 - 0x28];
    float f34;              // 0x34
    short f38;              // 0x38
    char pad3A[0x42 - 0x3A];
    short f42;              // 0x42
    char pad44[0x4C - 0x44];
    float f4C;              // 0x4C

    unsigned eRand();
};

// Player skills: the vptr sits at 0x60 (GCC 2 puts it at the first virtual declaration).
class Skill : public Spell {
public:
    char pad50[0x60 - 0x50];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual int getRank(int level, int flag);           // vtable slot 0x78
    virtual float getBaseValue(int level, int n);       // vtable slot 0x80
};

class SkillDiseaseWeapons : public Spell { public: void initRamps(); };
class SkillPoisonWeapons : public Spell { public: void initRamps(); };
class SkillHateBeam : public Spell { public: void initRamps(); };
class SkillBallOfHate : public Spell { public: void initRamps(); };
class SkillDiseaseEffect : public Spell { public: void initRamps(); };
class SkillHateEffect : public Spell { public: void initRamps(); };

class SkillDodge : public Skill {
public:
    void initRamps();
    void getRankDescription(unsigned short *buf, int level);
    float getEnergyCost(int level);
    float getDeflectionChance(int level);
};

class SkillArchery : public Skill {
public:
    void initRamps();
    void getRankDescription(unsigned short *buf, int level);
    float getEnergyCost(int level);
    float getDamageScale(int level);
};

unsigned short *getEnemyWord(int count);

#endif
