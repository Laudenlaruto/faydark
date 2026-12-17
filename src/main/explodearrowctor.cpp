// ExplodeArrowProjectile::ExplodeArrowProjectile (main/ExplodeArrowProjectile), on its own.
#include "gameobject.h"

void objectAddToRunList(GameObject *o);
void *lumpFindResource(char *, char *);
extern char D_004862A0[];
extern char D_004784A0[];

class Skill;

struct SkillSlot {
    short delta;
    short pad;
    int (*fn)(void *, int, int, int);
};

#ifdef NONMATCHING
class ExplodeArrowProjectile : public Projectile {
public:
    float vx;                   // 0x54
    float vy;                   // 0x58
    int f5C;
    int done;                   // 0x60
    short heading;              // 0x64
    int level;                  // 0x68
    int f6C;
    Skill *skill;               // 0x70
    ExplodeArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk);
};

// 64/74 aligned (size equal): retail stores heading and the vtable first and loads the skill vtable before the owner; ours schedules them later.
// Flies at the speed the skill gives it along its heading (a plain launch sound at the start).
ExplodeArrowProjectile::ExplodeArrowProjectile(Point3 at, short h, GameObject *caster, int lvl, Skill *sk)
    : Projectile(at, caster, 0)
{
    heading = h;
    int c = *(int *)(*(char **)&f4C + 0xC);
    radius = 8.0f;
    SkillSlot *e = (SkillSlot *)(*(char **)((char *)sk + 0x60) + 0x68);


    skill = sk;
    level = lvl;
    float factor = (float)e->fn((char *)sk + e->delta, 1, lvl, c);
    vx = icos(heading) * factor;
    vy = isin(heading) * factor;
    f5C = 0;
    f6C = 0;
    done = 0;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862A0, D_004784A0), this, 1.0f);
}
#endif
