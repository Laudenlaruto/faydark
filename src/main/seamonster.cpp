// SeaMonster (main/SeaMonster).
#include "monsters.h"

extern "C" int sprintf(char *, const char *, ...);
extern const char D_0046EB90[];  // "MBSeaMonster%d"
extern char minibossName[] asm("buffer.1056_007D6DD0");

void SeaMonster::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

const char *SeaMonster::getMinibossName()
{
    sprintf(minibossName, D_0046EB90, miniboss);
    return minibossName;
}
