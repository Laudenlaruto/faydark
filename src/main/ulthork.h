// Unit main/Ulthork: only the parts the decompiled functions use so far.
#ifndef ULTHORK_H
#define ULTHORK_H

#include "creature.h"

class Ulthork : public Creature {
public:
    int f3C0;                   // 0x3C0: saved with the creature, cleared when its state is 10
    char fxState[0x408 - 0x3C4];    // 0x3C4: fxWeaponState of the weapon effect
    item::description attack;   // 0x408: the effects of its attacks
    char phase;                 // 0x450: 2 = its glowing form (glowType 6, chunk set 1)
    char pad451[0x458 - 0x451];
    Ulthork(Point3 pos, short heading, char **tags);
    void setState(int newState);
    void msg_draw();
    int msg_save(char *buf);
    int msg_load(char *buf);
};

#endif
