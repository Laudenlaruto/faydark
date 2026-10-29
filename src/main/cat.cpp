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
