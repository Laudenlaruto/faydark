// Unit main/LavaMonster.
#include "monsters.h"

// Writes whether its attacks carry attribute 0x15 after the creature's own state.
int LavaMonster::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = getAttribute(&attack, 0x15) != 0;
    buf += 4;
    return buf - start;
}
