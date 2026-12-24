// SpellShieldBash::doEffect (unit main/SkillShieldBash), on its own: SpellShieldBash is declared here from what the function reads.
#include "player.h"
#include "insphere.h"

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
#endif


// A copy of a, scaled.
static inline Point3 times(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }

void SpellShieldBash::doEffect()
{
    Player *p = netGetLocalObject((Creature *)caster);
    int n = modelGetNmShadowPoints(p->modelHeader);
    for (int i = 0; i < 0xCB; i++) {
        float size;
        Point3 spot, vel;
        modelGetShadowPos(p->modelHeader, &p->animation, p->pos, p->heading, (int)eRand() % n, &spot, &size, 0, 1.0f);
        vel = times(randomPoint(this), 13.0f);
        P_AddParticle(&effectParticle_008D84C0, &spot, &vel, 0.0f);
    }
}
