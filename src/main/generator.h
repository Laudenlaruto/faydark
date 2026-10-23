// Generator (main/Generator): spawns creatures when triggered.
#ifndef GENERATOR_H
#define GENERATOR_H

#include "creature.h"

class Generator : public Creature {
public:
    char pad380[0x3C0 - 0x380];
    char *spawnName;            // 0x3C0: name of the object to create
    char pad3C4[0x3D0 - 0x3C4];
    int saved;                  // 0x3D0
    int spawnFlags;             // 0x3D4: bit 0 = spawn on trigger

    void msg_trigger(int id);
    void setState(int state);
    int msg_save(char *buf);
    int msg_load(char *buf);
};

GameObject *objectCreateByName(char *name, Point3 pos, short heading, char **tags);

#endif
