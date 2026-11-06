// Unit main/padInit: controller input and rumble.
#include "pad.h"
#include "net.h"   // netNetworkMode

extern int padVibrationEnable;
extern signed char padIndexMap[4];
extern signed char tapCount[2];
extern unsigned char actSendData[2];
extern const float D_0047FFB0;
extern float D_0047FFB4;

extern "C" int scePadSetActDirect(int port, int slot, unsigned char *data);

// Per-pad rumble state.
struct Rumble {
    int small;        // 0x00 frames left of the small motor
    int big;          // 0x04 frames left of the big motor
    float bigPower;   // 0x08
    float bigDecay;   // 0x0C power lost per frame
    int f10;
    int f14;
};

extern Rumble rumphole[4];

void padSmallRumble(int pad, float strength)
{
    if (padVibrationEnable != 0) {
        int temp = (int)(strength * 60.0f);
        int index = padIndexMap[pad];
        int *ptr = &rumphole[index].small;
        if (*ptr < temp) {
            *ptr = temp;
        }
    }
}

void padClear()
{
    Rumble *r = rumphole;
    int i = 0;
    do {
        r->bigPower = 0;
        r->small = 0;
        r->big = 0;
        r->f10 = 0;
        r->f14 = 0;
        r++;
        actSendData[0] = 0;
        actSendData[1] = 0;
        int slot = i - tapCount[0];
        int port;
        if (i < tapCount[0]) {
            slot = i;
            port = 0;
        } else {
            port = 1;
        }
        i++;
        if (slot < tapCount[port])
            scePadSetActDirect(port, slot, actSendData);
    } while (i < 4);
}

// The pressure of one button; on the network the digital state stands in for it.
float padGetAnalogButton(pad *p, int button)
{
    if (netNetworkMode)
        return (p->buttons & button) ? 1.0f : 0.0f;
    if (button & 0x2000)
        return p->analogRight;
    if (button & 0x8000)
        return p->analogLeft;
    if (button & 0x1000)
        return p->analogUp;
    if (button & 0x4000)
        return p->analogDown;
    if (button & 0x20)
        return p->analogTriangle;
    if (button & 0x80)
        return p->analogCircle;
    if (button & 0x10)
        return p->analogCross;
    if (button & 0x40)
        return p->analogSquare;
    if (button & 4)
        return p->analogL1;
    if (button & 8)
        return p->analogL2;
    if (button & 1)
        return p->analogR1;
    if (button & 2)
        return p->analogR2;
    return 0.0f;
}

#ifdef NONMATCHING
// 29/39 aligned: retail keeps the row base (rumphole + 4 for the frames counter, rumphole + index for the floats)
// in two registers where we share one.
void padBigRumble(int pad, float strength, float power)
{
    if (padVibrationEnable != 0) {
        int temp = (int)(strength * 60.0f);
        int index = padIndexMap[pad];
        int *ptr = &rumphole[index].big;
        if (*ptr < temp) {
            if (power > 1.0f)
                power = 1.0f;
            if (power < 0.0f)
                power = 0.0f;
            rumphole[index].bigPower = power;
            *ptr = temp;
            rumphole[index].bigDecay = power / (float)temp;
        }
    }
}

// 29/32 aligned: retail loads D_0047FFB4 after the divide, we hoist it into the delay slot of the first branch (bc1fl).
void processAnalogInput(int x, int y, float *outX, float *outY)
{
    float fx = (float)(x - 0x80) * 0.0078125f;
    float fy = (float)(y - 0x80) * 0.0078125f;
    float len = sqrtf(fx * fx + fy * fy);
    if (len < D_0047FFB0) {
        *outX = 0;
        *outY = 0;
        return;
    }
    float ratio = D_0047FFB0 / len;
    float scale = (1.0f - ratio) * D_0047FFB4;
    *outX = fx * scale;
    *outY = fy * scale;
}
#endif
