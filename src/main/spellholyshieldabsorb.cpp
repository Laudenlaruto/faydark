// SpellHolyShield::manaAbsorbOnHit (unit main/SkillHolyShield), on its own: skill.h declares a different Spell base
// than creature.h; the skill is read through its vtable (vptr at 0x60, getRankValue at slot 0x58).
#include "spellholyshield.h"
#include "gameobject.h"
#include "insphere.h"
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

// Particles fly off the caster's model, a light flashes when the last flash is long enough ago, and the share of the damage that costs mana
// instead is returned.
float SpellHolyShield::manaAbsorbOnHit()
{
    int points = modelGetNmShadowPoints(((Creature *)caster)->getModel());
    _modelHeader *model = ((Creature *)caster)->getModel();
    P_OpenParticleSystem(particles);
    for (int i = 0; i < 241; i++) {
        Point3 at, v;
        float spin;
        modelGetShadowPos(model, &((Creature *)caster)->animation, caster->pos, caster->heading, (int)eRand() % points, &at, &spin, 0, 1.0f);
        v = randomPoint(this) * 37.0f;
        P_AddParticle(&hshit, &at, &v, 0.0f);
    }
    P_CloseParticleSystem(particles);
    if (f1C <= 0.0f) {
        new (blockAlloc(0xBC)) LightEffect(caster->pos + Point3(0.0f, 0.0f, 60.0f), 64.0f, 64.0f, 125.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120.0f, 60.0f, 0.5f,
                                           0.263002f);
        f1C = 0.263002f;
    }
    return ((HolyShieldSkill *)skill)->getRankValue(0, rank) * 0.01f;
}
