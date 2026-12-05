// SeaMonster (main/SeaMonster).
#include "monsters.h"

extern "C" int sprintf(char *, const char *, ...);
extern const char D_0046EB90[];  // "MBSeaMonster%d"
extern char minibossName[] asm("buffer.1056_007D6DD0");

extern GameObject::resourceMap seamonsterResourceMap[];
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// Needs `SeaMonster(Point3 pos, short heading, char **tags);` and `int f3C0; // 0x3C0` in monsters.h's SeaMonster (left
// out while unmatched). 127/133 aligned, same size: only $f1/$f2 are swapped (retail keeps 1.2 in $f1 and 1.0 in $f2,
// like Mermaid::Mermaid); putting speedScale first fixes the registers but moves the lwc1/mtc1 and the stores.
SeaMonster::SeaMonster(Point3 pos, short heading, char **tags) : Creature(pos, heading, seamonsterResourceMap, 10.0f, tags)
{
    c28 = 0x41;
    c29 = 0x32;
    turnSpeed = 1.2f;
    radius = 35.0f;
    speedScale = 1.0f;
    createdFrame = frameNm;
    flags64 |= 0x8000040000LL;
    fE4 = 10.0f;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    f3C0 = 0;
    setParameters(9.0f, turnSpeed, 2.0f, speedScale, speedScale, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(4, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
    if ((int)(flags64 & 1)) {
        flags64 |= 0x20000000;
        speedScale = 1.15f;
        radius += 5.0f;
    }
}
#endif

void SeaMonster::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

const char *SeaMonster::getMinibossName()
{
    sprintf(minibossName, D_0046EB90, miniboss);
    return minibossName;
}
