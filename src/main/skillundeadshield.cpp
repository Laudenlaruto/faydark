// Undead Shield spells and skill (main/SkillUndeadShield).
#include "spellundeadshield.h"
#include "player.h"
#include "vec.h"
#include "insphere.h"

// The shield hits back at `victim`: the player's glow turns to the shield's colour and the hit is resolved with a damage
// range scaled by the spell's power.
void SpellSecondaryUndeadShield::handleShieldHit(Player *p, Creature *victim, int scale)
{
    p->glow.r2 = p->glow.r = 200;
    p->glow.g2 = p->glow.g = 160;
    p->glow.b2 = p->glow.b = 80;
    p->glow.pad = p->glow.a = 40;
    int base = (int)(scale * (power * 0.01f));
    item::description d;
    float damage = base;
    float roll = (int)eRand() * (1.0f / 65536.0f);
    gameAttackResolver(victim, p, damage, damage + damage * roll * 0.2f, 100000, 0, 0, 0x40, &d, false);
}

extern ParticleDef undeadshieldParticle1;
struct Matrix34;
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);

// The skill as far as these methods read it: the vptr sits at 0x60, getRankValue is slot 0x58.
class RankSkill {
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
    virtual int getRankValue(int index, int rank);
};

#ifdef NONMATCHING
// 147/289 aligned, 0x464 vs 0x484 bytes: retail copies the random direction through one more Point3 temporary in each of
// the two sphere draws (ldl copy, then a field-wise copy through a pointer), and keeps different constants in $f20-$f24.
// The shield's glow pulses with the frame and fifteen particles drift off the caster's shadow
// points each frame; when the spell has run out it deletes itself.
#endif


// A copy of a, scaled.
static inline Point3 times(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }

void SpellSecondaryUndeadShield::run(Point3 p, short heading)
{
    if (frameNm < frames) {
        float s = isin(frameNm * 3000);
        Creature *c = (Creature *)caster;
        int r = (int)(s * 50.0f + 200.0f);
        int g = (int)(s * 50.0f + 160.0f);
        int b = (int)(s * 50.0f + 80.0f);
        int a = (int)(s * 20.0f + 40.0f);
        c->glow.r = r;
        c->glow.g = g;
        c->glow.b = b;
        c->glow.a = a;
        c->glow.r2 = r;
        c->glow.g2 = g;
        c->glow.b2 = b;
        c->glow.pad = a;
        Matrix34 m;
        matMakeTransYaw(&m, c->pos, c->heading);
        P_SetParticleSystemMatrix(particles, &m);
        P_OpenParticleSystem(particles);
        int n = modelGetNmShadowPoints(caster->getModel());
        if (n) {
            Point3 spot, vel;
            Point3 zero(0.0f, 0.0f, 0.0f);
            for (int i = 0; i < 15; i++) {
                modelGetShadowPos(caster->getModel(), &((Creature *)caster)->animation, zero, 0, (int)eRand() % n, &spot, 0, 0, 1.0f);
                spot += times(randomPoint(this), 1.0f);
                vel = times(randomPoint(this), 25.00036f);
                P_AddParticle(&undeadshieldParticle1, &spot, &vel, 0.0f);
            }
        }
        P_CloseParticleSystem(particles);
    } else
        delete this;
}

#ifdef NONMATCHING
// 204/399 aligned, 0x5d4 vs 0x644 bytes: retail copies the parameter once (into a register-addressed local) where ours
// copies it twice, and has the same extra Point3 temporaries in the particle loop as SpellSecondaryUndeadShield::run.
void SpellUndeadShield::run(Point3 p, short heading)
{
    if (frameNm < frames) {
        float s = isin(frameNm * 3000);
        *(Point3 *)&light.x = caster->pos;
        lightUpdatePosition(&light);
        float reachNow = s * 12.0f + 120.00024f;
        light.radius = reachNow;
        light.worldRadius = reachNow;
        light.worldDirZ = light.intensity = 1.0f / (reachNow * reachNow);
        Creature *c = (Creature *)caster;
        int r = (int)(s * 50.0f + 200.0f);
        int g = (int)(s * 50.0f + 160.0f);
        int b = (int)(s * 50.0f + 80.0f);
        int a = (int)(s * 20.0f + 40.0f);
        c->glow.r = r;
        c->glow.g = g;
        c->glow.b = b;
        c->glow.a = a;
        c->glow.r2 = r;
        c->glow.g2 = g;
        c->glow.b2 = b;
        c->glow.pad = a;
        Matrix34 m;
        matMakeTransYaw(&m, c->pos, c->heading);
        P_SetParticleSystemMatrix(particles, &m);
        P_OpenParticleSystem(particles);
        int n = modelGetNmShadowPoints(caster->getModel());
        if (n) {
            Point3 spot, vel;
            Point3 zero(0.0f, 0.0f, 0.0f);
            for (int i = 0; i < 15; i++) {
                modelGetShadowPos(caster->getModel(), &((Creature *)caster)->animation, zero, 0, (int)eRand() % n, &spot, 0, 0, 1.0f);
                spot = spot + (times(randomPoint(this), 1.0f));
                vel = times(randomPoint(this), 25.00036f);
                P_AddParticle(&undeadshieldParticle1, &spot, &vel, 0.0f);
            }
        }
        P_CloseParticleSystem(particles);
        if (power && frameNm % 15 == 0) {
            GameObject *found[64];
            float reach = power;
            objectFindInBox(Point3(p.x - reach, p.y - reach, p.z - reach), Point3(p.x + reach, p.y + reach, p.z + reach), found, 64);
            GameObject *me = caster;
            for (int i = 0; found[i]; i++) {
                GameObject *o = found[i];
                if (me != o && (o->flags & 0x40)) {
                    Creature *cr = (Creature *)o;
                    Spell *a = cr->checkIfSpellIsRunning(typeid(SpellUndeadShield));
                    Spell *b = cr->checkIfSpellIsRunning(typeid(SpellSecondaryUndeadShield));
                    if (!a && !b)
                        cr->addSpell(new (blockAlloc(sizeof(SpellSecondaryUndeadShield))) SpellSecondaryUndeadShield((*(RankSkill **)((char *)this + 8))->getRankValue(2, *(char *)this), 0.5f, cr));
                }
            }
        }
    } else
        delete this;
}
#endif

// The shield hits back like the secondary spell does, with a damage range scaled by the skill's rank value; a shield with
// rank 0 does nothing.
void SpellUndeadShield::handleShieldHit(Player *p, Creature *victim, int scale)
{
    if (*(char *)this != 0) {
        RankSkill *skill = *(RankSkill **)((char *)this + 8);
        p->glow.r2 = p->glow.r = 200;
        p->glow.g2 = p->glow.g = 160;
        p->glow.b2 = p->glow.b = 80;
        p->glow.pad = p->glow.a = 40;
        int base = (int)(scale * (skill->getRankValue(0, *(char *)this) * 0.01f));
        item::description weapon;
        float damage = base;
        float roll = (int)eRand() * (1.0f / 65536.0f);
        gameAttackResolver(victim, p, damage, damage + damage * roll * 0.2f, 100000, 0, 0, 0x40, &weapon, false);
    }
}

