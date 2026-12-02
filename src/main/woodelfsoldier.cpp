// Unit main/WoodElfSoldier.
#include "monsters.h"
#include "list.h"

// Picks the model chunks of its variant (0: 0x80, 1: 0x100 and it becomes a commander, 3: 0x4000, else 0x200).
void WoodElfSoldier::initType()
{
    if (variant == 0) {
        chunkSet = 0x80;
    } else if (variant == 1) {
        addCommander();
        chunkSet = 0x100;
    } else if (variant == 3) {
        chunkSet = 0x4000;
    } else {
        chunkSet = 0x200;
    }
}

// Links itself and the commander found for it to each other (the list at 0x3C0 of each); 1 when there is one, else 0.
int WoodElfSoldier::joinCommander()
{
    WoodElfSoldier *c = findCommander();
    if (c) {
        listOnewayLink((ListHead *)((char *)this + 0x3C0), (ListHead *)c, c);
        listOnewayLink((ListHead *)((char *)c + 0x3C0), (ListHead *)this, this);
        return 1;
    }
    return 0;
}

// Cuts the mutual link to its commander: both lists (the commander's at 0x3C0 too) are destroyed and cleared.
void WoodElfSoldier::leaveCommander()
{
    if (*(ListNode **)((char *)this + 0x3C0)) {
        ListHead *mine = (ListHead *)((char *)this + 0x3C0);
        ListHead *other = (ListHead *)((char *)mine->first->object + 0x3C0);
        listDestroy(other);
        other->first = 0;
        listDestroy(mine);
        mine->first = 0;
    }
}
