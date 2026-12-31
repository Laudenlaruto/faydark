// The start-up code of the unit that begins with wraithResourceMap: the list of the wraiths.
#include "monsters.h"

// What it loads.
GameObject::resourceMap wraithResourceMap[] = {
    {"wraith.lmp", 0},
    {"wraith.vif", 0},
    {"wraith.tex", 0},
    {"attack1.anm", 0},
    {"death.anm", 0},
    {"deathtouch.anm", 0},
    {"fly.anm", 0},
    {"forward.anm", 0},
    {"hitreaction.anm", 0},
    {"idle1.anm", 0},
    {"idle2.anm", 0},
    {0, 0},
};

ListHead Wraith::s_rWraithList[60];
