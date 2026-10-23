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
    const char *getMinibossName();
};

#endif
