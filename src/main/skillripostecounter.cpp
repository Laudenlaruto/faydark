// SkillRiposte::handleCounter (unit main/SkillRiposte), on its own: skill.h clashes with creature.h, so the skill is
// declared here by what the function reads (its vtable slot 0x68).
#include "gameobject.h"
#include "creature.h"
#include "particle.h"
#include "vec.h"

extern unsigned int syncRandState;
extern unsigned int eRandState;
extern ParticleDef riposteParticle1;
extern ParticleDef riposteParticle2;

struct RiposteSkillPad { char pad[0x60]; };
class SkillRiposte : public RiposteSkillPad {
public:
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual int getValue(int index, int rank, Creature *c);   // vtable slot 0x68
    void handleCounter(Creature *attacker, Creature *victim, int rank);
};

inline int randomNumber()
{
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    return eRandState >> 16;
}

// A random point in the unit sphere, from the global state.
inline void inSphere(Point3 *p)
{
    do {
        p->x = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
        p->y = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
        p->z = randomNumber() * 0.0000152587890625f * 2.0f - 1.0f;
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

inline float syncRandf() { return syncRand() * 0.0000152587890625f; }

// When the roll for the rank succeeds, c flashes and throws particles at his attacker, and hits back for the damage of the rank and up to a
// fifth more.
void SkillRiposte::handleCounter(Creature *c, Creature *attacker, int rank)
{
    if (!rank)
        return;
    int damage = getValue(0, rank, c);
    int chance = getValue(1, rank, c);
    if ((int)(syncRandf() * 100.0f) < chance) {
        c->glow.r2 = c->glow.r = 0x82;
        c->glow.g2 = c->glow.g = 0x82;
        c->glow.b2 = c->glow.b = 0x83;
        c->glow.pad = c->glow.a = 0x55;
        int points = modelGetNmShadowPoints(c->getModel());
        if (points) {
            for (int i = 0; i < 200; i++) {
                Point3 at, to, around;
                modelGetShadowPos(c->getModel(), &c->animation, c->pos, c->heading, randomNumber() % points, &at, 0, 0, 1.0f);
                inSphere(&around);
                to = attacker->pos - c->pos;
                around *= 50.68399f;
                P_AddParticle(&riposteParticle1, &at, &to, 0.0f);
                if (i & 1)
                    P_AddParticle(&riposteParticle2, &at, &around, 0.0f);
            }
            item::description d;
            float least = damage;
            gameAttackResolver(attacker, c, least, least + least * syncRandf() * 0.2f, 100000, 0, 0, 0x40, &d, true);
        }
    }
}
