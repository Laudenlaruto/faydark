// srs/VIWalkControl: turning and pitching. The class is partial.
#define VIVECT3_CROSS
#include "vimath.h"

#define VIMIN(a, b) ((b) < (a) ? (b) : (a))
#define VIMAX(a, b) ((a) < (b) ? (b) : (a))

class VIWalkControl {
public:
    int SetPitchRange(float low, float high);
    int SetTargetHeading(float heading);
    int TurnLeft(float amount);
    int PitchDown(float amount);
    int SwimUp(float amount);
    int UpdateDirections();
    int AutoPitch(float seconds);

    char pad0[104];
    float pitchLow;             // 0x068
    float pitchHigh;            // 0x06C
    float pitchRate;            // 0x070
    VIVect3 forward;            // 0x074: level
    VIVect3 right;              // 0x080
    VIVect3 looking;            // 0x08C
    VIVect3 up;                 // 0x098
    char padA4[188 - 164];
    VIVect3 angles;             // 0x0BC
    char padC8[224 - 200];
    VIVect3 force;              // 0x0E0
    VIVect3 turnForce;          // 0x0EC
    int liquid;                 // 0x0F8
    int unknownFC;
    long unknown100;
    float targetHeading;        // 0x108
    char pad10C[292 - 268];
    float turnSpeed;            // 0x124
    float pitchSpeed;           // 0x128
    float swimSpeed;            // 0x12C
    char pad130[324 - 304];
    VIVect3 lastAngles;         // 0x144
    char pad150[384 - 336];
    int medium;                 // 0x180
};

int VIWalkControl::SetPitchRange(float low, float high)
{
    pitchLow = (low >? -1.56079618f) <? 1.56079618f;
    pitchHigh = (high >? -1.56079618f) <? 1.56079618f;
    angles[1] = VIMIN(VIMAX(angles[1], pitchLow), pitchHigh);
    lastAngles[1] = VIMIN(VIMAX(lastAngles[1], pitchLow), pitchHigh);
    return 0;
}

int VIWalkControl::AutoPitch(float seconds)
{
    float target;
    if (liquid & 0x10A8)
        target = -0.08726646f;
    else if (liquid & 0x854)
        target = angles[1];
    else
        target = VIMIN(VIMAX(angles[1], pitchLow), pitchHigh);
    float difference = target - angles[1];
    float step = pitchRate * seconds;
    if (difference >= 0.0f) {
        if (difference <= step)
            angles[1] = target;
        else
            angles[1] = lastAngles[1] + step;
    } else {
        if (step <= difference)
            angles[1] = target;
        else
            angles[1] = lastAngles[1] - step;
    }
    return 0;
}

// The short way round.
int VIWalkControl::SetTargetHeading(float heading)
{
    targetHeading = heading;
    float difference = heading - angles[0];
    if (difference > 3.1415926f)
        heading -= 6.2831853f;
    else if (difference < -3.1415926f)
        heading += 6.2831853f;
    if (angles[0] < heading)
        TurnLeft(1.0f);
    if (angles[0] > heading)
        TurnLeft(-1.0f);
    return 0;
}

int VIWalkControl::TurnLeft(float amount)
{
    VIVect3 delta;
    VIVect3 axis;
    amount = amount >? -1.0f;
    amount = amount <? 1.0f;
    axis.Set(1.0f, 0.0f, 0.0f);
    delta.AddScaled(axis, turnSpeed);
    turnForce.AddScaled(delta, amount);
    return 0;
}

// In a liquid it is swimming up.
int VIWalkControl::PitchDown(float amount)
{
    VIVect3 delta;
    VIVect3 axis;
    if (!(medium & 0x10A8)) {
        amount = amount >? -1.0f;
        amount = amount <? 1.0f;
        axis.Set(0.0f, 1.0f, 0.0f);
        delta.AddScaled(axis, pitchSpeed);
        turnForce.AddScaled(delta, amount);
    } else {
        amount = amount >? 0.0f;
        amount = amount <? 1.0f;
        axis.Set(0.0f, -1.0f, 0.0f);
        delta.AddScaled(axis, swimSpeed);
        force.AddScaled(delta, amount);
    }
    return 0;
}

int VIWalkControl::SwimUp(float amount)
{
    if ((liquid & 0x10A8) || (liquid & 0x854)) {
        amount = amount >? -1.0f;
        amount = amount <? 1.0f;
        force.AddScaled(VIVect3(0.0f, 1.0f, 0.0f), swimSpeed * amount);
    }
    return 0;
}

int VIWalkControl::UpdateDirections()
{
    forward.HPR(angles[0], 0.0f, angles[2]);
    looking.HPR(angles[0], angles[1], angles[2]);
    VIVect3 vertical;
    vertical.Set(0.0f, 1.0f, 0.0f);
    right.Cross(forward, vertical);
    right.Normalize();
    up.Cross(looking, right);
    return 0;
}
