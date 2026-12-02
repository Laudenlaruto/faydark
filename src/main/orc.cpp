// Unit main/Orc.
#include "monsters.h"

// Saves what the orc keeps beyond the creature: f45C, f3CC, f458 and fD0.
int Orc::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f45C;
    buf += 4;
    *(int *)buf = f3CC;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; an orc in state 10 comes back with f464 cleared.
int Orc::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f45C = *(int *)(buf - 4);
    buf += 4;
    f3CC = *(int *)(buf - 4);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f458 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f464 = 0;
    return buf - start;
}
