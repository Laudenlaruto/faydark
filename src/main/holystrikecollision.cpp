// HolyStrike::msg_collision (unit main/SkillHolyStrike), on its own: the HolyStrike object is declared only as far as
// this uses it (see holystrikector.cpp).
#include "gameobject.h"
#include "creature.h"
#include "list.h"

class HolyStrikeSkill {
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

struct HolyStrikeOwnerVt {
    char pad00[0x48];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual int canAttack(GameObject *self);    // vtable slot 0xA0
};

// The victim's glow colour (Creature::glow at 0x8C) and what the draft reads of it.
struct VictimView {
    char pad00[0x8C];
    short r, g, b, a, r2, g2, b2, a2;
};

class HolyStrike : public Projectile {
public:
    ListHead f54;               // 0x54
    ListHead f58;               // 0x58
    short rank;                 // 0x5C
    char pad5E[0x68 - 0x5E];
    HolyStrikeSkill *skill;     // 0x68
    char pad6C[0x78 - 0x6C];
    int hit;                    // 0x78
    void msg_collision(GameObject *other);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 74/167 aligned, size 0x24C vs 0x2A8; retail builds the item description and the damage roll
// with more stack traffic and a different branch layout than this flat version.
// The first thing it touches, if its owner may attack it, takes a damage roll (up to 20% more, rounded) from the
// skill's value for the rank and flashes gold.
void HolyStrike::msg_collision(GameObject *other)
{
    int h = hit;
    if (h == 0 && (!f54.first || ((HolyStrikeOwnerVt *)f54.first->object)->canAttack((GameObject *)f54.first->object))) {
        if (other->flags & 0x40) {
            if (eRand() < h)
                return;
        } else if ((other->flags & 0x20) && (*(long long *)((char *)other + 0xA0) & 0x200)) {
            return;
        }
        int v = skill->getRankValue(*(char *)((char *)other + 0xAC) == 0x10, rank, skill);
        item::description d;
        float base = (float)v;
        float x = base + base * ((float)eRand() * 0.0000152587890625f) * 0.1999999881f;
        float amount = (float)(int)(x >= 0.0f ? x + 0.5f : x - 0.5f);
        GameObject *owner = 0;
        if (f54.first)
            owner = (GameObject *)f54.first->object;
        gameAttackResolver(other, owner, base, amount, 100000, 0, 0, 0x80000, &d, false);
        VictimView *c = (VictimView *)other;
        c->a = 0x40;
        hit = 1;
        c->r = 0xFF;
        c->g = 0xC8;
        c->b = 0x87;
        c->r2 = 0xFF;
        c->g2 = 0xC8;
        c->b2 = 0x87;
        c->a2 = 0x40;
    }
}
#endif
