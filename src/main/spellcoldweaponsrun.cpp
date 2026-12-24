// SpellColdWeapons::run (unit main/SkillColdWeapons), on its own: the spell is declared here by what it defines.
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
    int f20;                    // 0x20: the frame the caster stops shedding frost on
    void run(Point3 p, short heading);
};

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1,
            unsigned char g1, unsigned char b1, unsigned char a1, float w);

// Draws the square an area effect searches; switched off. Inferred from the stack frame like the one in
// spelllightningweaponsrun.cpp, and listed in tools/fakematch_exceptions.txt.
static const int debugAreas = 0;

static inline float random01(Spell *s) { return (int)s->eRand() * 0.0000152587890625f; }

// Gives a weapon a cold attribute, unless it has one already.
static inline void addBonus(Spell *s, item::description *it, int power)
{
    if (!it || getAttribute(it, 22))
        return;
    float v = power;
    v += v * random01(s) * 0.2f;
    int most = (int)v;
    int seconds = 31;
    int kind = 22;
    for (int i = 0; i < 4; i++) {
        if (it->attributes[i].type == -1 || it->attributes[i].type == kind) {
            item::attribute *a = &it->attributes[i];
            it->attributes[i].type = kind;
            it->attributes[i].value = power;
            it->attributes[i].v1 = most;
            a->v2 = seconds;
            break;
        }
    }
}

// While it lasts the caster sheds frost, and twice a second the players around get a cold attribute on their weapons.
void SpellColdWeapons::run(Point3 p, short heading)
{
    if (f18 > frameNm) {
        if (frameNm < f20) {
            Point3 pos, vel;
            int i;
            for (i = 0; i < 6; i++) {
                pos.x = icos(eRand()) * 39.999554f * isin((eRand() >> 1) & 0xFFFF);
                pos.y = isin(eRand()) * 39.999554f * isin((eRand() >> 1) & 0xFFFF);
                pos.z = icos((eRand() >> 1) & 0xFFFF) * 39.999554f;
                pos += p;
                vel = p - pos;
                P_AddParticle(&coldweaponsParticle1, &pos, &vel, 0.0f);
            }
            for (i = 0; i < 2; i++) {
                pos.x = icos(eRand()) * 39.999554f * isin((eRand() >> 1) & 0xFFFF);
                pos.y = isin(eRand()) * 39.999554f * isin((eRand() >> 1) & 0xFFFF);
                pos.z = icos((eRand() >> 1) & 0xFFFF) * 39.999554f;
                pos += p;
                vel = p - pos;
                P_AddParticle(&coldweaponsParticle2, &pos, &vel, 0.0f);
            }
        }
        if (f1C != 0 && frameNm % 30 == 0) {
            float r = f1C;
            if (debugAreas) {
                P_Line(Point3(p.x - r, p.y - r, p.z), Point3(p.x + r, p.y - r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x + r, p.y - r, p.z), Point3(p.x + r, p.y + r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x + r, p.y + r, p.z), Point3(p.x - r, p.y + r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                P_Line(Point3(p.x - r, p.y + r, p.z), Point3(p.x - r, p.y - r, p.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
            }
            GameObject *found[64];
            Point3 lo(p.x - r, p.y - r, p.z - r);
            Point3 hi(p.x + r, p.y + r, p.z + r);
            objectFindInBox(lo, hi, found, 64);
            GameObject *me = caster;
            for (int i = 0; found[i]; i++) {
                Player *o = (Player *)found[i];
                if (me != o && (o->flags & 0x40)) {
                    PlayerGold *pg = &player[o->slot];
                    item::description *second = pg->weaponSets[2];
                    item::description *first = pg->weaponSets[pg->weaponSet];
                    int power = skill->getRankValue(3, rank);
                    addBonus(this, first, power);
                    addBonus(this, second, power);
                }
            }
        }
    } else
        delete this;
}
