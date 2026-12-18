// SkillRiposte::handleCounter (unit main/SkillRiposte), on its own: skill.h clashes with creature.h, so the skill is
// declared here by what the function reads (its vtable slot 0x68).
#include "creature.h"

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

#ifdef NONMATCHING
// NONMATCHING: 190/279 aligned, 173/279 identical, size 0x468 = retail (retail spills the victim to the stack and
// numbers the saved registers differently; the spot/vel temporaries sit at other stack offsets): when the roll succeeds the riposter flashes and throws 200 particles from its
// shadow points toward the attacker, then hits back for the skill's damage plus up to 20% more.
void SkillRiposte::handleCounter(Creature *a, Creature *b, int rank)
{
    if (rank) {
        int dmg = getValue(0, rank, a);
        int chance = getValue(1, rank, a);
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        if ((int)((float)(int)(syncRandState >> 16) * 0.0000152587890625f * 100.0f) < chance) {
            a->glow.r2 = a->glow.r = 0x82;
            a->glow.g2 = a->glow.g = 0x82;
            a->glow.b2 = a->glow.b = 0x83;
            a->glow.pad = a->glow.a = 0x55;
            int n = modelGetNmShadowPoints(a->getModel());
            if (n) {
                Point3 *ap = &a->pos;
                AnimationState *an = &a->animation;
                Point3 *bp = &b->pos;
                for (int i = 0; i < 0xC8; i++) {
                    Point3 spot;
                    Point3 vel;
                    Point3 d;
                    Point3 at;
                    Point3 diff;
                    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                    int idx = (int)(eRandState >> 16) % n;
                    at = *ap;
                    modelGetShadowPos(a->getModel(), an, at, a->heading, idx, &spot, 0, 0, 1.0f);
                    do {
                        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                        d.x = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
                        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                        d.y = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
                        eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                        d.z = (float)(int)(eRandState >> 16) * 0.0000152587890625f * 2.0f - 1.0f;
                    } while (d.x * d.x + d.y * d.y + d.z * d.z > 1.0f);
                    diff.x = b->pos.x - ap->x;
                    diff.y = bp->y - ap->y;
                    diff.z = bp->z - ap->z;
                    vel = diff;
                    d.x *= 50.68398666f;
                    d.y *= 50.68398666f;
                    d.z *= 50.68398666f;
                    P_AddParticle(&riposteParticle1, &spot, &vel, 0.0f);
                    if (i & 1)
                        P_AddParticle(&riposteParticle2, &spot, &d, 0.0f);
                }
                short buf[40];
                unsigned char *bb = (unsigned char *)buf;
                short m = -1;
                int j = 3;
                short *q = &buf[0x3C / 2];
                for (; j >= 0; j--) {
                    *q = m;
                    q -= 4;
                }
                bb[0x20] = -1;
                bb[0x21] = -1;
                unsigned char *c = bb + 8;
                int k = 0x10;
                for (int l = 3; l >= 0; l--) {
                    *(short *)(bb + k) = 0;
                    *(short *)(c + k) = 0;
                    k += 2;
                }
                float damage = dmg;
                syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
                float roll = (float)(int)(syncRandState >> 16) * 0.0000152587890625f;
                gameAttackResolver(b, a, damage, damage + damage * roll * 0.1999999881f, 100000, 0, 0, 0x40, (item::description *)buf,
                                   true);
            }
        }
    }
}
#endif
