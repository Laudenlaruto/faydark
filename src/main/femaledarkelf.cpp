// main/FemaleDarkElf
#include "monsters.h"

// Reads the creature, then the elf's own words, and sets its type again.
int FemaleDarkElf::msg_load(char *buf)
{
    char *start = buf;
    int t, a;
    buf += Creature::msg_load(buf);
    buf += 4;
    a = *(int *)(buf - 4);
    buf += 4;
    f3C0 = a;
    f3C4 = *(int *)(buf - 4);
    buf += 4;
    t = *(int *)(buf - 4);
    buf += 4;
    f450 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    return buf - start;
}
