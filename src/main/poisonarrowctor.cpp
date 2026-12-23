// PoisonArrowProjectile::PoisonArrowProjectile (main/SkillPoisonArrow), on its own like firearrowctor.cpp.
#include "gameobject.h"
#include "creature.h"
#include "light.h"

void objectAddToRunList(GameObject *o);
void *lumpFindResource(char *, char *);
extern char D_00486280[];
extern char D_00478328[];

class PoisonArrowSkill {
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
};

#include "lightset.h"

#ifdef NONMATCHING
class PoisonArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    int f5C;
    int f60;
    short heading;              // 0x64
    int rank;                   // 0x68
    int f6C;
    Light light;                // 0x70
    Point3 at;                  // 0xA0
    PoisonArrowSkill *skill;    // 0xAC
    PoisonArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

// NONMATCHING draft (not yet compared): a green light rides on the arrow, which flies at the speed the skill gives it
// along its heading.
PoisonArrowProjectile::PoisonArrowProjectile(Point3 p, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(p, caster, 0)
{
    Light *l = &light;
    lightSet(l, p, 60, 132, 68, 0, 1.2e+2f, 0.0f);
    skill = (PoisonArrowSkill *)sk;
    heading = h;
    radius = 5.0f;
    rank = lvl;
    float factor = (float)skill->getRankValue(1, lvl);
    vx = icos(heading) * factor;
    f5C = 0;
    f6C = 0;
    f60 = 0;
    vy = isin(heading) * factor;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486280, D_00478328), this, 1.0f);
}
#endif
