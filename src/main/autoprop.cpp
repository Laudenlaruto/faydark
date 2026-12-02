// Unit main/AutoProp.
#include "autoprop.h"

// Switches the light on (and marks it lit) if there is one.
void AddParticle::lightOn()
{
    if (lit == 0)
        lit = 1;
    if (hasLight)
        lightActivate(&light);
}

// Switches the light off (and clears the mark) if there is one.
void AddParticle::lightOff()
{
    if (lit != 0)
        lit = 0;
    if (hasLight)
        lightDeactivate(&light);
}
