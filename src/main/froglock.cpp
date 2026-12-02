// Unit main/Froglock.
#include "monsters.h"

// Writes the words at 0x3C0 and 0xD0 after the creature's own state.
int Froglock::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and picks the attack variant again; a froglock that was in state 10 comes back with f3C0 cleared.
int Froglock::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int v = *(int *)(buf - 4);
    buf += 4;
    f3C0 = v;
    *(int *)&fD0 = *(int *)(buf - 4);
    initAttackVariant();
    if (state == 10)
        f3C0 = 0;
    return buf - start;
}

// 1 while it is in the water: not yet out of it (f450 clear) with the dust off (quiet set), or f452 set with f451 clear.
int Froglock::bCrossingWater()
{
    if (f450 == 0 && quiet != 0)
        return 1;
    if (f452 != 0 && f451 == 0)
        return 1;
    return 0;
}
