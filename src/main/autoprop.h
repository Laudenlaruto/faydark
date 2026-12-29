// Unit main/AutoProp: only the parts the decompiled functions use so far.
#ifndef AUTOPROP_H
#define AUTOPROP_H

#include "light.h"
#include "creature.h"
#include "particle.h"

// A particle effect with an optional light, both switched together.
class AddParticle : public GameObject {
public:
    int f4C;                    // 0x4C
    int f50;                    // 0x50
    int hasLight;               // 0x54: nonzero when the light at 0x100 exists
    int f58;                    // 0x58
    int particle;               // 0x5C
    int f60;                    // 0x60
    char pad64[0x90 - 0x64];
    int f90;                    // 0x90
    char pad94[0x9C - 0x94];
    int f9C;                    // 0x9C
    char fA0;                   // 0xA0
    char padA1[0xAC - 0xA1];
    ParticleDef def;            // 0xAC
    int lit;                    // 0xFC: the light is switched on
    Light light;                // 0x100
    char pad13C[0x140 - 0x13C];
    int f140;                   // 0x140
    int f144;                   // 0x144: light radius
    char pad148[0x154 - 0x148];
    short lightCol[8];          // 0x154: red, green, blue, intensity, each followed by a pad short
    char pad164[0x184 - 0x164];
    static void *operator new(unsigned int n) throw() { return blockAlloc(n); }
    AddParticle(Point3 at, char **res);
    AddParticle(Point3 at, char **res, int n);
    virtual void draw(Point3 at, Point3 *offset, int flag);     // 0x88
    virtual void run(Point3 at);                                // 0x90
    void particleInit(char **res);
    void lightInit(char **res);
    void particleOn(bool on);
    void particleOff();
    void debugReport();
    int bEdit();
    void lightOn();
    void lightOff();
};

// The scripted props: the model at 0x90, the animation state of the subclasses behind it.
class AutoObject : public GameObject {
public:
    char modelName[0x90 - 0x4C];    // 0x4C
    _modelHeader *model;        // 0x90
    char pad94[0x98 - 0x94];
    AutoObject(char *name, Point3 pos, short heading, char **res);
    AnimationState anim;        // 0x98
    int fC0;                    // 0xC0: bit 0 = the trap is armed (AntTrap)
    char padC4[0xC8 - 0xC4];
    void msg_draw();
    void msg_run();
    int msg_save(char *buf);
    int msg_load(char *buf);
    _modelHeader *getModel();
};

// A prop that steps through states; subclasses override the two state hooks.
class AutoProp : public AutoObject {
public:
    char padC8[0xD0 - 0xC8];
    int fD0;                    // 0xD0: bit 0 set by the gate subclasses
    char padD4[0x118 - 0xD4];
    int f118;                  // 0x118: the trap subclasses keep their "player is near" flag here
    int f11C;                // 0x11C: bit 0x10 = advance when poked, bit 0x40 = advance when triggered
    int f120;                   // 0x120
    int f124;                   // 0x124
    AnimationHeader *f128;     // 0x128
    char pad12C[0x13C - 0x12C];
    int f13C;                   // 0x13C: bit 2 set by the light/particle props
    char pad140[0x178 - 0x140];
    int state;                 // 0x178
    int f17C;                   // 0x17C: frames run
    char pad180[0x18C - 0x180];
    int doorId;                 // 0x18C: the world door this prop blocks
    AutoProp(char *name, Point3 pos, short heading, char **res);
    ~AutoProp();
    virtual void advanceState();        // 0x88
    virtual void setState(int s);       // 0x90
    virtual void setPassableState(bool passable);   // 0x98
    void msg_run();
    void msg_poke(int who);
    void msg_trigger(int id);
    void msg_hurt(float damage, GameObject *from, int kind);
    int msg_save(char *buf);
    int msg_load(char *buf);
#ifdef NONMATCHING
    int msg_getPokeName(unsigned short *buf, int n);
#endif
};

class AutoChest: public AutoObject {
public:
    long long fC8;              // 0xC8
    char padD0[0xD8 - 0xD0];
    int fD8;                    // 0xD8
    short fDC;                  // 0xDC
    char padDE[0xE4 - 0xDE];
    unsigned char bE4;          // 0xE4
    unsigned char bE5;          // 0xE5
    char padE6[0xE8 - 0xE6];
    int fE8;                    // 0xE8
    int fEC;                    // 0xEC
    char bF0;                   // 0xF0: 0 wood, 1 metal, 2 stone
    char padF1[0xF4 - 0xF1];
    AnimationHeader *openAnim;  // 0xF4
    void msg_run();
    void spawnItems();
    int msg_save(char *buf);
    int msg_load(char *buf);
    int msg_getPokeName(unsigned short *buf, int n);
    void msg_poke(int who);
    AutoChest(char *name, Point3 pos, short heading, char **res);
};

// Chest with a light/particle effect.
class AutoChestLP : public AutoChest {
public:
    AddParticle *effect;        // 0xF8
    AutoChestLP(char *name, Point3 pos, short heading, char **res);
    void msg_poke(int who);
    void msg_draw();
    void msg_run();
};

class AutoContainer : public AutoObject {
public:
    char padC8[0x124 - 0xC8];
    int contents;               // 0x124: bit 4 = poked
    float f128;                 // 0x128
    float f12C;                 // 0x12C
    int f130;                   // 0x130
#ifdef AUTOPROP_RUN             // autoprop.cpp
    int f134;                   // 0x134
    char inWater;               // 0x138: it stands in water
#else
    char pad134[0x13C - 0x134];
#endif
    int state;                  // 0x13C
    GameObject *f140;           // 0x140: owned objects, deleted with the container
    GameObject *f144;           // 0x144
    AutoContainer(char *name, Point3 pos, short heading, char **res);
    ~AutoContainer();
    void msg_run();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_poke(int who);
    int msg_getPokeName(unsigned short *buf, int n);
    void msg_collision(GameObject *other);
};

class AutoContainerLP : public AutoContainer {
public:
    AddParticle *effect;        // 0x148
    AutoContainerLP(char *name, Point3 pos, short heading, char **res);
    void msg_draw();
    void msg_run();
};

#ifdef AUTOPROP_RUN
struct PropStep {               // one state of a prop
    AnimationHeader *anim;
    int flags;                  // 1 = passable, 2 = its animation loops
};
struct PropSteps {              // where they stand in an AutoProp
    char pad[0x128];
    PropStep s[10];
};
#define STEP(i) ((PropSteps *)this)->s[i]
#endif

#endif
