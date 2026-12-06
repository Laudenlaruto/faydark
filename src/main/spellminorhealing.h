// The Minor Healing spell (main/SkillMinorHealing).
#ifndef SPELLMINORHEALING_H
#define SPELLMINORHEALING_H

#include "creature.h"

class Player;
class Skill;

// Heals the casting player a little every frame for 1.5 seconds, glowing green meanwhile.
class SpellMinorHealing : public Spell {
public:
    Player *target;             // 0x18: the player healed
    float age;                  // 0x1C: seconds since the cast
    float healPerFrame;         // 0x20

    SpellMinorHealing(int rank, Creature *c, Skill *skill);
    virtual ~SpellMinorHealing();
    virtual void run(Point3 p, short heading);
};

#endif
