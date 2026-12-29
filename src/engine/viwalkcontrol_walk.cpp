// VIWalkControl::Walk: a step.
#include "viwalkcontrol.h"

int VIWalkControl::Walk(float x, float y)
{
    VIVect3 step;
    VIVect3 unused;
    if ((state & WALK_ONFLOOR) || (state & WALK_BLOCKED) || (state & WALK_UNDER) || (state & WALK_SURFACE)) {
        step.Set((x >? -1.0f) <? 1.0f, (y >? -1.0f) <? 1.0f, 0.0f);
        if (step.Magnitude() > 1.0f)
            step.Normalize();
        if (!((state & WALK_UNDER) || (state & WALK_SURFACE)))
            force.AddScaled(forward, walkForce * step.x);
        else
            force.AddScaled(look, walkForce * step.x);
        force.AddScaled(side, walkForce * step.y);
    }
    return 0;
}
