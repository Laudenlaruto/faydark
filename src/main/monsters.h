// Simple monster classes (main/Mermaid, main/Nightmare, main/SeaMonster): only the members decompiled so far.
#ifndef MONSTERS_H
#define MONSTERS_H

#include "creature.h"

class Mermaid : public Creature {
public:
    void msg_draw();
};

class Nightmare : public Creature {
public:
    void msg_draw();
};

class Ghoul : public Creature {
public:
    void msg_draw();
};

class BlackWidow : public Creature {
public:
    void msg_draw();
};

class Vampire : public Creature {
public:
    void msg_draw();
};

class Cthulu : public Creature {
public:
    void msg_draw();
};

class SeaMonster : public Creature {
public:
    void msg_draw();
    void initMiniboss();
    const char *getMinibossName();
};

class SmallSpider : public Creature {
public:
    void msg_draw();
};

class WoodElfSoldier : public Creature {
public:
    void msg_draw();
    void drawArrow();
};

class Scorpion : public Creature {
public:
    char pad4D[0x3C0 - sizeof(Creature)];
    signed char variant;        // 0x3C0
    void msg_draw();
};

void modelSetShadowScale(float f);
void modelSetShadowBrightness(float f);
void modelResetOptionalParams();

class Cyclops : public Creature {
public:
    void msg_draw();
    void initMiniboss();
    const char *getMinibossName();
};

class Wraith : public Creature {
public:
    void initMiniboss();
    const char *getMinibossName();
};

class MaleDarkElf : public Creature {
public:
    void initMiniboss();
    const char *getMinibossName();
};

class Orc : public Creature {
public:
    void initMiniboss();
    const char *getMinibossName();
};

class Goblin : public Creature {
public:
    void initMiniboss();
    const char *getMinibossName();
};

class Mummy : public Creature {
public:
    void initMiniboss();
    const char *getMinibossName();
};

#endif
