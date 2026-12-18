// SpellLightningWeapons::run (unit main/SkillLightningWeapons). Like skillspellruns.cpp it includes creature.h, which owns
// Spell, so the spell is declared here by what it defines; rank and skill (0x00, 0x08) are read through accessors.
#include "creature.h"
#include "net.h"
#include "player.h"
#include "vec.h"

extern int frameNm;
void fxRunCreatureShock(_modelHeader *model, AnimationState *anim, Point3 at, short heading, FxCreatureState *state, float f0,
                        float scale, float drift, unsigned int color);

// The player skill, as far as a spell reads it: the vptr sits at 0x60.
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

class SpellLightningWeapons : public Spell {
public:
    int f18;                    // 0x18: the frame the spell ends on
    int f1C;                    // 0x1C: radius the players are shocked in (0: only the caster)
    int f20;                    // 0x20: the frame the caster stops shocking on
    void run(Point3 p, short heading);
    Skill *getSkill() { return *(Skill **)((char *)this + 8); }
    int getRank() { return *(char *)this; }
    // Gives a weapon a lightning attribute, unless it has one already.
    void addBonus(item::description *it, int power)
    {
        if (!it)
            return;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == 0x18) {
                if (it->attributes[i].value != 0)
                    return;
                break;
            }
        }
        float v = (float)power * ((float)(int)eRand() * 0.000015258789f) * 0.1999999881f;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == -1 || it->attributes[i].type == 0x18) {
                it->attributes[i].type = 0x18;
                it->attributes[i].v2 = 0x1F;
                it->attributes[i].v1 = (short)v;
                it->attributes[i].value = power;
                break;
            }
        }
    }
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 61/265 aligned, size 0x424 vs 0x418 (retail's frame is 0x80 bigger: it keeps Point3 copies of
// the box on the stack). While it lasts the caster is wrapped in lightning, and every second the players around get a
// lightning attribute on their weapons.
void SpellLightningWeapons::run(Point3 p, short heading)
{
    Point3 at = p;
    if (frameNm < f18) {
        if (frameNm < f20) {
            Creature *c = (Creature *)caster;
            fxRunCreatureShock(c->getModel(), &c->animation, c->pos, c->heading, &c->fx, 4.999935627f, c->speedScale,
                               c->fE4, 0x5E808080);
        }
        if (f1C != 0) {
            if (frameNm % 30 == 0) {
                float r = (float)f1C;
                Point3 lo;
                Point3 hi;
                lo.x = at.x - r;
                lo.y = at.y - r;
                lo.z = at.z - r;
                hi.x = at.x + r;
                hi.y = at.y + r;
                hi.z = at.z + r;
                GameObject *found[64];
                objectFindInBox(lo, hi, found, 0x40);
                for (GameObject **q = found; *q; q++) {
                    GameObject *o = *q;
                    if (o != caster && (((Creature *)o)->flags & 0x40)) {
                        PlayerGold *pg = &player[((Player *)o)->slot];
                        item::description *second = pg->weaponSets[2];
                        item::description *first = pg->weaponSets[pg->weaponSet];
                        int power = getSkill()->getRankValue(3, getRank());
                        addBonus(first, power);
                        addBonus(second, power);
                    }
                }
            }
        }
    } else {
        delete this;
    }
}
#endif
