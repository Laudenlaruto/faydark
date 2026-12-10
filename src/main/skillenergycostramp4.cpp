// Skill::energyCostRamp4 (main/Skill): the fourth value of the skill at its current rank, as a float. A local Skill stand-in keeps
// skill.h (and its clash with creature.h's Spell) out of this unit.
class Skill {
public:
    char pad00[0x60];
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
    virtual int getRankValue(int index, int rank);
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual int currentRank();
    float energyCostRamp4(int level, int rank);
};

float Skill::energyCostRamp4(int level, int rank)
{
    return (float)getRankValue(4, currentRank());
}
