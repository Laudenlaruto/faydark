// Unit main/Cyclops.
#include "monsters.h"

// Reads the creature's state; a cyclops that was in state 10 comes back with its c28 byte at 0x78.
int Cyclops::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    if (state == 10)
        c28 = 0x78;
    return buf - start;
}
