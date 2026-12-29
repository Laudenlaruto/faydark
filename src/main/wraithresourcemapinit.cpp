// The start-up code of the unit that begins with wraithResourceMap: the list of the wraiths.
#include "monsters.h"

// What it loads.
GameObject::resourceMap wraithResourceMap[] = {
    {(int)"wraith.lmp", 0},
    {(int)"wraith.vif", 0},
    {(int)"wraith.tex", 0},
    {(int)"attack1.anm", 0},
    {(int)"death.anm", 0},
    {(int)"deathtouch.anm", 0},
    {(int)"fly.anm", 0},
    {(int)"forward.anm", 0},
    {(int)"hitreaction.anm", 0},
    {(int)"idle1.anm", 0},
    {(int)"idle2.anm", 0},
    {0, 0},
};

ListHead Wraith::s_rWraithList[60];
