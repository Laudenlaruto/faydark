// Unit main/UndeadKnight.
#include "creature.h"
#include "list.h"

// Links the knight to its horse (the list at 0x3C0, one way) and sets bit 0 of its flags.
void UndeadKnight::setHorse(Nightmare *horse)
{
    ListHead *list = (ListHead *)((char *)this + 0x3C0);
    listDestroy(list);
    listOnewayLink(list, (ListHead *)horse, horse);
    flags |= 1;
}
