// MultiFireProjectile::MultiFireProjectile (main/SkillMultiFire), on its own like firearrowctor.cpp.
#include "gameobject.h"
#include "creature.h"
#include "particle.h"

void objectAddToRunList(GameObject *o);

class MultiFireSkill {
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
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual int getValue(int index, int rank, void *at);     // vtable slot 0x70
};

class MultiFireProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    int f5C;
    int f60;
    short heading;              // 0x64
    int rank;                   // 0x68
    int f6C;
    MultiFireSkill *skill;      // 0x70
    int trail;                  // 0x74
    MultiFireProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

// Flies at the speed the skill gives it along its heading, trailing a grey ribbon.
MultiFireProjectile::MultiFireProjectile(Point3 p, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(p, caster, 0)
{
    heading = h;
    radius = 8.0f;
    skill = (MultiFireSkill *)sk;
    rank = lvl;
    float factor = (float)skill->getValue(1, lvl, &owner);
    vx = icos(heading) * factor;
    vy = isin(heading) * factor;
    f5C = 0;
    f6C = 0;
    f60 = 0;
    trail = P_StartTrail(1, 0x7A, 0.1499999911f, 0, 0x80, 0x80, 0x80, 0x20);
    P_ExtendTrail(trail, pos);
    objectAddToRunList(this);
}
