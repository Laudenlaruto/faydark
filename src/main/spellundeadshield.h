// The Undead Shield spells (main/SkillUndeadShield).
#ifndef SPELLUNDEADSHIELD_H
#define SPELLUNDEADSHIELD_H

#include "creature.h"

class Player;

// The spell a creature under the Undead Shield casts on whoever hits the shielded player.
class SpellSecondaryUndeadShield : public Spell {
public:
    int frames;                 // 0x18: the frame the spell ends on (Spell ends with its vptr at 0x14)
    int power;                  // 0x1C: scales the damage of the shield's hit
    int particles;              // 0x20: particle system id

    void run(Point3 p, short heading);
    Point3 randomInSphere()
    {
        Point3 dir;
        do {
            dir.x = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            dir.y = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
            dir.z = (int)eRand() * 0.0000152587890625f * 2.0f - 1.0f;
        } while (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0f);
        return dir;
    }
    void handleShieldHit(Player *p, Creature *victim, int scale);
};

#endif
