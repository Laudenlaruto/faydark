// Cat (main/Cat).
#include "cat.h"

int Cat::readyToSwitch()
{
    return animMode() == 1;
}

#ifdef NONMATCHING
// 42/45: only the register of the 1.0f clamp constant differs (retail f3, ours f2).
void Cat::addTurnAnimation()
{
    float t = turnVel * 0.001953125f;
    if (t > 1.0f)
        t = 1.0f;
    if (t < -1.0f)
        t = -1.0f;
    float v = leanVel + (t - lean) * D_00480CB4;
    float p = lean + v;
    float damp = v * D_00480CB8;
    float out = p * D_00480CBC;
    lean = p;
    v = v - damp;
    leanVel = v;
    leanInt = (int)(out * D_00480CC0);
    if (out > 0.0f) {
        walkWeight() = out;
        runWeight() = 0.0f;
    } else {
        runWeight() = -out;
        walkWeight() = 0.0f;
    }
}
#endif

void Cat::msg_collision(GameObject *other)
{
    if (running != 1 && (state == 0 || state == 0xD) && readyToSwitch()) {
        switchToRun();
        setState(3);
    }
}
