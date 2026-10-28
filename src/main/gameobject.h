// main/GameObject: the GameObject base (declared in creature.h for now) and the
// small classes of this unit that add no data to it (size 0x4C).
#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "creature.h"

class Blocker : public GameObject {
public:
    GameObject *clone();
};

class Player1 : public GameObject {
public:
    GameObject *clone();
};

class charAmbient_Light : public GameObject {
public:
    GameObject *clone();
};

class charDirectional_Light : public GameObject {
public:
    GameObject *clone();
};

class charDirectional_LightD : public GameObject {
public:
    GameObject *clone();
};

class PokeReflector : public GameObject {
public:
    GameObject *clone();
};

class ShockProjectile : public GameObject {
public:
    GameObject *clone();
};

// Spatial grids and name hashes of the object system.
extern GameObject *objectGrid[120][120];
extern GameObject *ghostObjectGrid[120][120];
extern GameObject *objectHash[512];
extern GameObject *stringHash[512];
extern int offTheGrid_00486890;
extern int objectStrings;
extern const char _ctype_[];

void runObjectsTask();
void drawObjectsTask();
void engineAddTask(void (*task)(), int priority, char *name, int flags);

void objectInit();
void objectRemoveString(char *name, GameObject *obj);

#endif
