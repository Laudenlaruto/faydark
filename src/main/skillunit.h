// Skill and the skills that belong to the unit with the table of the skills (skill.cpp), as that unit has them: the member
// functions of Skill and of the three plain skills stand in the class. No file is the home of such a class, so the first one that
// needs its vtable has all of them, out of line, behind its own code (0x3131B8 to 0x313D1F). skill.h, which includes this for
// skill.cpp only, has a stand-in with other names for the rest of the skills' files.
#include "item.h"

struct RampObject { char pad[0xC]; unsigned int flags; };
struct RampNode { char pad[0xC]; RampObject *object; };
void ustrcpy(unsigned short *dst, unsigned short *src);
void *lumpFindResource(char *lump, char *tex);

// The synchronised generator as a fraction in [0, 1).
static inline float syncFrand()
{
    return syncRand() * (1.0f / 65536.0f);
}

// Rounds half away from zero. The argument is evaluated twice.
#define ROUND(x) ((x) >= 0.0f ? (x) + 0.5f : (x) - 0.5f)

// The vptr sits at 0x60 (GCC 2 puts it at the first virtual declaration).
class Skill {
public:
    const char *name;       // 0x00: internal skill name
    int flags;                  // 0x04: bit 0 = may be used by a creature that is not under the player's control
    int kind;                   // 0x08: SkillSlot::kind takes it (see SkillHead in player.h)
    short maxRank;              // 0x0C
    // Two sets of five ramps, for players and for creatures, each a level, a base value and what every rank adds, stored as columns.
    short rampLevel[5];         // 0x0E
    short rampBase[5];          // 0x18
    float rampRate[5];          // 0x24
    short rampLevel2[5];        // 0x38
    short rampBase2[5];         // 0x42
    float rampRate2[5];         // 0x4C
    Skill() {}
    Skill(int rank) { maxRank = rank; }
    Skill(int rank, int v)
    {
        kind = v;
        maxRank = rank;
    }
    Skill(int rank, char owned)
    {
        maxRank = rank;
        flags = owned;
    }
    virtual int canCast(Creature *c) { return 1; }
    virtual int cast(int rank, Creature *c, Point3 at, short heading) { return 0; }
    virtual int piggyBackCast(int rank, Creature *c, Point3 at, short heading) { return 0; }
    virtual void getRankDescription(unsigned short *buf, int level) { ustrcpy(buf, textGetString("no")); }
    virtual int getSkillPointCost(int level) { return level; }
    virtual int getLevelRequirement(int level) { return 0; }
    virtual float getEnergyCost(int level) { return 1.0f; }
    virtual void *getIcon() { return lumpFindResource("icons.lmp", "icblank.tex"); }
    // Damage range of a ramp: its value plus and minus the share spread of it (a random part of that if random).
    virtual void getRampDamage(int index, int rank, float spread, int random, int *lo, int *hi)
    {
        int value = evaluateRampAtRank(index, rank);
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
    // Gives every ramp the default: from rank 0, one plus twice the rank.
    virtual void initRamps()
    {
        for (int i = 0; i < 5; i++) {
            rampLevel[i] = 0;
            rampBase[i] = 1;
            rampRate[i] = 2.0f;
        }
    }
    // The rounded value of a ramp at a rank: nothing below its threshold.
    virtual int evaluateRampAtRank(int index, int rank)
    {
        if (rank == 0)
            return 0;
        if (rank < rampLevel[index])
            return 0;
        return (int)ROUND((float)rampBase[index] + rampRate[index] * (float)(rank - rampLevel[index]));
    }
    virtual int evaluateCreatureRampAtRank(int index, int rank)
    {
        if (rank == 0)
            return 0;
        if (rank < rampLevel2[index])
            return 0;
        return (int)ROUND((float)rampBase2[index] + rampRate2[index] * (float)(rank - rampLevel2[index]));
    }
    // The value of a ramp for a player-flagged object, otherwise the creature's.
    virtual int evaluateRampAtRank(int index, int rank, GameObject *who)
    {
        if (who && (((RampObject *)who)->flags & 0x40))
            return evaluateRampAtRank(index, rank);
        return evaluateCreatureRampAtRank(index, rank);
    }
    // The same, judged by the first object of a list.
    virtual int evaluateRampAtRank(int index, int rank, ListHead *who)
    {
        RampNode *n = *(RampNode **)who;
        if (n && (n->object->flags & 0x40))
            return evaluateRampAtRank(index, rank);
        return evaluateCreatureRampAtRank(index, rank);
    }
    virtual int tweekRank(int level, int flag) { return level; }
    // The fourth value of the skill at its current rank, as a float.
    virtual float energyCostRamp4(int level, int rank) { return (float)evaluateRampAtRank(4, tweekRank(level, rank)); }
};

class SkillDiseaseEffect : public Skill { public: SkillDiseaseEffect(); void initRamps(); };
class SkillDiseaseWeapons : public Skill { public: SkillDiseaseWeapons(); void initRamps(); };
class SkillPoisonWeapons : public Skill { public: SkillPoisonWeapons(); void initRamps(); };
class SkillHateBeam : public Skill { public: SkillHateBeam(); void initRamps(); };
class SkillBallOfHate : public Skill { public: SkillBallOfHate(); void initRamps(); };
class SkillHateEffect : public Skill { public: SkillHateEffect(); void initRamps(); };

class SkillBlunt : public Skill {
public:
    SkillBlunt() : Skill(30, 3) { name = "Blunt"; flags = 0; }
    virtual void getRankDescription(unsigned short *buf, int level)
    {
        int v = 0;
        if (level > 0)
            v = level * 5 + 10;
        usprintf(buf, textGetString("BluntDesc"), (float)v, 0, 0, 0, 0, 0, 0, 0);
    }
    virtual int getSkillPointCost(int level) { return level; }
    virtual int getLevelRequirement(int level) { return level * 4; }
};
class SkillSlashing : public Skill {
public:
    SkillSlashing() : Skill(30, 3) { name = "Slashing"; flags = 0; }
    virtual void getRankDescription(unsigned short *buf, int level)
    {
        int v = 0;
        if (level > 0)
            v = level * 5 + 10;
        usprintf(buf, textGetString("SlashingDesc"), (float)v, 0, 0, 0, 0, 0, 0, 0);
    }
    virtual int getSkillPointCost(int level) { return level; }
    virtual int getLevelRequirement(int level) { return level * 4; }
};
class SkillResistPoison : public Skill {
public:
    SkillResistPoison() : Skill(30, 3) { name = "resistpoison"; flags = 0; }
    virtual void getRankDescription(unsigned short *buf, int level)
    {
        usprintf(buf, textGetString("damagePerSecond"), (float)(level * 5), 0, 0, 0, 0, 0, 0, 0);
    }
    virtual int getSkillPointCost(int level) { return level; }
    virtual int getLevelRequirement(int level) { return level * 4; }
};
