// SpellHolyShield::manaAbsorbOnHit (unit main/SkillHolyShield), on its own: skill.h declares a different Spell base
// than creature.h; the skill is read through its vtable (vptr at 0x60, getRankValue at slot 0x58).
#include "spellholyshield.h"
#include "gameobject.h"
#include "vec.h"

void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
extern ParticleDef hshit;
void *blockAlloc(int size);

class HolyShieldSkill {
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

#ifdef NONMATCHING
// NONMATCHING: first draft, 70/216 aligned, same size 0x360; retail's frame is 0x120 (ours 0xC0): it copies the sphere
// vector and the scaled velocity through extra Point3 temporaries (a returned-by-value inSphere inlined, as in
// spellrootrun.cpp, was tried and came out smaller and worse, 55/216).
// A burst of 241 particles flies off the caster's model, a light flashes the first time, and the skill's mana-absorb
// percentage for the rank is returned as a fraction.
float SpellHolyShield::manaAbsorbOnHit()
{
    Creature *c = (Creature *)caster;
    int n = modelGetNmShadowPoints(c->getModel());
    _modelHeader *model = ((Creature *)caster)->getModel();
    P_OpenParticleSystem(particles);
    for (int i = 0; i < 0xF1; i++) {
        Creature *cc = (Creature *)caster;
        Point3 at = cc->pos;
        int k = eRand() % n;
        modelGetShadowPos(model, &cc->animation, at, cc->heading, k, &at, 0, 0, 1.0f);
        Point3 v;
        do {
            v.x = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            v.y = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
            v.z = 2.0f * ((float)eRand() * 0.000015258789f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        Point3 vel;
        vel.x = v.x * 37.0f;
        vel.y = v.y * 37.0f;
        vel.z = v.z * 37.0f;
        P_AddParticle(&hshit, &at, &vel, 0.0f);
    }
    P_CloseParticleSystem(particles);
    if (f1C <= 0.0f) {
        void *mem = blockAlloc(sizeof(LightEffect));
        if (mem) {
            Point3 lp;
            lp.x = ((Creature *)caster)->pos.x + 0.0f;
            lp.y = ((Creature *)caster)->pos.y;
            lp.z = ((Creature *)caster)->pos.z + 60.0f;
            new (mem) LightEffect(lp, 64.0f, 64.0f, 125.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120.0f, 60.0f, 0.5f, 0.2630019784f);
        }
        f1C = 0.2630019784f;
    }
    return (float)((HolyShieldSkill *)*(void **)((char *)this + 8))->getRankValue(0, *(char *)this) * 0.01f;
}
#endif
