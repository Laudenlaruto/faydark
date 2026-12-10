// Switch's constructor (unit main/Container), on its own: WorldPart's constructor is inlined in it (see
// floorswitchctor.cpp).
#include "worldpartinline.h"

// Pulled by poking; a world part whose collision is lifted once thrown.
Switch::Switch(Point3 pos, char **tags) : WorldPart(pos, 0, tags)
{
    flags |= 0x100000;
}
