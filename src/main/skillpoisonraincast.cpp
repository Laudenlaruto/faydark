// SkillPoisonRain::cast (unit main/SkillPoisonRain), on its own.
#include "skill.h"
#include "vec.h"

struct _worldHeader;
extern _worldHeader *world;
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
void *blockAlloc(int size);
float icos(int a);
float isin(int a);

inline void *operator new(unsigned int size, void *place) throw() { return place; }
class GameObject;
struct AnimationHeader;
class PoisonRain {
public:
    PoisonRain(int rank, GameObject *caster, Point3 at, Skill *skill, AnimationHeader *anim);
};

// The skill as cast reads it: the value for a creature sits at vtable slot 0x68.
class PoisonRainValue {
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
    virtual int getCasterValue(int index, int rank, Creature *c);   // vtable slot 0x68
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 74/81 aligned, same size 0x144: only the saved-register assignment of rank and caster is swapped.
// Drops a poison rain twelve steps ahead of the caster, on the ground there.
int SkillPoisonRain::cast(int rank, Creature *c, Point3 at, short heading)
{
    GameObject *caster = (GameObject *)c;
    float reach = ((PoisonRainValue *)this)->getCasterValue(1, rank, (Creature *)caster);
    Point3 o;
    o.x = icos(heading) * reach * 12.0f;
    float y = isin(heading) * reach * 12.0f;
    Point3 *op = &o;
    op->y = y;
    op->x += at.x;
    op->z = 0.0f;
    op->y += at.y;
    op->z += worldFindHeight(world, o, reach);
    op->z += 12.0f;
    new (blockAlloc(0x6C)) PoisonRain(rank, caster, o, this, 0);
    return 0;
}
#endif
