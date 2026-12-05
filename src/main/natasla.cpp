// Natasla (main/Natasla).
#include "monsters.h"

extern const float D_00481A14;
extern GameObject::resourceMap nataslaResourceMap[];
void objectAddToSlowRunList(GameObject *o);

Natasla::Natasla(Point3 pos, short heading, char **tags) : Creature(pos, heading, nataslaResourceMap, 10.0f, tags)
{
    turnSpeed = 1.2f;
    radius = 15.0f;
    createdFrame = frameNm;
    flags |= 0x1000008;
    flags64 |= 0x200040000LL;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    for (int i = 4; i >= 0; i--)
        f58[i] = 1.0f;
    speedScale = 1.0f;
    setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.0f, 1);
    hitPoints = 1000.0f;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[3].anim, 1);
    objectAddToSlowRunList(this);
    finishConstruction();
}

void Natasla::setState(int newState)
{
    switch (newState) {
    case 0:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[3].anim, D_00481A14, 3);
        break;
    case 1:
    case 3:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
        newState = state;
        break;
    }
    state = newState;
}

void Natasla::msg_run()
{
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    creatureAdvanceAnimation(1.0f);
}
