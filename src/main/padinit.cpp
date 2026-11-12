// Unit main/padInit: controller input and rumble.
#include "pad.h"
#include "net.h"   // netNetworkMode

extern int padVibrationEnable;
extern signed char padIndexMap[4];
extern signed char tapCount[2];
extern unsigned char actSendData[2];
extern int startInhibit;
extern int padFilter;
extern int padBackButton;
extern int padAcceptButton;
extern const float D_0047FFA4;
extern const float D_0047FFA8;
extern const float D_0047FFAC;

extern "C" int scePadSetActDirect(int port, int slot, unsigned char *data);
extern "C" int scePadRead(int port, int slot, padRaw *data);
extern "C" int scePadSetMainMode(int port, int slot, int offs, int lock);
extern "C" int scePadSetActAlign(int port, int slot, unsigned char *data);
extern "C" int scePadInfoPressMode(int port, int slot);
extern "C" int scePadEnterPressMode(int port, int slot);

extern "C" int scePadInit(int mode);
extern "C" int sceMtapInit();
extern "C" int scePadPortOpen(int port, int slot, unsigned char *buf);
extern "C" int sceMtapPortOpen(int port);
void padInitPadIndexMap();

extern unsigned char pad_dma_buf[];
extern struct pad pad[4];      // the variable hides the type name: write `struct pad` after this line
extern padStateData stateData[4];
extern padRaw rdata_006E1CC0[4];   // the last read of each pad
extern char needActAlign[4];
extern unsigned char actAlignData[6];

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

void padInitPadIndexMap()
{
    int i = 3;
    signed char *p = &padIndexMap[3];
    for (; i >= 0; i--)
        *p-- = i;
}

