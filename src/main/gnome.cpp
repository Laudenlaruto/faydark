// Unit main/Gnome.
#include "monsters.h"
#include "debugrecall.h"

// Picks its chunk set: one of several bits by its type.
void Gnome::initType()
{
    if (f3C4 == 0)
        chunkSet = 1 << (eRand() % 9 + 14);
    else if (f3C4 == 1)
        chunkSet = 1 << ((eRand() & 1) + 12);
    else
        chunkSet = 1 << (eRand() % 12);
}

// When another gnome runs into it (outside cutscenes) while neither is stunned, it links that gnome and is stunned for
// 3 to 6 seconds.
void Gnome::msg_collision(GameObject *other)
{
    if (cutMode == 0 && f3CC < stunStart && other) {
        if (typeid(*other) == typeid(Gnome) && ((Gnome *)other)->f3CC < ((Gnome *)other)->stunStart) {
            listDestroy(&list3C8);
            listOnewayLink(&list3C8, &other->list00, other);
            setState(13);
            f3CC = stunStart + eRand() % 180 + 180;
        }
    }
    Creature::msg_collision(other);
}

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
