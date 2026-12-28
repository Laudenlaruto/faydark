// VIWalkCamera: the angle it looks from. The class is partial.
#include "vimath.h"

extern "C" float fmodf(float x, float y);

class VIWalkCamera {
public:
    int SetOrbitAngle(float angle);

    int unknown000[44];
    VIVect3 target;             // 0x0B0
    int unknown0BC[18];
    float height;               // 0x104
    int unknown108[41];
    VIVect2 orbit;              // 0x1AC: the angle and the pitch
    int unknown1B4[7];
    float distance;             // 0x1D0
    int unknown1D4[2];
    VIVect3 location;           // 0x1DC
    int unknown1E8[7];
    float orbitGoal;            // 0x204
    int unknown208[11];
    VIVect3 goal;               // 0x234
    int unknown240[13];
    float lift;                 // 0x274
    int unknown278;
    int mode;                   // 0x27C: 3 for an orbit
};

int VIWalkCamera::SetOrbitAngle(float angle)
{
    orbit[0] = fmodf(angle, 6.2831853f);
    orbitGoal = fmodf(angle, 6.2831853f);
    if (mode == 3) {
        VIVect3 direction;
        VIVect3 at;
        direction.HPR(orbit[0], -orbit[1], 0.0f);
        at = target;
        at[1] += lift;
        at.AddScaled(direction, distance);
        at[1] += height;
        goal = at;
        location = at;
    }
    return 0;
}
