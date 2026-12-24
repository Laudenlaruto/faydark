// ExplodeArrowProjectile::ExplodeArrowProjectile (main/ExplodeArrowProjectile), on its own.
#include "gameobject.h"

void objectAddToRunList(GameObject *o);
void *lumpFindResource(char *, char *);
extern char D_004862A0[];
extern char D_004784A0[];

class Skill;

class ExplodeArrowSkill {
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
    virtual int getRankValue(int index, int rank);     // vtable slot 0x58
    virtual void vfn11();
    virtual int getValue(int index, int rank, GameObject *who); // 0x68
};

class ExplodeArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    int f5C;
    int done;                   // 0x60
    short heading;              // 0x64
    int level;                  // 0x68
    int f6C;
    ExplodeArrowSkill *skill;   // 0x70
    ExplodeArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

// Flies at the speed the skill gives it along its heading (a plain launch sound at the start).
ExplodeArrowProjectile::ExplodeArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(at, caster, 0)
{
    skill = (ExplodeArrowSkill *)sk;
    heading = h;
    radius = 8.0f;
    level = lvl;
    float factor = (float)skill->getValue(1, level, (GameObject *)f4C.first->object);
    vx = icos(heading) * factor;
    vy = isin(heading) * factor;
    f5C = 0;
    f6C = 0;
    done = 0;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862A0, D_004784A0), this, 1.0f);
}
