// The run, delete and always-draw lists of the object system (main/GameObject_2).
#ifndef OBJECTLISTS_H
#define OBJECTLISTS_H

#include "gameobject.h"

extern ListHead runList;
extern ListHead deleteList;
extern ListHead alwaysDrawList;
extern ListHead slowRunList[60];        // objects that run once every 60 frames, one list per frame
extern ListHead mediumRunList[15];
extern int slowListCycle;
extern int mediumListCycle;
extern int objectIgnoreFlags;

#endif
