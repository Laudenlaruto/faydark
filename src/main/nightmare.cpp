// Nightmare (main/Nightmare).
#include "monsters.h"

void Nightmare::msg_draw()
{
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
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
