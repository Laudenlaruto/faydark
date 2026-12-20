// SpellShieldBash::doEffect (unit main/SkillShieldBash), on its own: SpellShieldBash is declared here from what the function reads.
#include "player.h"

class SpellShieldBash : public Spell {
public:
    int f18, f1C, f20;
    Creature *target;           // 0x24
    void doEffect();
};

extern ParticleDef effectParticle_008D84C0;
Player *netGetLocalObject(Creature *c);

#ifdef NONMATCHING
// NONMATCHING: 69/138 aligned, size 0x210 vs 0x228: retail keeps the animation and position addresses in stack slots and
// hoists five stack addresses (mine three), so the copies of the random direction are scheduled differently.
// A burst of 203 particles thrown off the caster's shadow points.
void SpellShieldBash::doEffect()
{
    Player *p = netGetLocalObject((Creature *)caster);
    AnimationState *an = &p->animation;
    Point3 *pp = &p->pos;
    int n = modelGetNmShadowPoints(p->modelHeader);
    for (int i = 0; i < 0xCB; i++) {
        Point3 spot;
        int idx = (int)eRand() % n;
        modelGetShadowPos(p->modelHeader, an, *pp, p->heading, idx, &spot, 0, 0, 1.0f);
        Point3 v;
        do {
            v.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            v.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            v.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        Point3 w = v;
        Point3 d;
        d.x = w.x * 13.0f;
        d.y = w.y * 13.0f;
        d.z = w.z * 13.0f;
        Point3 vel = d;
        P_AddParticle(&effectParticle_008D84C0, &spot, &vel, 0.0f);
    }
}
#endif