void padChangeIndex(int a, int b)
{
    signed char t = padIndexMap[b];
    padIndexMap[b] = padIndexMap[a];
    padIndexMap[a] = t;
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

#ifdef NONMATCHING
// 38/73 aligned, same size: the loop counters and pointers get other s registers (rasolve: no allocation order alone
// reproduces retail, best 54/73) and retail's first loop is rotated (`bnez` with the next a2 in the delay slot).
void padInit()
{
    scePadInit(0);
    sceMtapInit();
    unsigned char *buf = pad_dma_buf;
    for (int port = 0; port < 2; port++) {
        scePadPortOpen(port, 0, buf);
        buf += 0x500;
        sceMtapPortOpen(port);
    }
    for (int port = 0; port < 2; port++) {
        for (int slot = 1; slot < 5; slot++)
            scePadPortOpen(port, slot, pad_dma_buf + port * 0x500 + slot * 0x100);
    }
    struct pad *p = pad;
    padStateData *s = stateData;
    for (int i = 3; i >= 0; i--) {
        memset(p++, 0, sizeof(struct pad));
        memset(s++, 0, sizeof(padStateData));
    }
    padInitPadIndexMap();
}
#endif

extern "C" int scePadGetSlotMax(int port);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern struct pad netLocalPad[4];
extern int padFrame asm("padFrame.756");   // function-local static of padProcess in retail
extern const char D_00484068[];   // "%d-%c"
extern const char D_00484070[];   // "%d"

// Once every 180 frames re-reads how many pads each port holds (and names them); every frame reads and processes
// the four pads, copying the result for the network code.
void padProcess()
{
    if (padFrame++ % 180 == 0) {
        tapCount[0] = scePadGetSlotMax(0);
        tapCount[1] = scePadGetSlotMax(1);
        if (tapCount[1] >= 2)
            tapCount[1] = 0;
        for (int i = 0; i < 4; i++) {
            int slot, port;
            if (i < tapCount[0]) {
                slot = i;
                port = 0;
            } else {
                slot = i - tapCount[0];
                port = 1;
            }
            if (tapCount[port] >= 2)
                sprintf(pad[i].name, D_00484068, port + 1, padIndexMap[slot] + 'A');
            else
                sprintf(pad[i].name, D_00484070, padIndexMap[port] + 1);
        }
    }
    for (int i = 0; i < 4; i++) {
        padUnprocessedData data;
        if (padGetUnprocessedData(padIndexMap[i], &data)) {
            pad[i].timeout = 30;
        } else {
            pad[i].timeout--;
            if (pad[i].timeout < 0)
                pad[i].timeout = 0;
        }
        padProcessData(&pad[i], &data, &stateData[i]);
        if (!netNetworkMode)
            netLocalPad[i] = pad[i];
    }
}

#ifdef NONMATCHING
// Draft, 75/151 aligned, size 0x25c vs 0x234. Counts the rumble down every frame and sends the motor strengths to a
// pad when they changed. Retail walks padIndexMap, rumphole and the loop counter through running pointers (s1..s3,
// +1 / +0x18 per pad) and reaches actSendData[1] as a separate gp variable (D_00486931); the declarations here
// do not reproduce that yet.
void padRunFrame()
{
    padFilter = padFilter - 1;
    if (padFilter < 0)
        padFilter = 0;
    for (int i = 0; i < 4; i++) {
        if (netNetworkMode && !netPlayerIsLocal(i))
            continue;
        Rumble *r = &rumphole[padIndexMap[i]];
        if (r->small) {
            r->small--;
            actSendData[0] = 1;
        } else {
            actSendData[0] = 0;
        }
        r = &rumphole[padIndexMap[i]];
        if (r->bigPower > 0.0f) {
            r->bigPower -= r->bigDecay;
            if (r->bigPower < 0.0f)
                r->bigPower = 0.0f;
        }
        r = &rumphole[padIndexMap[i]];
        if (r->big) {
            r->big--;
            actSendData[1] = (int)(r->bigPower * 255.0f);
        } else {
            actSendData[1] = 0;
        }
        r = &rumphole[padIndexMap[i]];
        if (actSendData[0] == r->f10 && actSendData[1] == r->f14)
            continue;
        r->f10 = actSendData[0];
        r->f14 = actSendData[1];
        int slot, port;
        if (i < tapCount[0]) {
            slot = i;
            port = 0;
        } else {
            slot = i - tapCount[0];
            port = 1;
        }
        if (netNetworkMode) {
            port = 0;
            slot = 0;
        }
        if (slot < tapCount[port])
            scePadSetActDirect(port, slot, actSendData);
    }
}
#endif

#ifdef NONMATCHING
// 108/197 aligned, same size. Retail builds each 0.0/1.0 with `lui/mtc1 1.0; bnez; mtc1 zero` in $f0 (a float local
// that is set to 0 when the bit is clear) and keeps the state pointer in s4 (we use s3).
// Turns one raw read into the pad's button bits, pressures and sticks, and works out which buttons went down (and
// auto-repeat after 20 frames, every 4th frame).
void padProcessData(struct pad *p, padUnprocessedData *raw, padStateData *state)
{
    int last = state->buttons;
    p->buttons = raw->buttons;
    if (startInhibit) {
        p->buttons &= ~0x800;
        startInhibit--;
    }
    int b = p->buttons;
    p->analogRight = (b & 0x2000) ? 1.0f : 0.0f;
    p->analogLeft = (b & 0x8000) ? 1.0f : 0.0f;
    p->analogUp = (b & 0x1000) ? 1.0f : 0.0f;
    p->analogDown = (b & 0x4000) ? 1.0f : 0.0f;
    p->analogCircle = (b & 0x20) ? 1.0f : 0.0f;
    p->analogSquare = (b & 0x80) ? 1.0f : 0.0f;
    p->analogTriangle = (b & 0x10) ? 1.0f : 0.0f;
    p->analogCross = (b & 0x40) ? 1.0f : 0.0f;
    p->analogL1 = raw->pressure0 * D_0047FFA4;
    p->analogL2 = b & 1;
    p->analogR1 = raw->pressure1 * D_0047FFA4;
    p->analogR2 = (b & 2) ? 1.0f : 0.0f;
    processAnalogInput(raw->rightX, raw->rightY, &p->rightX, &p->rightY);
    processAnalogInput(raw->leftX, raw->leftY, &p->leftX, &p->leftY);
    if (p->leftX > D_0047FFA8)
        p->buttons |= 0x800000;
    if (p->leftX < D_0047FFAC)
        p->buttons |= 0x400000;
    if (p->leftY > D_0047FFA8)
        p->buttons |= 0x200000;
    if (p->leftY < D_0047FFAC)
        p->buttons |= 0x100000;
    b = p->buttons;
    p->pressed = p->repeat = (b ^ last) & b;
    if (b == 0) {
        state->heldFrames = 0;
    } else if (b == state->buttons) {
        state->heldFrames++;
        if (state->heldFrames >= 21 && (state->heldFrames & 3) == 0)
            p->repeat = p->buttons;
    } else {
        state->heldFrames = 0;
    }
    b = p->buttons;
    if (padFilter) {
        int mask = padAcceptButton | padBackButton;
        b = b & mask;
        p->repeat &= mask;
        p->pressed &= mask;
        p->analogRight = 0;
        p->leftY = 0;
        p->leftX = 0;
        p->rightY = 0;
        p->rightX = 0;
        p->analogR2 = 0;
        p->analogL2 = 0;
        p->analogR1 = 0;
        p->analogL1 = 0;
        p->analogCross = 0;
        p->analogTriangle = 0;
        p->analogSquare = 0;
        p->analogCircle = 0;
        p->analogDown = 0;
        p->analogUp = 0;
        p->analogLeft = 0;
        p->buttons = b;
    }
    state->buttons = b;
}
#endif

#ifdef NONMATCHING
// 101/121 aligned: retail compares the id with 0x79 after a redundant `andi 0xff` (we fold it away) and recomputes the
// address of the raw read through a chain of register copies for the final byte copies.
// Reads one pad and converts it; returns 1 when it holds usable analog data. A pad that is not in analog mode
// (or has to be told to enter pressure mode, or align its actuators) is configured first and reports no data.
int padGetUnprocessedData(int index, padUnprocessedData *out)
{
    int port, slot;
    if (index < tapCount[0]) {
        port = 0;
        slot = index;
    } else {
        port = 1;
        slot = index - tapCount[0];
    }
    int count = 0;
    if (slot < tapCount[port])
        count = scePadRead(port, slot, &rdata_006E1CC0[index]);
    memset(out, 0, 8);
    out->rightX = 0x80;
    out->rightY = 0x80;
    out->leftX = 0x80;
    out->leftY = 0x80;
    if (count > 0) {
        int id = rdata_006E1CC0[index].id;
        if ((id & 0xF0) != 0x70) {
            scePadSetMainMode(port, slot, 1, 3);
            needActAlign[index] = 1;
            return 0;
        }
        if (needActAlign[index]) {
            scePadSetActAlign(port, slot, actAlignData);
            needActAlign[index] = 0;
            return 0;
        }
        if ((id & 0xFF) != 0x79) {
            if (scePadInfoPressMode(port, slot) == 1) {
                scePadEnterPressMode(port, slot);
                return 0;
            }
        }
        out->buttons = ~(rdata_006E1CC0[index].buttonsLo | rdata_006E1CC0[index].buttonsHi << 8);
        out->rightX = rdata_006E1CC0[index].rightX;
        out->rightY = rdata_006E1CC0[index].rightY;
        out->leftX = rdata_006E1CC0[index].leftX;
        out->leftY = rdata_006E1CC0[index].leftY;
        out->pressure0 = rdata_006E1CC0[index].pressure0;
        out->pressure1 = rdata_006E1CC0[index].pressure1;
        return 1;
    }
    return 0;
}
#endif

// The pressure of one button; on the network the digital state stands in for it.
float padGetAnalogButton(struct pad *p, int button)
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
        return p->analogCircle;
    if (button & 0x80)
        return p->analogSquare;
    if (button & 0x10)
        return p->analogTriangle;
    if (button & 0x40)
        return p->analogCross;
    if (button & 4)
        return p->analogL1;
    if (button & 8)
        return p->analogR1;
    if (button & 1)
        return p->analogL2;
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

#endif

// Stick dead zone 0.32: written with literals, as the original (retail's .lit4 holds 0.32f and the folded
// 1 / (1 - 0.32f)); declared as extern floats (D_0047FFB0/B4) GCC hoisted their loads.
void processAnalogInput(int x, int y, float *outX, float *outY)
{
    float fx = (float)(x - 0x80) * 0.0078125f;
    float fy = (float)(y - 0x80) * 0.0078125f;
    float len = sqrtf(fx * fx + fy * fy);
    if (len < 0.32f) {
        *outX = 0;
        *outY = 0;
        return;
    }
    float ratio = 0.32f / len;
    float scale = (1.0f - ratio) / (1.0f - 0.32f);
    *outX = fx * scale;
    *outY = fy * scale;
}
