// Unit main/MummyKing.
#include "creature.h"

// Whether the king may spawn a snake: not once the int at 0x46C reaches stunStart, then while one of the
// per-player ints at 0x470 is still 0.
int MummyKing::bSpawnSnake()
{
    if (*(int *)((char *)this + 0x46C) >= stunStart)
        return 0;
    for (int i = 0; i < nmPlayers; i++) {
        if (*(int *)((char *)this + 0x470 + i * 4) == 0)
            return 1;
    }
    return 0;
}
