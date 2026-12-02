// Unit main/AutoProp: only the parts the decompiled functions use so far.
#ifndef AUTOPROP_H
#define AUTOPROP_H

#include "light.h"

// A particle effect with an optional light, both switched together.
class AddParticle {
public:
    char pad00[0x54];
    int hasLight;               // 0x54: nonzero when the light at 0x100 exists
    char pad58[0xFC - 0x58];
    int lit;                    // 0xFC: the light is switched on
    Light light;                // 0x100
    void run(Point3 at);
    void lightOn();
    void lightOff();
};

#endif
