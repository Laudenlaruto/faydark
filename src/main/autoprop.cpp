// Unit main/AutoProp.
#include "autoprop.h"

// Does nothing; the only code is the callee's copy of the by-value Point3.
void AddParticle::run(Point3 at)
{
}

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
