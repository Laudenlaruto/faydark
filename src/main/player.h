// The player character (unit main/Player), as far as the code decompiled so far reads it.
#ifndef PLAYER_H
#define PLAYER_H
#include "creature.h"

class Player : public Creature {
public:
    int slot;                   // 0x3C0: which player (index into player[])
    char pad3C4[0x440 - 0x3C4];
    int f440;                   // 0x440: frameNm of the last dismount
    char pad444[0x578 - 0x444];
    int f578;                   // 0x578: 2 after a dismount

    void dismount();
    int isEnemy(GameObject *other);
};

#endif
