// Unit main/Soul: only what the other units need to name the class (typeid).
#ifndef SOUL_H
#define SOUL_H

#include "creature.h"

class Soul : public Creature {
public:
    void msg_trigger(int id);
    int msg_save(char *buf);
    int msg_load(char *buf);
    int demonNear();
};

#endif
