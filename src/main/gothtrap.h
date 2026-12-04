// GothTrap (main/GothTrap): props that switch something on while the player is near.
#ifndef GOTHTRAP_H
#define GOTHTRAP_H

#include "autoprop.h"
#include "vec.h"

void objectAlwaysDraw(GameObject *obj);
void objectCancelAllAlwaysDraw();

class HateBridge : public AutoProp {
public:
    void msg_run();
};

class HateGate : public AutoProp {
public:
    void msg_run();
};

class HateInto : public AutoProp {
public:
    void msg_run();
};

#endif
