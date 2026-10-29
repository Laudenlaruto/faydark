// Cat (main/Cat).
#include "cat.h"

Cat::Cat(Point3 pos, short h, char **tags) : Creature(pos, h, catResourceMap, 1000.0f, tags)
{
    moveSpeed = 20.0f;
    radius = 10.0f;
    createdFrame = frameNm;
    turnSpeed = 0.5f;
    damageTaken = 0;
    active = 0;
    setParameters(5.0f, 5.0f, 5.0f, 5.0f, 5.0f, 1);
    skin = eRand() % 9;
    f3C8 = 0;
    f3CC = 0;
    speedScale = (float)(int)eRand() * 0.0000152587890625f * 0.5f + 1.5f;
    running = findTagInt((char *)D_00485150, 0);
    animInitState(&animation);
    if (running == 0) {
        state = 0;
        animAdd(&animation, (AnimationHeader *)resources[14].anim, 1);
    } else {
        state = 0xD;
        animAdd(&animation, (AnimationHeader *)resources[16].anim, 1);
    }
    objectAddToSlowRunList(this);
}

void Cat::msg_draw()
{
    heading -= leanInt;
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[skin + 2].anim, 0);
    heading += leanInt;
}

int Cat::readyToSwitch()
{
    return animMode() == 1;
}

// Matched by the permuter farm (2 changed lines from the draft).
void Cat::addTurnAnimation() {
    float t = turnVel * 0.001953125f;
    if (t > 1.0f) t = 1.0f;
    if (t < - 1.0f) t = - 1.0f;
    float v = leanVel + (t - lean) * D_00480CB4;
    float p = lean + v;
    float damp = v * D_00480CB8;
    float out = t = p * D_00480CBC;
    lean = p;
    v = v - damp;
    leanVel = v;
    leanInt = (int) (out * D_00480CC0);
    if (out > 0.0f) {
        walkWeight() = out;
        runWeight() = 0.0f;
    }
    else {
        runWeight() = - out;
        walkWeight() = 0.0f;
    }
}


void Cat::subTurnAnimation()
{
    float v = D_00480CC4;
    *(float *)((char *)&animation + 0x174 - 0x120) = v;
    *(float *)((char *)&animation + 0x194 - 0x120) = v;
}

#ifdef NONMATCHING
// tools/match.py says OK, but listing it in config/decompiled.txt makes tools/check.py fail: "loader image (PT_LOAD
// segments) differs" with 0 differing bytes (same for setState below; both have a jump table over 0..13, retail's
// table has two extra zero words). Not listed until that is understood.
void Cat::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    objectActivationCheck(600);
    creatureAdvanceAnimation(1.0f);
    slideBack(1.0f);
    if (state != 3 && state != 1 && state != 7)
        subTurnAnimation();
    else
        addTurnAnimation();
    switch (state) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    case 0:
        if (f3C8 < stunStart && readyToSwitch()) {
            if ((unsigned short)(eRand() & 1) == 0) {
                switchToWalk();
                setState(1);
            } else {
                switchToRun();
                setState(3);
            }
        } else if (f3CC < stunStart) {
            if (!(animFlags() & 0x20)) {
                f3CC = stunStart + eRand() % 0x12C + 0x78;
                animAddOneShot(&animation, (AnimationHeader *)resources[15].anim, D_00480C94, D_00480C94, 0x20);
            }
        }
        break;
    case 13:
        if (f3C8 < stunStart && running == 0 && readyToSwitch() && !(animFlags() & 8)) {
            if ((unsigned short)(eRand() & 1) == 0) {
                switchToWalk();
                setState(1);
            } else {
                switchToRun();
                setState(3);
            }
        } else if (f3CC < stunStart) {
            if (!(animFlags() & 0x20)) {
                f3CC = stunStart + eRand() % 0x1E0 + 0xF0;
                if ((unsigned short)(eRand() & 1) == 0)
                    animAddOneShot(&animation, (AnimationHeader *)resources[17].anim, D_00480C98, D_00480CA0, 0x20);
                else
                    animAddOneShot(&animation, (AnimationHeader *)resources[18].anim, D_00480C9C, D_00480CA0, 0x20);
            }
        }
        break;
    case 1:
        if (f3C8 < stunStart) {
            if ((unsigned short)(eRand() & 1))
                setState(0);
            else
                setState(0xD);
        } else {
            smartWander();
        }
        break;
    case 3:
        if (f3C8 < stunStart) {
            if ((unsigned short)(eRand() & 1))
                setState(0);
            else
                setState(0xD);
        } else {
            smartWander();
        }
        break;
    }
}

#endif

#ifdef NONMATCHING
// Matches in tools/match.py; see msg_run above for why it is not listed.
void Cat::setState(int newState)
{
    switch (newState) {
    case 0:
        f3C8 = stunStart + eRand() % 0x78 + 0x3C;
        f3CC = stunStart + eRand() % 0x3C + 0x78;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[14].anim, 0.5f, 3);
        break;
    case 13:
        f3C8 = stunStart + eRand() % 0x708 + 0x4B0;
        f3CC = stunStart + eRand() % 0x1E0 + 0xF0;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[16].anim, D_00480CA4, 3);
        break;
    case 1: {
        resetRouting();
        getSmartRandomDestination(0x12C);
        f3C8 = stunStart + eRand() % 0x12C + 0xB4;
        moveSpeed = 20.0f;
        if (slideClamp() < 0.0f)
            setSlideClamp(0.0f);
        setSlideRate(D_00480CA8);
        break;
    }
    case 3: {
        resetRouting();
        getSmartRandomDestination(0x12C);
        f3C8 = stunStart + eRand() % 0x12C + 0xB4;
        moveSpeed = 40.0f;
        if (slideClamp() < 0.0f)
            setSlideClamp(0.0f);
        setSlideRate(D_00480CA8);
        break;
    }
    case 6:
        newState = 3;
        break;
    case 8:
        newState = state;
        break;
    }
    state = newState;
}
#endif

void Cat::switchToWalk()
{
    animResetFramestates(&animation);
    AnimBlock kept = keptBlock();
    animation.count = 0;
    animAddHairy(&animation, (AnimationHeader *)resources[14].anim, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[19].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[20].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[21].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    blendBlock() = kept;
    blendRun() = 1.0f;
    blendWalk() = 1.0f;
    blendSpeed() = D_00480CAC;
    animation.count = 5;
}

void Cat::switchToRun()
{
    animResetFramestates(&animation);
    AnimBlock kept = keptBlock();
    animation.count = 0;
    animAddHairy(&animation, (AnimationHeader *)resources[14].anim, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[11].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[12].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    animAddHairy(&animation, (AnimationHeader *)resources[13].anim, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0x201);
    blendBlock() = kept;
    blendRun() = 1.0f;
    blendWalk() = 1.0f;
    blendSpeed() = D_00480CB0;
    animation.count = 5;
}

void Cat::msg_collision(GameObject *other)
{
    if (running != 1 && (state == 0 || state == 0xD) && readyToSwitch()) {
        switchToRun();
        setState(3);
    }
}
