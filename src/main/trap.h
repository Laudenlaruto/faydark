// Trap (unit main/Container): an invisible box that hurts each player who steps into it.
#ifndef TRAP_H
#define TRAP_H

#include "creature.h"

class Trap : public GameObject {
public:
    char wasInside[4];          // 0x4C: per player: he was in the box a frame ago
    Trap(Point3 pos, short heading, char **tags);
    void msg_run();
    void msg_draw();
};

#endif
