// HolyBolt::msg_collision (unit main/SkillDismissUndead).
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "vec.h"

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
    virtual int getRankValue(int index, int rank, void *caster);      // vtable slot 0x58
};

#ifdef NONMATCHING
// NONMATCHING: 171/245 aligned, size 0x3a8 vs 0x3d4: retail keeps the spark vector behind two extra saved pointers (frame 224
// vs 208) and loads the 0.2 factor from its own pool slots.
// The first living thing it touches gets a flash, a burst of sparks and a damage roll (up to 20% more); if that kills it a
// lost soul rises from the bolt.
void HolyBolt::msg_collision(GameObject *other)
{
    Creature *victim = (Creature *)other;
    if ((victim->flags & 0x20) && f54 != 0) {
        f54 = 0;
        void *mem = blockAlloc(0xBC);
        if (mem)
            new (mem) LightEffect(pos, 172.0f, 252.0f, 500.0f, -32.0f, 0, 0, 0, 0, 180.0f, 120.0f, 1.0f, 1.0f);
        int n = 0;
        do {
            Point3 v;
            do {
                v.x = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.y = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
                v.z = (float)(int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
            n++;
            v.x *= 57.59999847f;
            v.y *= 57.59999847f;
            v.z *= 57.59999847f;
            P_AddParticle(&skullHitParticleLong, &pos, &v, 0.0f);
        } while (n < 50);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486500, D_004797F0), this, 1.0f);
        int base, amount;
        if ((char)victim->fAC == 0x10) {
            base = ((HolyBoltSkill *)fB8)->getRankValue(0, fBC, fB8);
            amount = base + (int)((float)(int)eRand() * 0.0000152587890625f * 0.1999999881f * (float)base);
        } else {
            base = ((HolyBoltSkill *)fB8)->getRankValue(1, fBC, fB8);
            amount = base + (int)((float)(int)eRand() * 0.0000152587890625f * 0.1999999881f * (float)base);
        }
        GameObject *by = 0;
        if (f4C.first)
            by = (GameObject *)((ListObject *)f4C.first->object);
        gameAttackResolver(other, by, (float)base, (float)amount, 100000, 0, 0, 0x200C040, 0, false);
        if (victim->hitPoints <= 0.0f) {
            void *mem2 = blockAlloc(0xB0);
            if (mem2)
                new (mem2) LostSoul(pos, f58, heading, 0, 0, 1);
        }
    }
}
#endif
