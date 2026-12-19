// SpellBlindingLight::run (unit main/SkillBlindingLight), on its own: the spell is declared only as far as run uses it.
#include "item.h"
#include "list.h"
#include "vec.h"

extern int frameNm;
void blockFree(void *p);

class GameObject {
public:
    char pad00[0x230];
    float health;               // 0x230
};

int gameAttackResolver(GameObject *victim, GameObject *attacker, float minDamage, float maxDamage, int kind, int a, int b,
                       int flagsArg, item::description *weapon, bool c);

class Skill {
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
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    GameObject *caster;         // 0x0C
    int rand;                   // 0x10
    int eRand();
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};

class SpellBlindingLight : public Spell {
public:
    int endFrame;               // 0x18: the frame the light fades
    GameObject *target;         // 0x1C
    void operator delete(void *p) { blockFree(p); }
    virtual ~SpellBlindingLight();
    virtual void run(Point3 p, short heading);
};

#ifdef NONMATCHING
// NONMATCHING: 106/108 aligned, same size: the inlined item::description constructor loads its -1 and its loop counter 3
// in the other order (the permuter found nothing).
// While the light lasts, the living caster deals the skill's second rank value to the blinded creature once a second
// (30 frames), up to 20% more; when it fades the spell deletes itself.
void SpellBlindingLight::run(Point3 p, short heading)
{
    if (frameNm < endFrame) {
        if (caster->health > 0.0f && frameNm % 30 == 0) {
            int dmg = skill->getRankValue(1, rank);
            item::description d;
            float lo = dmg;
            float r = (int)eRand() * 0.0000152587890625f;
            float t = lo * r;
            t *= 0.2f;
            float hi = lo + t;
            gameAttackResolver(caster, target, (float)(dmg / 2), hi * 0.5f, 100000, 0, 0, 0x40, &d, false);
        }
    } else {
        delete this;
    }
}
#endif
