// Natasla (main/Natasla).
#include "monsters.h"

extern const float D_00481A14;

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
