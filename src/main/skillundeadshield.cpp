// Undead Shield spells and skill (main/SkillUndeadShield).
#include "spellundeadshield.h"
#include "player.h"

#ifdef NONMATCHING
// 77/82 aligned, same size: only the registers of the inlined item::description constructor's first loop differ (retail
// counts in a2 and keeps -1 in v1, ours the other way round); rasolve says it is not an allocation order.
// Hoisting the -1 into a `short` local inside the constructor matches this function but breaks createNamedList and others.
// The shield hits back at `victim`: the player's glow turns to the shield's colour and the hit is resolved with a damage
// range scaled by the spell's power.
void SpellSecondaryUndeadShield::handleShieldHit(Player *p, Creature *victim, int scale)
{
    p->glow.r2 = p->glow.r = 200;
    p->glow.g2 = p->glow.g = 160;
    p->glow.b2 = p->glow.b = 80;
    p->glow.pad = p->glow.a = 40;
    int base = (int)(scale * (power * 0.4f));
    item::description weapon;
    float damage = base;
    float roll = (int)eRand() * (1.0f / 65536.0f);
    gameAttackResolver(victim, p, damage, damage + damage * roll * 1.8f, 100000, 0, 0, 0x40, &weapon, false);
}
#endif

extern ParticleDef undeadshieldParticle1;
extern const float D_00482CE4;
struct Matrix34;
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);

#ifdef NONMATCHING
// 147/289 aligned, 0x464 vs 0x484 bytes: retail copies the random direction through one more Point3 temporary in each of
// the two sphere draws (ldl copy, then a field-wise copy through a pointer), and keeps different constants in $f20-$f24.
// The shield's glow pulses with the frame and fifteen particles drift off the caster's shadow
// points each frame; when the spell has run out it deletes itself.
void SpellSecondaryUndeadShield::run(Point3 p, short heading)
{
    if (frameNm < frames) {
        float s = isin(frameNm * 3000);
        int x = (int)(s * 50.0f + 80.0f);
        int y = (int)(s * 20.0f + 40.0f);
        int z = (int)(s * 50.0f + 200.0f);
        int w = (int)(s * 50.0f + 160.0f);
        ((Creature *)caster)->glow.b2 = x;
        ((Creature *)caster)->glow.pad = y;
        ((Creature *)caster)->glow.b = x;
        ((Creature *)caster)->glow.a = y;
        ((Creature *)caster)->glow.r2 = z;
        ((Creature *)caster)->glow.g2 = w;
        ((Creature *)caster)->glow.r = z;
        ((Creature *)caster)->glow.g = w;
        Matrix34 m;
        Point3 at = ((Creature *)caster)->pos;
        matMakeTransYaw(&m, at, ((Creature *)caster)->heading);
        P_SetParticleSystemMatrix(particles, &m);
        P_OpenParticleSystem(particles);
        int n = modelGetNmShadowPoints(caster->getModel());
        if (n != 0) {
            Point3 zero(0.0f, 0.0f, 0.0f);
            Point3 spot;
            Point3 vel;
            for (int i = 0; i < 15; i++) {
                _modelHeader *model = caster->getModel();
                modelGetShadowPos(model, &((Creature *)caster)->animation, zero, 0, (int)eRand() % n, &spot, 0, 0, 1.0f);
                Point3 off = randomInSphere();
                spot.x = spot.x + off.x;
                spot.y = spot.y + off.y;
                spot.z = spot.z + off.z;
                Point3 d = randomInSphere();
                Point3 v;
                v.x = d.x * D_00482CE4;
                v.y = d.y * D_00482CE4;
                v.z = d.z * D_00482CE4;
                vel = v;
                P_AddParticle(&undeadshieldParticle1, &spot, &vel, 0.0f);
            }
        }
        P_CloseParticleSystem(particles);
    } else
        delete this;
}
#endif
