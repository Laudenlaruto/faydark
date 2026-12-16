// Hint for FireBeetle::setState: case 1/3 share a tail with state 13; the order of the animation pointer and loads differs.
void FireBeetle::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 60 + 0x78);
        animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 0.5f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        PERM_RANDOMIZE(
        if (state == 13) {
            flags64 &= ~0x100000LL;
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 1.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, 0.01f, 0.1f, 8);
        }
        animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 0.1f, 3);
        moveSpeed = 160.0f;
        )
        break;
    case 3:
        moveSpeed = 160.0f;
        if (state == 13) {
            flags64 &= ~0x100000LL;
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 1.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, 0.01f, 0.01f, 8);
        } else if (state != 3) {
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 0.1f, 3);
        }
        break;
    case 5:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, 0.1f, 3);
        break;
    case 13:
        flags64 |= 0x100000LL;
        *(int *)((char *)this + 0x3C0) = stunStart + 0x78;
        moveSpeed = 180.0f;
        animAddTransitionTo(&animation,(AnimationHeader *)resources[8].anim, 2.0f, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[14].anim, 0.01f, 0.01f, 8);
        break;
    case 6:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, 0.1f, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 8);
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 14:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, 0.1f, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 8);
        *(int *)((char *)this + 0x3C4) = stunStart + 0x12C;
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 9:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 0.5f, 3);
        break;
    case 8:
        if (state == 6 && (animation.status & 8)) {
            newState = 6;
        } else if (state == 13) {
            f100 = (GameObject *)(stunStart + eRand() % 60 + 0x78);
            animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 2.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, 0.01f, 0.1f, 8);
            newState = 0;
        } else if (state != 8) {
            animAddOneShot(&animation,(AnimationHeader *)resources[9].anim, 0.1f, 0.1f, 0x10);
        }
        break;
    case 10:
        if (eRand() % 3 == 0) {
            int part = eRand() % 6 + 2;
            if (part == 5)
                part = 4;
            else if (part == 7)
                part = 6;
            loseBodyPart(part);
        }
        dropTreasure(pos, heading, 36.0f, 2.0f, 2.8f, 0.0f, 1.0f, 0.25f, D_00470510);
        animAddTransitionTo(&animation,(AnimationHeader *)resources[4 + (eRand() & 3)].anim, 0.1f, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    }
    state = newState;
}
