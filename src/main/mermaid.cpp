// Mermaid (main/Mermaid).
#include "monsters.h"

extern GameObject::resourceMap mermaidResourceMap[];
void objectAddToSlowRunList(GameObject *o);

#ifdef NONMATCHING
// Needs `Mermaid(Point3 pos, short heading, char **tags);` in monsters.h's Mermaid (left out while unmatched).
// 65/71 aligned, same size: only the float registers differ (retail keeps 1.2 in $f1 and 1.0 in $f2; ours the reverse),
// whatever the order of the stores.
Mermaid::Mermaid(Point3 pos, short heading, char **tags) : Creature(pos, heading, mermaidResourceMap, 10.0f, tags)
{
    c28 = 50;
    c29 = 50;
    turnSpeed = 1.2f;
    flags64 |= 0x200040000LL;
    radius = 25.0f;
    speedScale = 1.0f;
    createdFrame = frameNm;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[11].anim, 1);
    objectAddToSlowRunList(this);
    finishConstruction();
}
#endif

void Mermaid::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);

void Mermaid::setState(int newState)
{
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x78);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[11].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        f100 = (GameObject *)(stunStart + eRand() % 0x78 + 300);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[10].anim, 0.3f, 0x803);
        break;
    case 5:
    case 8:
        animAddOneShot(&animation, (AnimationHeader *)resources[11].anim, 0.1f, 0.1f, 0x10);
        break;
    case 10:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[11].anim, 0.3f, 6);
        break;
    }
    state = newState;
}
