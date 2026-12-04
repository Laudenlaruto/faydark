// Unit main/Vehicle.
#include "vehicle.h"

void Vehicle::SetHold(int v) { hold = v; }

void Wheel::ModifyRPM(float v) { rpm = v; }

void Wheel::Reset()
{
    f170 = 0;
    f168 = 0;
    rpm = 0;
    f188 = 0;
}

// Draws the wheel turned by its rotation, mirrored when it sits on the left side of the vehicle.
void Wheel::msg_draw()
{
    Matrix34 m;
    if (vehicle->wheelOffset[index].x > 0.0f) {
        m.m[0] = axis.x;
        m.m[1] = axis.y;
        m.m[2] = axis.z;
    } else {
        m.m[0] = -axis.x;
        m.m[1] = -axis.y;
        m.m[2] = -axis.z;
    }
    m.m[3] = up.x;
    m.m[4] = up.y;
    m.m[5] = up.z;
    m.m[6] = side.x;
    m.m[7] = side.y;
    m.m[8] = side.z;
    m.m[9] = pos.x;
    m.m[10] = pos.y;
    m.m[11] = pos.z;
    matRot(&m, 0, (short)(int)(f170 * 0.0055555553f * 32767.0f));
    modelDraw(model, texture, 1, pos, &m, 0, drawFlags, 0, 0);
    modelResetOptionalParams();
}

// While its slot of the vehicle carries weight, the rpm it would spin at if rolling freely along the ground: the speed along
// the wheel's axis over its radius, in turns per minute.
void Wheel::SetNaturalRPM()
{
    int i = index;
    Vehicle *v = vehicle;
    if (v->wheelLoad[i] != 0.0f) {
        float *a = v->wheelAxis[i];
        float *b = v->wheelVelocity[i];
        float r = (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) / radius * 60.0f;
        f168 = r;
        rpm = r;
    }
}
