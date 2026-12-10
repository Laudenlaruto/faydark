// DoorSwing's constructor (unit main/Container), on its own: WorldPart's constructor is inlined in it (see
// floorswitchctor.cpp).
#include "worldpartinline.h"

extern char D_00485360[];   // "disable"

// A swinging door: collision on again after the part's setup; a disabled one deletes itself.
DoorSwing::DoorSwing(Point3 pos, char **tags) : WorldPart(pos, 0, tags)
{
    worldSetDoorCollision(world, f4C, 1);
    if (findTagInt(D_00485360, 0))
        objectAddToDeleteList(this);
}
