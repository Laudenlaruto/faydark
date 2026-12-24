// HolyBolt::msg_collision (unit main/SkillDismissUndead).
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "vec.h"
#include "insphere.h"

extern char D_00486500[];       // "fx.lmp"
extern char D_004797F0[];       // the hit sound
extern ParticleDef skullHitParticleLong;

class HolyBoltSkill {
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

// The first living thing it touches gets a flash, a burst of sparks and a damage roll (up to 20% more); if that kills it a
// lost soul rises from the bolt.
// A random number from 0 to 1.
static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

void HolyBolt::msg_collision(GameObject *other)
{
    Creature *victim = (Creature *)other;
    if ((victim->flags & 0x20) && f54) {
        f54 = 0;
        new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 172.0f, 252.0f, 500.0f, -32.0f, 0, 0, 0, 0, 180.0f, 120.0f, 1.0f, 1.0f);
        float speed = 57.6f;
        for (int n = 0; n < 50; n++) {
            Point3 v;
            inSphere(this, &v);
            v *= speed;
            P_AddParticle(&skullHitParticleLong, &pos, &v, 0.0f);
        }
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486500, D_004797F0), this, 1.0f);
        int base, amount;
        if ((char)victim->fAC == 0x10) {
            base = ((HolyBoltSkill *)fB8)->getRankValue(0, fBC);
            amount = base + (int)(random01(this) * 0.2f * base);
        } else {
            base = ((HolyBoltSkill *)fB8)->getRankValue(1, fBC);
            amount = base + (int)(random01(this) * 0.2f * base);
        }
        gameAttackResolver(other, f4C.first ? (GameObject *)f4C.first->object : 0, base, amount, 10000000, 0, 0, 0x200C040, 0, false);
        if (victim->hitPoints <= 0.0f)
            new (blockAlloc(0xB0)) LostSoul(pos, f58, heading, 0, 0, 1);
    }
}
