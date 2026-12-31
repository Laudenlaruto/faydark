// Unit main/Soul: only what the other units need to name the class (typeid).
#ifndef SOUL_H
#define SOUL_H

#include "creature.h"

struct SoulOwner {
    char pad00[0xC];
    Minion *minion;             // 0xC
};

class Soul : public Creature {
public:
    SoulOwner *owner;           // 0x3C0: set while it is carried by a minion
#ifdef SOUL_RUN
    ListHead prey;              // 0x3C4: whom it is thrown at
#else
    int f3C4;                   // 0x3C4
#endif
    char f3C8[0x10];            // 0x3C8: nothing uses it (createByName makes room for it)
    Soul(Point3 pos, short h, char **tags, Minion *minion);
    void setState(int newState);
    void msg_draw();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
    int msg_save(char *buf);
    int msg_load(char *buf);
    int demonNear();
#ifdef SOUL_RUN  // soulrun.cpp
    void msg_run();
#endif
};

#endif
