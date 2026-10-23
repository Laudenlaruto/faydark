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

#endif
