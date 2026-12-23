// FireArrowProjectile::FireArrowProjectile (main/FireArrowProjectile), on its own like explodearrowctor.cpp.
#include "gameobject.h"
#include "creature.h"
#include "light.h"

void objectAddToRunList(GameObject *o);
void *lumpFindResource(char *, char *);
extern char D_00486260[];
extern char D_004781B0[];

class FireArrowSkill {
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
    virtual int getRankValue(int index, int rank, GameObject *caster);     // vtable slot 0x58
};

#include "lightset.h"

#ifdef NONMATCHING
class FireArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    int f5C;
    int f60;
    short heading;              // 0x64
    int f68;
    int level;                  // 0x6C
    Light light;                // 0x70
    Point3 at;                  // 0xA0
    FireArrowSkill *skill;      // 0xAC
    FireArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

// NONMATCHING draft (not yet compared): an orange light rides on the arrow, which flies at the speed the skill gives it
// along its heading.
FireArrowProjectile::FireArrowProjectile(Point3 p, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(p, caster, 0)
{
    Light *l = &light;
    lightSet(l, p, 109, 100, 76, 0, 96.0f, 0.0f);
    skill = (FireArrowSkill *)sk;
    heading = h;
    level = lvl;
    radius = skill->getRankValue(2, lvl, 0);
    float factor = (float)skill->getRankValue(1, level, (GameObject *)skill);
    vx = icos(heading) * factor;
    vy = isin(heading) * factor;
    f5C = 0;
    f68 = 0;
    f60 = 0;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486260, D_004781B0), this, 1.0f);
}
#endif
