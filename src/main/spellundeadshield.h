// The Undead Shield spells (main/SkillUndeadShield).
#ifndef SPELLUNDEADSHIELD_H
#define SPELLUNDEADSHIELD_H

#include "creature.h"

class Player;

// The spell a creature under the Undead Shield casts on whoever hits the shielded player.
class SpellSecondaryUndeadShield : public Spell {
public:
    char pad18[0x1C - 0x18];    // Spell ends with its vptr at 0x14
    int power;                  // 0x1C: scales the damage of the shield's hit

    void handleShieldHit(Player *p, Creature *victim, int scale);
};

#endif
