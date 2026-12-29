// srs/VIFlyCamera: turning, moving, and handing the position over to the camera. The classes are partial.
#define VIVECT3_COPY
#include "vimath.h"

class VIScene;

extern "C" float powf(float x, float y);

class VICamera {
public:
    int operator()(VIVect3 &position, VIVect3 &direction);

    int unknown0[2];
    VIVect3 direction;          // 0x08
    char pad14[0x1C - 0x14];
    VIVect3 position;           // 0x1C
};

class VICameraEffect {
public:
    int Apply(VIVect3 &position, VIVect3 &direction);
};

class VIFlyCamera {
public:
    int Init(VICamera &camera, VIScene &scene);
    int Init(const VIVect3 &position, const VIVect3 &angles, VICamera &camera, VIScene &scene);
    int TurnLeft(float amount);
    int PitchDown(float amount);
    int Forward(float forward, float left);
    int Hover(float up, float left, float vertical);
    int InitCameraIntermediate();
    int SetCamera(VICamera &camera, VIScene &scene);

    VIVect3 forward;            // 0x00
    VIVect3 up;                 // 0x0C
    VIVect3 left;               // 0x18
    char pad24[0x30 - 0x24];
    VIVect3 position;           // 0x30
    VIVect3 angles;             // 0x3C
    char pad48[0x60 - 0x48];
    VIVect3 force;              // 0x60
    VIVect3 turnForce;          // 0x6C
    float moveSpeed;            // 0x78
    float turnSpeed;            // 0x7C
    float pitchSpeed;           // 0x80
    char pad84[0xD8 - 0x84];
    int interval;               // 0xD8: milliseconds
    int unknownDC;
    VIVect3 speeds;             // 0xE0: a second
    VIVect3 drag;               // 0xEC: what is left of a speed after a second
    int unknownF8;
    VICameraEffect effect;      // 0xFC
};

int VIFlyCamera::Init(VICamera &camera, VIScene &scene)
{
    VIVect3 cameraPosition;
    VIVect3 direction;
    VIVect3 cameraAngles;
    cameraPosition = camera.position;
    direction = camera.direction;
    direction.HPR(&cameraAngles.x, &cameraAngles.y, &cameraAngles.z);
    return Init(cameraPosition, cameraAngles, camera, scene);
}

int VIFlyCamera::TurnLeft(float amount)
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

int VIFlyCamera::PitchDown(float amount)
{
    VIVect3 delta;
    VIVect3 axis;
    amount = amount >? -1.0f;
    amount = amount <? 1.0f;
    axis.Set(0.0f, 1.0f, 0.0f);
    delta.AddScaled(axis, pitchSpeed);
    turnForce.AddScaled(delta, amount);
    return 0;
}

int VIFlyCamera::Forward(float forwardAmount, float leftAmount)
{
    forwardAmount = forwardAmount >? -1.0f;
    forwardAmount = forwardAmount <? 1.0f;
    leftAmount = leftAmount >? -1.0f;
    leftAmount = leftAmount <? 1.0f;
    VIVect3 amounts;
    amounts[0] = forwardAmount;
    amounts[1] = leftAmount;
    amounts[2] = 0.0f;
    amounts.Magnitude();        // not used
    amounts.Normalize();
    force.AddScaled(forward, moveSpeed * amounts[0]);
    force.AddScaled(left, moveSpeed * amounts[1]);
    return 0;
}

int VIFlyCamera::Hover(float upAmount, float leftAmount, float verticalAmount)
{
    upAmount = upAmount >? -1.0f;
    upAmount = upAmount <? 1.0f;
    leftAmount = leftAmount >? -1.0f;
    leftAmount = leftAmount <? 1.0f;
    verticalAmount = verticalAmount >? -1.0f;
    verticalAmount = verticalAmount <? 1.0f;
    VIVect3 amounts;
    amounts[0] = upAmount;
    amounts[1] = leftAmount;
    amounts[2] = verticalAmount;
    amounts.Magnitude();        // not used
    amounts.Normalize();
    force.AddScaled(up, moveSpeed * amounts[0]);
    force.AddScaled(left, moveSpeed * amounts[1]);
    VIVect3 vertical(0.0f, 1.0f, 0.0f);
    force.AddScaled(vertical, moveSpeed * amounts[2]);
    return 0;
}

int VIFlyCamera::InitCameraIntermediate()
{
    float seconds = interval * 0.001f;
    float x = powf(drag.x, seconds);
    float y = powf(drag.y, seconds);
    float z = powf(drag.z, seconds);
    moveSpeed = (speeds.x - speeds.x * x) / (x * seconds);
    turnSpeed = (speeds.y - speeds.y * y) / (y * seconds);
    pitchSpeed = (speeds.z - speeds.z * z) / (z * seconds);
    forward.HPR(angles[0], angles[1], angles[2]);
    up.HPR(angles[0], 0.0f, angles[2]);
    VIVect3 &side = left;
    VIVect3 vertical(0.0f, 1.0f, 0.0f);
    side.x = -forward.z;
    side.y = 0.0f;
    side.z = forward.x;
    left.Normalize();
    return 0;
}

#ifdef NONMATCHING
// 58/60: retail loads the position's x before its y.
int VIFlyCamera::SetCamera(VICamera &camera, VIScene &scene)
{
    VIVect3 at;
    VIVect3 direction;
    at = position;
    direction.HPR(angles.x, angles.y, 0.0f);
    VIVect3 shownAt(at);
    VIVect3 shownDirection(direction);
    effect.Apply(shownAt, shownDirection);
    camera(shownAt, shownDirection);
    return 0;
}
#endif
