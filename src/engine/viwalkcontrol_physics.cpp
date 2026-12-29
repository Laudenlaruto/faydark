// VIWalkControl::UpdatePhysics: one step of moving and turning.
#include "viwalkcontrol.h"

#define VIMIN(a, b) ((a) <= (b) ? (a) : (b))
#define VIMAX(a, b) ((a) >= (b) ? (a) : (b))

extern "C" {
float powf(float x, float y);
float fmodf(float x, float y);
}

int VIWalkControl::UpdatePhysics(float seconds)
{
    VIVect3 pull;
    VIVect3 turn;

    lift = lastLift;
    if (lift > 0.0f)
        lift = (lift - seconds * 6.0f >? 0.0f) <? stepDown;
    else if (lift < 0.0f)
        lift = (lift + seconds * 6.0f >? -stepDown) <? 0.0f;
    float drag;
    if (!((state & WALK_UNDER) || (state & WALK_SURFACE)))
        drag = powf(state & WALK_ONFLOOR ? floorDrag : airDrag, seconds);
    else
        drag = powf(liquidDrag, seconds);
    pull = force;
    if (hasGravity) {
        if (!((state & WALK_UNDER) || (state & WALK_SURFACE)))
            pull += Gravity;
        else if (!(state & WALK_SURFACE))
            pull += WGravity;
    }
    float square = seconds * seconds;
    turn = turnForce;
    location.AddScaled(pull, square * drag);
    location.AddScaled(speed, seconds * drag);
    speed.AddScaled(pull, seconds);
    speed *= drag;
    drag = powf(turnDrag, seconds);
    angles.AddScaled(turn, square * drag);
    angles.AddScaled(turnSpeed, seconds * drag);
    turnSpeed.AddScaled(turn, seconds);
    turnSpeed *= drag;
    if (state & WALK_TURNING) {
        float heading = targetHeading;
        float difference = heading - angles[0];
        if (difference > 3.1415926f)
            heading -= 6.2831853f;
        else if (difference < -3.1415926f)
            heading += 6.2831853f;
        if ((turnForce[0] > 0.0f && angles[0] > heading) || (turnForce[0] < 0.0f && angles[0] < heading)) {
            angles[0] = targetHeading;
            turnForce[0] = 0.0f;
            turnSpeed[0] = 0.0f;
        }
    }
    angles[0] = fmodf(angles[0], 6.2831853f);
    if (lastState & WALK_SURFACE)
        angles[1] = lastAngles[1];
    else if (lastState & WALK_UNDER)
        angles[1] = VIMIN(VIMAX(angles[1], -1.56079618f), 1.56079618f);
    else if ((angles[1] < pitchLow && angles[1] < lastAngles[1]) || (angles[1] > pitchHigh && angles[1] > lastAngles[1]))
        angles[1] = lastAngles[1];
    angles[2] = 0.0f;
    return 0;
}
