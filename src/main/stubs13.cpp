// Small member functions of monsters, props and vehicles (stand-in classes; layouts only as far as used).
#include "creature.h"

extern int frameNm;
void soundStopSound(int id);

struct Commander {
    char pad000[0xC];
    GameObject *obj;            // 0xC
};

extern ListHead alwaysDrawList;

#ifdef NONMATCHING
// 12/15: retail uses v1 for the flags temp (listOnewayLink returns a pointer there; creature.h declares void)
void objectAlwaysDraw(GameObject *o)
{
    listOnewayLink(&alwaysDrawList, (ListHead *)o, o);
    o->flags |= 2;
}
#endif

class VehicleBodySphere : public GameObject {
public:
    GameObject *owner;          // 0x4C
    void msg_collision(GameObject *o);
};
#ifdef NONMATCHING
// retail keeps `owner` in a2 instead of a1 (9/12 identical)
void VehicleBodySphere::msg_collision(GameObject *o) { owner->vfn5(); }
#endif

class Orc {
public:
    char pad000[0x468];
    Commander *commander;       // 0x468
    int commanderValid();
};
int Orc::commanderValid()
{
    if (commander && !(commander->obj->flags & 8))
        return 1;
    return 0;
}

class WoodElfSoldier {
public:
    char pad000[0x3C0];
    Commander *commander;       // 0x3C0
    int commanderValid();
};
int WoodElfSoldier::commanderValid()
{
    if (commander && !(commander->obj->flags & 8))
        return 1;
    return 0;
}

class Skeleton {
public:
    char pad000[0x3C0];
    struct SkelCommander {
        char pad000[0xC];
        Skeleton *skel;         // 0xC
    } *commander;               // 0x3C0
    int bIsCircular(Skeleton *a, Skeleton *b);
};
int Skeleton::bIsCircular(Skeleton *a, Skeleton *b)
{
    if (!a)
        return 1;
    if (!a->commander)
        return 0;
    if (a->commander->skel == b)
        return 1;
    return bIsCircular(a->commander->skel, b);
}

class NPC {
public:
    char pad000[0xC];
    int flags;                  // 0xC
    char pad010[0x46C - 0x10];
    void *vehicle;              // 0x46C
};

class Vehicle {
public:
    char pad000[0x328];
    float f328;                 // 0x328
    char pad32C[0x3D0 - 0x32C];
    int maxPassengers;          // 0x3D0
    int passengers;             // 0x3D4
    char pad3D8[0x864 - 0x3D8];
    int hasDriver;              // 0x864

    void AddNPCDriver(NPC *npc);
    int haveRoom();
};

void Vehicle::AddNPCDriver(NPC *npc)
{
    hasDriver = 1;
    npc->vehicle = this;
    npc->flags = (npc->flags | 1) & 0xFFEFFFFF;
}

#ifdef NONMATCHING
// register allocation: retail copies `this` to a1 first (2/13 identical)
int Vehicle::haveRoom()
{
    if (passengers < maxPassengers) {
        if (f328 == 0.0f)
            return 1;
    }
    return 0;
}
#endif

class AutoProp {
public:
    char pad000[0xC];
    int flags;                  // 0xC
    void setPassableState(bool b);
};

class HackDoor : public AutoProp {
public:
    void setPassableState(bool b);
};
void HackDoor::setPassableState(bool b)
{
    AutoProp::setPassableState(b);
    flags |= 1;
}

class LavaTractor {
public:
    char pad000[0x938];
    int sound1;                 // 0x938
    int sound2;                 // 0x93C
    void eventDeActivate();
};
void LavaTractor::eventDeActivate()
{
    soundStopSound(sound1);
    soundStopSound(sound2);
}

struct WebTarget {
    char pad000[0xC];
    struct Owner {
        char pad000[0xC];
        int flags;              // 0xC
        char pad010[0x2F4 - 0x10];
        int f2F4;               // 0x2F4
    } *owner;                   // 0xC
};

class Web {
public:
    char pad000[0xC];
    int f0C;                    // 0xC
    char pad010[0x1C - 0x10];
    WebTarget *target;          // 0x1C
    char pad020[0x2C - 0x20];
    int active;                 // 0x2C

    void breakWeb();
};
void Web::breakWeb()
{
    if (f0C && target) {
        WebTarget::Owner *o = target->owner;
        if (o->flags & 0x20)
            o->f2F4 = 0;
    }
    active = 0;
}

class AddParticle {
public:
    char pad000[0x5C];
    int f5C;                    // 0x5C
    int f60;                    // 0x60
    char pad064[0x90 - 0x64];
    int f90;                    // 0x90
    char pad094[0x9C - 0x94];
    int f9C;                    // 0x9C
    char fA0;                   // 0xA0

    void particleOn(bool on);
};
void AddParticle::particleOn(bool on)
{
    f60 = on;
    f5C = 1;
    if (on) {
        fA0 = 1;
        f9C = frameNm + f90;
    }
}

class MaleDarkElf {
public:
    char pad000[0x4C];
    char miniboss;              // 0x4C
    void initMiniboss();
};
unsigned int GameObject_eRand(MaleDarkElf *o) asm("eRand__10GameObject");

void MaleDarkElf::initMiniboss() { miniboss = (GameObject_eRand(this) & 0xF) + 1; }
