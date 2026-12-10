// FloorSwitch's constructor (unit main/Container), on its own: it has WorldPart's constructor inlined, which container.cpp
// cannot do without dropping the out-of-line copy.
#include "gameobject.h"
#include "map.h"

void worldSetDoorCollision(_worldHeader *w, int door, int on);
int worldGetDoorHeight(_worldHeader *w, int door);

extern char D_00485358[];   // "name"
int worldFindClosestDoor(_worldHeader *w, Point3 pos);
void objectAddToDeleteList(GameObject *o);
void objectAddToMediumRunList(GameObject *o);

inline WorldPart::WorldPart(Point3 pos, resourceMap *res, char **tags) : GameObject(pos, res, tags)
{
    flags |= 0x100003;
    if (findTagString(D_00485358, 0))
        flags &= ~0x100000;
    f4C = worldFindClosestDoor(world, this->pos);
    worldSetDoorCollision(world, f4C, 1);
    f4E = worldGetDoorHeight(world, f4C);
    if (f4C < 0)
        objectAddToDeleteList(this);
}

FloorSwitch::FloorSwitch(Point3 pos, char **tags) : WorldPart(pos, 0, tags)
{
    objectAddToMediumRunList(this);
}
