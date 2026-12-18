// SpellColdWeapons::run (unit main/SkillColdWeapons). Like spelllightningweaponsrun.cpp it includes creature.h, which owns
// Spell, so the spell is declared here by what it defines; rank and skill (0x00, 0x08) are read through accessors.
#include "creature.h"
#include "net.h"
#include "player.h"
#include "vec.h"

extern int frameNm;
extern ParticleDef coldweaponsParticle1;
extern ParticleDef coldweaponsParticle2;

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

class SpellColdWeapons : public Spell {
public:
    int f18;                    // 0x18: the frame the spell ends on
    int f1C;                    // 0x1C: radius the players are chilled in (0: only the caster)
    float f20;                  // 0x20: the frame the caster stops shedding frost on
    void run(Point3 p, short heading);
    Skill *getSkill() { return *(Skill **)((char *)this + 8); }
    int getRank() { return *(char *)this; }
    // Shakes a point of the given radius out of the air around p.
    void frostAt(Point3 p, float radius, ParticleDef *def)
    {
        Point3 pos;
        pos.x = icos(eRand()) * radius * isin((eRand() >> 1) & 0xFFFF);
        pos.y = isin(eRand()) * radius * isin((eRand() >> 1) & 0xFFFF);
        pos.z = icos((eRand() >> 1) & 0xFFFF) * radius;
        pos.x += p.x;
        pos.y += p.y;
        pos.z += p.z;
        Point3 vel;
        vel.x = p.x - pos.x;
        vel.y = p.y - pos.y;
        vel.z = p.z - pos.z;
        P_AddParticle(def, &pos, &vel, 0.0f);
    }
    // Gives a weapon a cold attribute, unless it has one already.
    void addBonus(item::description *it, int power)
    {
        if (!it)
            return;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == 0x16) {
                if (it->attributes[i].value != 0)
                    return;
                break;
            }
        }
        float v = (float)power * ((float)(int)eRand() * 0.000015258789f) * 0.1999999881f;
        for (int i = 0; i < 4; i++) {
            if (it->attributes[i].type == -1 || it->attributes[i].type == 0x16) {
                it->attributes[i].type = 0x16;
                it->attributes[i].v2 = 0x1F;
                it->attributes[i].v1 = (short)v;
                it->attributes[i].value = power;
                break;
            }
        }
    }
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 106/389 aligned, size 0x5fc vs 0x614. While it lasts the caster sheds frost, and every second the players around get a cold
// attribute on their weapons.
void SpellColdWeapons::run(Point3 p, short heading)
{
    Point3 at = p;
    if (frameNm < f18) {
        if (frameNm < f20) {
            for (int i = 5; i >= 0; i--)
                frostAt(at, 39.99955368f, &coldweaponsParticle1);
            for (int i = 1; i >= 0; i--)
                frostAt(at, 39.99955368f, &coldweaponsParticle2);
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
