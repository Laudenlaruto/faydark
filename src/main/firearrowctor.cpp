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
    at = p;
    l->castsFloorLight = 0;
    l->worldRadius = 96.0f;
    l->colB = 0x4C;
    l->radius = 96.0f;
    l->worldCol[2] = 0x4C;
    l->worldDirZ = 0.000108506938f;
    l->colG = 0x64;
    l->intensity = 0.000108506938f;
    l->worldCol[1] = 0x64;
    l->colR = 0x6D;
    l->worldDirW = 0.0f;
    l->worldCol[0] = 0x6D;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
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
