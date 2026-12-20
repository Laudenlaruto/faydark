// PoisonRain: the cloud SkillPoisonRain casts (unit main/SkillPoisonRain).
#ifndef POISONRAIN_H
#define POISONRAIN_H

#include "gameobject.h"
#include "creature.h"
#include "list.h"

void objectAddToRunList(GameObject *o);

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
    int start;                  // 0x50: frame it starts
    float radius;               // 0x54
    int f58;                    // damage
    int rank;                   // 0x5C
    PoisonRainSkill *skill;     // 0x60
    ListHead f64;               // the owner
    int sound;                  // 0x68

    PoisonRain(int rank, GameObject *owner, Point3 at, Skill *skill, AnimationHeader *anim);
    void msg_run();
};

#endif
