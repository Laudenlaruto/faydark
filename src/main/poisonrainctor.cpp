// PoisonRain::PoisonRain (unit main/SkillPoisonRain), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

void objectAddToRunList(GameObject *o);
void *blockAlloc(int size);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

class PoisonRainSkill {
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
    virtual int getValue(int index, int rank, void *caster);   // vtable slot 0x70
};

class PoisonRain : public GameObject {
public:
    int stop;                   // 0x4C: frame it ends
    float f50;                  // frames before it starts
    float radius;               // 0x54
    int f58;
    int rank;                   // 0x5C
    PoisonRainSkill *skill;     // 0x60
    ListHead f64;
    int sound;                  // 0x68
    PoisonRain(int rank, GameObject *owner, Point3 at, Skill *skill, AnimationHeader *anim);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 94/176 aligned, size 0x258 vs 0x2c0: retail passes two more floats (0.65, value+0.675) to LightEffect than its declaration takes.
// A poison cloud that spreads over a radius for a while, with a green light and an optional sound.
PoisonRain::PoisonRain(int r, GameObject *owner, Point3 at, Skill *sk, AnimationHeader *anim) : GameObject(at, 0, 0)
{
    flags |= 0x421B;
    rank = r;
    skill = (PoisonRainSkill *)sk;
    f64.first = 0;
    listOnewayLink(&f64, (ListHead *)owner, owner);
    radius = (float)(skill->getValue(1, rank, &f64) * 12);
    if ((owner->flags & 0x60) != 0x20)
        f50 = 0.0f;
    else
        f50 = 40.49999619f;
    stop = (int)f50 + skill->getValue(2, rank, &f64) * 0x3C;
    void *mem = blockAlloc(0xBC);
    if (mem) {
        Point3 p;
        p.x = at.x + 0.0f;
        p.y = at.y;
        p.z = at.z + 12.0f;
        new (mem) LightEffect(p, 0, 1, 0, 255.0f, 0, 100.0f, 0, 255.0f, 0, 100.0f, radius, radius * 2.0f);
    }
    f58 = skill->getValue(0, rank, &f64);
    sound = -1;
    if (anim)
        sound = soundPlaySequence(anim, this, 1.0f);
    objectAddToRunList(this);
}
#endif
