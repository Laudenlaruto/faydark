// Unit main/Demon.
#ifndef DEMON_H
#define DEMON_H

#include "creature.h"

class Demon : public Creature {
public:
    int attackVariant;          // 0x3C0: which of the demon's attachment models is drawn with it (0 for none)
    void initAttackVariant();
    void dropWeapon();
    void msg_draw();
    int msg_load(char *buf);
    int msg_save(char *buf);
    int isEnemy(GameObject *other);
};

#endif
