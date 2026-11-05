// Generator (main/Generator): spawns creatures when triggered.
#ifndef GENERATOR_H
#define GENERATOR_H

#include "creature.h"

// The list a generator keeps its spawned objects in; unlike the plain ListHead it starts out empty.
struct SpawnList : ListHead {
    SpawnList() { first = 0; }
};

class Generator : public Creature {
public:
    char *spawnName;            // 0x3C0: name of the object to create
    int interval;               // 0x3C4: 600 at construction
    int f3C8;                   // 0x3C8: copy of stunStart at construction
    int f3CC;                   // 0x3CC: 4 at construction
    int saved;                  // 0x3D0
    int spawnFlags;             // 0x3D4: bit 0 = spawn on trigger, bit 1 = radius trigger
    SpawnList spawned;          // 0x3D8: objects created by this generator (msg_run: listDestroy, listOnewayLink)

    Generator(Point3 pos, short heading, char **tags);
    GameObject *clone();
    void msg_run();
    void msg_trigger(int id);
    void setState(int state);
    int msg_save(char *buf);
    int msg_load(char *buf);
};

extern "C" int strcasecmp(const char *a, const char *b);
extern const char D_0046DED0[];  // "generator"
extern const char D_0046DEE0[];  // "triggerable"
extern const char D_0046DEF0[];  // "radiustrigger"
extern const char D_00485230[];  // "ant"
extern const float D_00480D60;   // hitscan radius when the generator waits for a radius trigger
extern const float D_00480D64;   // hitscan radius otherwise

GameObject *objectCreateByName(char *name, Point3 pos, short heading, char **tags);

#endif
