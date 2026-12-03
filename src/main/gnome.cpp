// Unit main/Gnome.
#include "monsters.h"
#include "debugrecall.h"

extern GameObject::resourceMap gnomeResourceMap[];
extern const char D_0046F310[];  // "gnomesoldier"
extern const char D_0046F320[];  // "gnomeworker"
extern const char D_0046F330[];  // "gnomepeasant"
int strticmp(const char *a, const char *b);
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// Needs `Gnome(Point3 pos, short heading, char **tags, char *name);` in monsters.h's Gnome; declared there, an unmatched
// constructor shifts the build (netPlayerIsLocal), so the declaration waits for the match.
// 94/118 aligned, same size: only the order/registers of the field stores before setParameters differ (retail keeps 15
// and 9 in the same register and builds the flags first).
// A gnome of a random kind, or the kind the name says (soldier, worker or peasant).
Gnome::Gnome(Point3 pos, short heading, char **tags, char *name) : Creature(pos, heading, gnomeResourceMap, 10.0f, tags)
{
    c28 = 15;
    radius = 15.0f;
    flags |= 0x1000000;
    flags64 |= 0x400040000LL;
    fAC = 9;
    createdFrame = frameNm;
    charmTimer = -1;
    turnSpeed = 1.2f;
    list3C8.first = 0;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f3CC = 0;
    setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, 1);
    f3C4 = eRand() % 3;
    if (!strticmp(name, D_0046F310))
        f3C4 = 0;
    else if (!strticmp(name, D_0046F320))
        f3C4 = 1;
    else if (!strticmp(name, D_0046F330))
        f3C4 = 2;
    initType();
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[3].anim, 1);
    objectAddToSlowRunList(this);
    finishConstruction();
}
#endif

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
