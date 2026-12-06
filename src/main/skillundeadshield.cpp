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
