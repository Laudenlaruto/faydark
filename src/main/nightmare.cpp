// Nightmare (main/Nightmare).
#include "monsters.h"

void Nightmare::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
}

void animInc(AnimationState *a, AnimationHeader *h, float f);
void animRemove(AnimationState *a, AnimationHeader *h, float f);

int Nightmare::turnToFace(int what, Point3 target)
{
    int ang = iatan2(target.y - pos.y, target.x - pos.x);
    if (what == 1)
        ang += 0x8000;
    short diff = ang - (unsigned short)heading;
    if (diff > 1000) {
        animComponent *c = animGetAnimComponent(&animation, (AnimationHeader *)resources[8].anim);
        if (state == 3 || state == 1) {
            if (!c)
                animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, 0.25f, 0x4801);
            else
                animInc(&animation, (AnimationHeader *)resources[8].anim, 0.5f);
        }
    } else {
        animRemove(&animation, (AnimationHeader *)resources[8].anim, 0.5f);
    }
    return diff;
}

void objectRemoveFromRunList(GameObject *o);

void Nightmare::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    creatureAdvanceAnimation(1.0f);
    slideBack(0.2f);
    move2(Point3(0.0f, 0.0f, 0.0f));
    switch (state) {
    case 0:
        if ((int)f100 < stunStart)
            setState(1);
        break;
    case 1:
        if ((int)f100 < stunStart)
            setState(0);
        else
            smartWander();
        break;
    case 5:
        if (bExitStatePersueIdle())
            setState(3);
        break;
    case 10:
        if (*(unsigned short *)((char *)&animation + 6) & 0x80)
            objectRemoveFromRunList(this);
        break;
    }
}
