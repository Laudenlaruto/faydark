// main/map: the automap.
#include "map.h"

void map::init(int level)
{
    iconListCount = 0;
    revealed = 0;
}

int map::isRevealed() { return revealed; }
