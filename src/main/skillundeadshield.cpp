// Undead Shield spells and skill (main/SkillUndeadShield).
#include "spellundeadshield.h"
#include "player.h"

// The item::description constructor is written out by hand (a `short` -1 hoisted out of its first loop), because doing that
// inside the constructor itself breaks createNamedList and others. The shield hits back at `victim`: the player's glow turns to the shield's colour and the hit is resolved with a damage
// range scaled by the spell's power.
void SpellSecondaryUndeadShield::handleShieldHit(Player *p, Creature *victim, int scale)
{
    p->glow.r2 = p->glow.r = 200;
    p->glow.g2 = p->glow.g = 160;
    p->glow.b2 = p->glow.b = 80;
    p->glow.pad = p->glow.a = 40;
    int base = (int)(scale * (power * 0.01f));
    short buf[40];
    unsigned char *b = (unsigned char *)buf;
    short m = -1;
    int i = 3;
    short *q = &buf[0x3C / 2];
    for (; i >= 0; i--) {
        *q = m;
        q -= 4;
    }
    b[0x20] = -1;
    b[0x21] = -1;
    unsigned char *c = b + 8;
    int k = 0x10;
    for (int j = 3; j >= 0; j--) {
        *(short *)(b + k) = 0;
        *(short *)(c + k) = 0;
        k += 2;
    }
    float damage = base;
    float roll = (int)eRand() * (1.0f / 65536.0f);
    gameAttackResolver(victim, p, damage, damage + damage * roll * 0.2f, 100000, 0, 0, 0x40, (item::description *)buf, false);
}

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

// The skill as far as run reads it: the vptr sits at 0x60, getRankValue is slot 0x58.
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

extern const float D_00482CD4;
extern const float D_00482CD8;

// 204/399 aligned, 0x5d4 vs 0x644 bytes: retail copies the parameter once (into a register-addressed local) where ours
// copies it twice, and has the same extra Point3 temporaries in the particle loop as SpellSecondaryUndeadShield::run.
void SpellUndeadShield::run(Point3 p, short heading)
{
    Point3 center = p;
    if (frameNm < frames) {
        Light *l = &light;
        float s = isin(frameNm * 3000);
        *(Point3 *)&l->x = caster->pos;
        lightUpdatePosition(l);
        float v = s * 12.0f + D_00482CD4;
        int g = (int)v;
        l->radius = v;
        l->worldRadius = v;
        l->worldDirZ = l->intensity = 1.0f / (v * v);
        Creature *c = (Creature *)caster;
        c->glow.b2 = g;
        c->glow.b = g;
        c->glow.r2 = g;
        c->glow.g2 = g;
        c->glow.pad = g;
        c->glow.g = g;
        c->glow.a = g;
        c->glow.r = g;
        Matrix34 m;
        Point3 at = c->pos;
        matMakeTransYaw(&m, at, c->heading);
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
                Point3 w;
                w.x = d.x * D_00482CD8;
                w.y = d.y * D_00482CD8;
                w.z = d.z * D_00482CD8;
                vel = w;
                P_AddParticle(&undeadshieldParticle1, &spot, &vel, 0.0f);
            }
        }
        P_CloseParticleSystem(particles);
        if (power != 0) {
            if (frameNm % 15 == 0) {
                float r = power;
                GameObject *found[64];
                objectFindInBox(Point3(center.x - r, center.y - r, center.z - r),
                                Point3(center.x + r, center.y + r, center.z + r), found, 0x40);
                GameObject **it = found;
                while (*it != 0) {
                    GameObject *o = *it++;
                    if (caster != o && (o->flags & 0x40)) {
                        Creature *cr = (Creature *)o;
                        Spell *a = cr->checkIfSpellIsRunning(typeid(SpellUndeadShield));
                        Spell *b = cr->checkIfSpellIsRunning(typeid(SpellSecondaryUndeadShield));
                        if (a == 0 && b == 0) {
                            SpellSecondaryUndeadShield *sp = (SpellSecondaryUndeadShield *)blockAlloc(0x24);
                            RankSkill *skill = *(RankSkill **)((char *)this + 8);
                            if (sp != 0)
                                new (sp) SpellSecondaryUndeadShield(skill->getRankValue(2, *(char *)this), 0.5f, cr);
                            cr->addSpell(sp);
                        }
                    }
                }
            }
        }
    } else
        delete this;
}

// 97/98 aligned, same size: the same two swapped registers of the inlined item::description constructor as
// SpellSecondaryUndeadShield::handleShieldHit above.
extern const float D_00482CDC;
extern const float D_00482CE0;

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
        int base = (int)(scale * (skill->getRankValue(0, *(char *)this) * D_00482CDC));
        item::description weapon;
        float damage = base;
        float roll = (int)eRand() * (1.0f / 65536.0f);
        gameAttackResolver(victim, p, damage, damage + damage * roll * D_00482CE0, 100000, 0, 0, 0x40, &weapon, false);
    }
}
#endif
