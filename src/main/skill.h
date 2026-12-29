// Spells and skills (main/SkillDiseaseWeapons). Layout is offset-exact for the fields touched so far.
#ifndef SKILL_H
#define SKILL_H

extern "C" {
}
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f,
              float g, float h);

class Creature;
class GameObject;
struct ListHead;
struct Point3;

#ifdef SKILL_CTORS              // skillsinit.cpp: the unit that has the skills
#define SKILL_CTOR(name) name();
#else
#define SKILL_CTOR(name)
#endif

// Player skills: the vptr sits at 0x60 (GCC 2 puts it at the first virtual declaration).
class Skill {
public:
    const char *name;       // 0x00: internal skill name
    int flags;                  // 0x04: bit 0 = may be used by a creature that is not under the player's control
    int kind;                   // 0x08: SkillSlot::kind takes it (see SkillHead in player.h)
    // 0x0E..0x5C: two sets of five ramps, each a level, a base value and what every rank adds, stored as columns. initRamps
    // fills the first set ramp by ramp, then the second. The fields of the other struct name the same words one by one.
    union {                         // (from 0x0C, so that its 4-byte alignment does not move it)
        struct {
            short pad0C;
            short rampLevel[5];     // 0x0E
            short rampBase[5];      // 0x18
            char pad22[2];
            float rampRate[5];      // 0x24
            short rampLevel2[5];        // 0x38
            short rampBase2[5];        // 0x42
            float rampRate2[4];        // 0x4C (the fifth, at 0x5C, is in Skill)
        };
        struct {
            short f0C;              // 0x0C: 0x1E for the player skills (highest rank?)
            short f0E;              // 0x0E
            union {
                unsigned seed;      // 0x10: LCG state for eRand()
                struct {
                    short f10;
                    short f12;
                };
            };
            short f14;              // 0x14
            short f16;              // 0x16
            short f18;              // 0x18
            short f1A;              // 0x1A
            short f1C;              // 0x1C
            short f1E;              // 0x1E
            short f20;              // 0x20
            char pad22_[2];
            float f24;              // 0x24
            float f28;              // 0x28
            float f2C;              // 0x2C
            float f30;              // 0x30
            float f34;              // 0x34
            short f38;              // 0x38
            short f3A;              // 0x3A
            short f3C;              // 0x3C
            short f3E;              // 0x3E
            short f40;              // 0x40
            short f42;              // 0x42
            short f44;              // 0x44
            short f46;              // 0x46
            short f48;              // 0x48
            char pad4A[2];
            float f4C;              // 0x4C
            float f50;              // 0x50
            float f54;              // 0x54
            float f58;              // 0x58
        };
    };
    Skill() {}
    Skill(int maxRank) { f0C = maxRank; }
    Skill(int maxRank, int v)
    {
        kind = v;
        f0C = maxRank;
    }
    Skill(int maxRank, char owned)
    {
        f0C = maxRank;
        flags = owned;
    }
    char pad5C[0x60 - 0x5C];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void getRange(float scale, int index, int rank, int flag, int *lo, int *hi);  // vtable slot 0x48
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
    virtual int vfn11(int index, int rank);             // vtable slot 0x60: the value for a creature
    virtual int getCasterValue(int index, int rank, GameObject *caster);   // vtable slot 0x68
    virtual void vfn13();
    virtual int getRank(int level, int flag);           // vtable slot 0x78
    virtual float getBaseValue(int level, int n);       // vtable slot 0x80
    int evaluateRampAtRank(int index, int rank, GameObject *who);
    int evaluateRampAtRank(int index, int rank, ListHead *who);
    // Damage range of a ramp: its value plus and minus the share spread of it (a random part of that if random).
    void getRampDamage(int index, int rank, float spread, int random, int *lo, int *hi);
    void getRankDescription(unsigned short *buf, int level);
};

class SkillDiseaseWeapons : public Skill { public: SkillDiseaseWeapons(); void initRamps(); };
class SkillPoisonWeapons : public Skill { public: SkillPoisonWeapons(); void initRamps(); };
class SkillHateBeam : public Skill { public: SkillHateBeam(); void initRamps(); };
class SkillBallOfHate : public Skill { public: SkillBallOfHate(); void initRamps(); };
class SkillDiseaseEffect : public Skill { public: SkillDiseaseEffect(); void initRamps(); };
class SkillHateEffect : public Skill { public: SkillHateEffect(); void initRamps(); };

class SkillDodge : public Skill {
public:
    SkillDodge();
    void initRamps();
    void getRankDescription(unsigned short *buf, int level);
    float getEnergyCost(int level);
    float getDeflectionChance(int level);
};

class SkillMinorHealing : public Skill {
public:
    SkillMinorHealing();
    int cast(int rank, Creature *c, Point3 at, short heading);
    void initRamps();
    void getRankDescription(unsigned short *buf, int level);
    float getEnergyCost(int level);
    int getLevelRequirement(int level);
};

class SkillArchery : public Skill {
public:
    SkillArchery();
    void initRamps();
    void getRankDescription(unsigned short *buf, int level);
    float getEnergyCost(int level);
    float getDamageScale(int level);
};

