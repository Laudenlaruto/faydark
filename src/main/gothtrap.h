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

// A prop with a light and a particle effect (its constructor lives in another unit).
class AutoPropLP : public AutoProp {
public:
    char pad190[0x1B8 - 0x190];
    int tint[4];                // 0x1B8
    char pad1C8[0x1D0 - 0x1C8];
    AutoPropLP(char *name, Point3 pos, short heading, char **res);
    ~AutoPropLP();              // out of line (autoprop.cpp)
};

class EggSack : public AutoPropLP {
public:
    EggSack(char *name, Point3 pos, short heading, char **res);
};

class GothTrap : public AutoProp {
public:
    float baseHeight;           // 0x190: the door's height when it is not sunk or raised
    GothTrap(char *name, Point3 pos, short heading, char **res);
    void setPassableState(bool passable);
};

class AntTrap : public AutoProp {
public:
    char pad190[0x198 - 0x190];
    AnimationHeader *trapAnim;  // 0x198: anttrapa.anm
    AntTrap(char *name, Point3 pos, short heading, char **res);
#ifdef ANTTRAP_RUN              // anttraprun.cpp: keeps the destructor and the type_info in their own files
    ~AntTrap();
#endif
    void msg_run();
};

class HateHole : public AutoProp {
public:
    char pad190[0x198 - 0x190];
    float doorHeight;           // 0x198
    HateHole(char *name, Point3 pos, short heading, char **res);
    void setPassableState(bool passable);
};

class HateBridge : public AutoProp {
public:
    float baseHeight;           // 0x190: the door's height when it is not sunk or raised
    HateBridge(char *name, Point3 pos, short heading, char **res);
    void msg_run();
    void setPassableState(bool passable);
};

class HateGate : public AutoProp {
public:
    char pad190[0x198 - 0x190];
    FxCreatureState fx;         // 0x198
    HateGate(char *name, Point3 pos, short heading, char **res);
    void msg_run();
};

class HateInto : public AutoProp {
public:
    char pad190[0x198 - 0x190];
    FxCreatureState fx;         // 0x198
    HateInto(char *name, Point3 pos, short heading, char **res);
    void msg_run();
};

#endif
