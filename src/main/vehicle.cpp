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
