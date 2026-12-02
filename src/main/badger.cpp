// Unit main/Badger.
#include "monsters.h"

void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);

// The badger's states: 0 idle, 1 and 7 wander / pause (both end with an animation sync), 3 walk, 5 and 9 the same idle
// transition, 6 and 13..16 one-shot animations (clearing f3C0), 8 a one-shot that waits for the current one (states 6 and 9),
// 10 dying (drops treasure, plays one of two death animations, then calls vfnC0). Other states are taken as they are.
void Badger::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.1f, 3);
        f100 = (GameObject *)(stunStart + 0xB4);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[18].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 7:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0x803);
        f100 = (GameObject *)(stunStart + 0x3C);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        if (state != 3 && state != 6 && state != 14 && state != 15 && state != 16 && state != 13)
            animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.2f, 0x803);
        animGlobalSync(&animation);
        break;
    case 6:
        animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 0x808);
        f3C0 = 0;
        break;
    case 14:
        animAddOneShot(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 0.1f, 0x4808);
        f3C0 = 0;
        break;
    case 15:
        animAddOneShot(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 0.1f, 0x4808);
        f3C0 = 0;
        break;
    case 16:
        animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 0.1f, 0x808);
        f3C0 = 0;
        break;
    case 13:
        animAddOneShot(&animation, (AnimationHeader *)resources[10].anim, 0.1f, 0.1f, 0x808);
        f3C0 = 0;
        break;
    case 8:
        if ((state == 6 && (animation.status & 8)) || state == 9)
            newState = state;
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0.1f, 0x10);
        break;
    case 5:
    case 9:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, 0.1f, 3);
        break;
    case 10:
        if (!(flags & 2))
            flags &= ~1;
        dropTreasure(pos, heading, 36.0f, 2.0f, 2.8f, 0.0f, 3.0f, 0.25f, 0);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[11 + (eRand() & 1)].anim, 0.1f, 6);
        vfnC0();
        break;
    }
    state = newState;
}

// Draws the badger, with its second texture (the hurt one) once it is down to a quarter of its hit points.
void Badger::msg_draw()
{
    if (hitPoints < maxHitPoints * 0.25f)
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[3].anim, 0);
    else
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}
