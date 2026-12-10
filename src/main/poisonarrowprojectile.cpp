// PoisonArrowProjectile (main/SkillPoisonArrow's projectile).
#include "gameobject.h"

// skill.h clashes with creature.h (both define Spell): a stand-in with the one virtual used.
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
};

extern ParticleDef poisonPoof;
extern char D_00486280[];
extern char D_00478340[];

class PoisonArrowProjectile : public Projectile {
public:
    char pad54[0x60 - 0x54];
    int done;                   // 0x60
    char pad64[0x68 - 0x64];
    int rank;                   // 0x68
    char pad6C[0xAC - 0x6C];
    Skill *skill;               // 0xAC
    void terminate(int hit);
};

// Ends the arrow once: a ring of poison particles, a gas cloud scaled by the skill's rank and a sound.
void PoisonArrowProjectile::terminate(int hit)
{
    if (done)
        return;
    Point3 v;
    *(int *)&v.z = 0;
    for (int i = 0; i <= 0xFFFF; i += 0x135) {
        v.x = icos(i) * 9.0f;
        v.y = isin(i) * 9.0f;
        P_AddParticle(&poisonPoof, &pos, &v, 0.0f);
    }
    if (f4C.first) {
        void *n = blockAlloc(0x70);
        if (n) {
            int a = skill->getRankValue(2, rank) * 12;
            int b = skill->getRankValue(3, rank) * 60;
            new (n) poisonGasSpell(pos, b, a, 0, (GameObject *)f4C.first->object, 5);
        }
    }
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486280, D_00478340), this, 1.0f);
    objectAddToDeleteList(this);
    done = 1;
}
