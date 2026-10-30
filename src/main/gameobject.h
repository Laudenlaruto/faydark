// main/GameObject: the GameObject base (declared in creature.h for now) and the
// small classes of this unit that add no data to it (size 0x4C).
#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "creature.h"
#include "light.h"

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

class Timer : public GameObject {
public:
    int f4C;
    int f50;
    GameObject *clone();
};

class Counter : public GameObject {
public:
    int f4C;
    GameObject *clone();
};

class Fire : public GameObject {
public:
    unsigned short f4C;
    GameObject *clone();
};

class Lever : public GameObject {
public:
    float f4C;
    unsigned char f50;
    unsigned char f51;
    GameObject *clone();
};

class Switch : public GameObject {
public:
    unsigned short f4C;
    unsigned short f4E;
    GameObject *clone();
};

class ShopDaemon : public GameObject {
public:
    int f4C;
    GameObject *clone();
};

class Weather : public GameObject {
public:
    int f4C;
    int f50;
    float f54;
    unsigned short f58;
    GameObject *clone();
};

class WorldPart : public GameObject {
public:
    unsigned short f4C;
    unsigned short f4E;
    GameObject *clone();
};

class IceChunk : public GameObject {
public:
    unsigned short f4C;
    GameObject *clone();
};

class MissileTrap : public GameObject {
public:
    unsigned short f4C;
    unsigned short f4E;
    GameObject *clone();
};

class Candle2 : public GameObject {
public:
    unsigned char f4C;
    unsigned char f4D;
    GameObject *clone();
};

class VehicleBodySphere : public GameObject {
public:
    void *f4C;
    float f50;
    GameObject *clone();
};

class WaterSpout : public GameObject {
public:
    Point3 f4C;
    unsigned char f58;
    unsigned char f59;
    GameObject *clone();
};

class GlowingShaft : public GameObject {
public:
    int f4C;
    int f50;
    unsigned short f54;
    unsigned short f56;
    unsigned short f58;
    GameObject *clone();
};

class LooseFire : public GameObject {
public:
    ListHead f4C;
    int f50;
    GameObject *clone();
};

class Projectile : public GameObject {
public:
    ListHead f4C;
    unsigned char f50;
    GameObject *clone();
};

class GlowingCylinder : public GameObject {
public:
    int f4C;
    unsigned short f50;
    unsigned short f52;
    unsigned short f54;
    int f58;
    int f5C;
    GameObject *clone();
};

class FireBomb : public GameObject {
public:
    unsigned char f4C;
    unsigned char f4D;
    unsigned char f4E;
    unsigned char f4F;
    int f50;
    int f54;
    GameObject *clone();
};

class dustCloud : public GameObject {
public:
    Point3 f4C;
    int f58;
    int f5C;
    float f60;
    int f64;
    int f68;
    GameObject *clone();
};

class FireBombletJr : public GameObject {
public:
    Point3 f4C;
    unsigned char f58;
    unsigned char f59;
    unsigned short f5A;
    unsigned short f5C;
    float f60;
    long long f68;
    GameObject *clone();
};

class FireTrail : public GameObject {
public:
    Point3 f4C;
    int f58;
    unsigned char f5C;
    ListHead f60;
    GameObject *clone();
};

class FireTrailMaker : public GameObject {
public:
    int f4C;
    int f50;
    int f54;
    ListHead f58;
    ListHead f5C;
    unsigned short f60;
    unsigned short f62;
    unsigned short f64;
    unsigned short f66;
    float f68;
    ListHead f6C;
    GameObject *clone();
};

struct WaveEntry {
    int f00[9];
};

class WaveMaker : public GameObject {
public:
    WaveEntry waves[50];   // 0x4C
    unsigned short f754;
    unsigned short f756;
    int f758;
    int f75C;
    float f760;
    void *f764;
    GameObject *clone();
};

class Candle : public GameObject {
public:
    Light light;           // 0x4C
    int f88;
    unsigned char f8C;
    unsigned char f8D;
    int f90;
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
