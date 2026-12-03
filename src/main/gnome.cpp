// Unit main/Gnome.
#include "monsters.h"

// When it is not stunned and a gnome in state 13 touches it, it links that gnome and takes on its stun time plus 60.
void Gnome::msg_moveCollision(GameObject **others)
{
    if (f3CC < stunStart && *others && typeid(**others) == typeid(Gnome) && ((Creature *)*others)->state == 13) {
        listDestroy(&list3C8);
        listOnewayLink(&list3C8, &(*others)->list00, *others);
        setState(13);
        if (list3C8.first)
            f3CC = ((Gnome *)list3C8.first->object)->f3CC + 60;
    }
    Creature::msg_moveCollision(others);
}
