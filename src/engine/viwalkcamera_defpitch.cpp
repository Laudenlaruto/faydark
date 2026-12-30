// VIWalkCamera default orbit pitch.
#include "vimath.h"

class VIWalkCamera {
public:
    int SetDefOrbitPitchAngle(float a);

    struct State {
        char pad0[0xC];
        VIVect3 orbit;      // 0x0C: the angles round the one it follows
        char pad18[0x50 - 0x18];
    };

    char pad0[0x1A0];
    State next;             // 0x1A0
    char pad1F0[0x1F8 - 0x1F0];
    State last;             // 0x1F8
    char pad248[0x268 - 0x248];
    float defPitch;         // 0x268
};

int VIWalkCamera::SetDefOrbitPitchAngle(float a)
{
    defPitch = a;
    last.orbit[1] = defPitch;
    next.orbit[1] = defPitch;
    return 0;
}
