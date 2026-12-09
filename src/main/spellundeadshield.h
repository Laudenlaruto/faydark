// The Undead Shield spells (main/SkillUndeadShield).
#ifndef SPELLUNDEADSHIELD_H
#define SPELLUNDEADSHIELD_H

#include "creature.h"

#include "light.h"

class Player;

// The spell a creature under the Undead Shield casts on whoever hits the shielded player.
class SpellSecondaryUndeadShield : public Spell {
public:
    int frames;                 // 0x18: the frame the spell ends on (Spell ends with its vptr at 0x14)
    int power;                  // 0x1C: scales the damage of the shield's hit
    int particles;              // 0x20: particle system id

    SpellSecondaryUndeadShield(int p, float seconds, Creature *caster);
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

// The shield on the player: a pulsing light and glow, and every half second the creatures around get the secondary spell.
// Spell's rank (0x00) and skill (0x08) are read through the casts in run.
class SpellUndeadShield : public Spell {
public:
    int frames;                 // 0x18
    int power;                  // 0x1C: radius the secondary spell is cast in
    Light light;                // 0x20
    int particles;              // 0x5C
    int sound;                  // 0x60

    void run(Point3 p, short heading);
    void handleShieldHit(Player *p, Creature *victim, int scale);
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
};

#endif