// Skills whose only decompiled members so far are the constant level requirement / energy cost.
class SkillShockOfFire : public Skill { public: SkillShockOfFire();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillFrostStorm : public Skill { public: SkillFrostStorm(); void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillBlessed : public Skill { public: SkillBlessed();void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillLightningWeapons : public Skill { public: SkillLightningWeapons();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillBlunt : public Skill { public: SKILL_CTOR(SkillBlunt) int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillSlashing : public Skill { public: SKILL_CTOR(SkillSlashing) int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillResistPoison : public Skill { public: SKILL_CTOR(SkillResistPoison) int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillPoisonRain : public Skill { public: SkillPoisonRain();void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading); void getRankDescription(unsigned short *buf, int level); int canCast(Creature *c); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillSummonSkeleton : public Skill { public: SkillSummonSkeleton();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillBash : public Skill { public: SkillBash();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillFireStorm : public Skill { public: SkillFireStorm(); void initRamps(); void getRankDescription(unsigned short *buf, int level);int canCast(Creature *c); int cast(int rank, Creature *c, Point3 at, short heading); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillConeOfFire : public Skill { public: SkillConeOfFire();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading); int canCast(Creature *c); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillRoot : public Skill { public: SkillRoot();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillCriticalHit : public Skill { public: SkillCriticalHit();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillRangerCriticalHit : public Skill { public: SkillRangerCriticalHit();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillRepulseUndead : public Skill { public: SkillRepulseUndead(); void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillDismissUndead : public Skill { public: SkillDismissUndead();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillColdWeapons : public Skill { public: SkillColdWeapons();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillCyclone : public Skill { public: SkillCyclone(); void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillShockOfFrost : public Skill { public: SkillShockOfFrost();void initRamps();void getRankDescription(unsigned short *buf, int level);int cast(int rank, Creature *c, Point3 at, short heading);int canCast(Creature *c); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillFireFlares : public Skill { public: SkillFireFlares();void getRankDescription(unsigned short *buf, int level);void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillHealing : public Skill { public: SkillHealing(); void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillShieldBash : public Skill { public: SkillShieldBash();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillDiseaseTrail : public Skill { public: SkillDiseaseTrail(); void initRamps(); void getRankDescription(unsigned short *buf, int level); int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillHammerOfWrath : public Skill { public: SkillHammerOfWrath();int cast(int rank, Creature *c, Point3 at, short heading);void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillDiseaseBolt : public Skill { public: SkillDiseaseBolt();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);int canCast(Creature *c); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillWizardBeam : public Skill { public: SkillWizardBeam();void initRamps(); void getRankDescription(unsigned short *buf, int level);int cast(int rank, Creature *c, Point3 at, short heading); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillRiposte : public Skill { public: SkillRiposte(); int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillHolyStrike : public Skill { public: SkillHolyStrike(); void initRamps(); void getRankDescription(unsigned short *buf, int level);int cast(int rank, Creature *c, Point3 at, short heading);int canCast(Creature *c); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillRegeneration : public Skill { public: SkillRegeneration(); int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); int getLevelRequirement(int level); int getSkillPointCost(int level); int getRegenAmount(int level); };
class SkillBlindingLight : public Skill { public: SkillBlindingLight(); void initRamps(); void getRankDescription(unsigned short *buf, int level); int cast(int rank, Creature *c, Point3 at, short heading);int canCast(Creature *c); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillDiseaseShield : public Skill { public: SkillDiseaseShield();void initRamps();void getRankDescription(unsigned short *buf, int level);int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillDarkness : public Skill { public: SkillDarkness();void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillUndeadShield : public Skill { public: SkillUndeadShield();void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); };
class SkillEntangle : public Skill { public: SkillEntangle();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillFireWeapons : public Skill { public: SkillFireWeapons();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); int getLevelRequirement(int level); int getSkillPointCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillClericRoot : public Skill { public: SkillClericRoot();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); int getLevelRequirement(int level); };
class SkillConvertEnemy : public Skill { public: SkillConvertEnemy();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level);
    void initRamps();
};
class SkillConvertUndead : public Skill { public: SkillConvertUndead();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillPoisonArrow : public Skill { public: SkillPoisonArrow(); void initRamps(); void getRankDescription(unsigned short *buf, int level); int cast(int rank, Creature *c, Point3 at, short heading); float getEnergyCost(int level); };
class SkillAncestralCall : public Skill { public: SkillAncestralCall(); void initRamps(); int cast(int rank, Creature *c, Point3 at, short heading); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillGroundPound : public Skill { public: SkillGroundPound();void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillMultiFire : public Skill { public: SkillMultiFire(); void initRamps();void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillShock : public Skill { public: SkillShock();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillHarmTouch : public Skill { public: int cast(int rank, Creature *c, Point3 at, short heading);void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level);
    void initRamps();
    SkillHarmTouch();
};
class SkillCharge : public Skill { public: SkillCharge();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading);float getEnergyCost(int level); void getRankDescription(unsigned short *buf, int level); };
class SkillHolyShield : public Skill { public: SkillHolyShield();int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillFireArrow : public Skill { public: SkillFireArrow(); int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillExplodeArrow : public Skill { public: SkillExplodeArrow();void initRamps();void getRankDescription(unsigned short *buf, int level);int cast(int rank, Creature *c, Point3 at, short heading); float getEnergyCost(int level); };
class SkillColdArrow : public Skill { public: SkillColdArrow(); int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };
class SkillLifeTap : public Skill { public: SkillLifeTap(); int cast(int rank, Creature *c, Point3 at, short heading); void initRamps(); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); float getChance(int level); int getAmount(int level); };
class SkillConeOfFrost : public Skill { public: SkillConeOfFrost();void initRamps();int cast(int rank, Creature *c, Point3 at, short heading); void getRankDescription(unsigned short *buf, int level); float getEnergyCost(int level); };

unsigned short *getEnemyWord(int count);  // "enemy" / "enemies" (skill.cpp)

#endif
