// ColdArrowProjectile::ColdArrowProjectile (main/ColdArrowProjectile), on its own like firearrowctor.cpp.
#include "gameobject.h"
#include "creature.h"
#include "light.h"

void objectAddToRunList(GameObject *o);
void *lumpFindResource(char *, char *);
extern char D_00486270[];
extern char D_00478260[];

class ColdArrowSkill {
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

class ColdArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    float f5C;
    int f60;
    short heading;              // 0x64
    int level;                  // 0x68
    int f6C;
    Light light;                // 0x70
    ColdArrowSkill *skill;      // 0xAC
    ColdArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

ColdArrowProjectile::ColdArrowProjectile(Point3 p, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(p, caster, 0),
      light(p, 89, 89, 130, 0, 156.0f, 0.0f)
{
    skill = (ColdArrowSkill *)sk;
    heading = h;
    radius = 7.0f;
    level = lvl;
    float factor = (float)skill->getRankValue(1, level);
    vx = icos(heading) * factor;
    vy = isin(heading) * factor;
    f5C = 0.0f;
    f6C = 0;
    f60 = 0;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486270, D_00478260), this, 1.0f);
}
