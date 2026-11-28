// Unit main/Badger.
#include "monsters.h"

// Draws the badger, with its second texture (the hurt one) once it is down to a quarter of its hit points.
void Badger::msg_draw()
{
    if (hitPoints < maxHitPoints * 0.25f)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[3].anim, 0);
    else
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}
