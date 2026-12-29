// GothTrap (main/GothTrap): props that switch something on while the player is near.
#ifndef GOTHTRAP_H
#define GOTHTRAP_H

#include "autoprop.h"
#include "creature.h"  // FxCreatureState
#include "vec.h"

void objectAlwaysDraw(GameObject *obj);
void objectCancelAllAlwaysDraw();

class HackDoor : public AutoProp {
public:
    HackDoor(char *name, Point3 pos, short heading, char **res);
};

class EggSack : public AutoPropLP {
public:
    EggSack(char *name, Point3 pos, short heading, char **res);
};

class GothTrap : public AutoProp {
public:
    GothTrap(char *name, Point3 pos, short heading, char **res);
    void setPassableState(bool passable);
};

class AntTrap : public AutoProp {
public:
    AnimationHeader *trapAnim;  // 0x198: anttrapa.anm
    AntTrap(char *name, Point3 pos, short heading, char **res);
#ifdef ANTTRAP_RUN              // anttraprun.cpp: keeps the destructor and the type_info in their own files
    ~AntTrap();
#endif
    void msg_run();
};

class HateHole : public AutoProp {
public:
    float floorHeight;          // 0x198: the height of its door
    HateHole(char *name, Point3 pos, short heading, char **res);
    void setPassableState(bool passable);
};

class HateBridge : public AutoProp {
public:
    HateBridge(char *name, Point3 pos, short heading, char **res);
    void msg_run();
    void setPassableState(bool passable);
};

class HateGate : public AutoProp {
public:
    FxCreatureState fx;         // 0x198
    HateGate(char *name, Point3 pos, short heading, char **res);
    void msg_run();
};

class HateInto : public AutoProp {
public:
    FxCreatureState fx;         // 0x198
    HateInto(char *name, Point3 pos, short heading, char **res);
    void msg_run();
};

#endif
