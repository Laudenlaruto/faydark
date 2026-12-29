// VIWalkControl: its numbers, a step, and what the sprite is to do. The classes are partial.
#include "vimath.h"

extern "C" float powf(float x, float y);

// The angle in degrees.
#define DEGREES(n) ((n) * (3.1415926f / 180.0f))

enum VICSpriteAnimID { VICSPRITE_SWIM = 7 };

class VIScene;

class VIHSprite {
public:
    int BlendToCenterTransform(VIVect3 &center, const VIVect3 &rotation, float scale, const VIVect3 &position, int time, VIScene &scene);

    int unknown0[52];
    float scale;                // 0xD0
};

class VICSprite : public VIHSprite {
public:
    int SetLocomotion(VICSpriteAnimID animation, VIScene &scene);
};

class VIWalkControl {
public:
    int InitParms();
    int InitIntermediate();
    int Walk(float x, float y);
    int UpdateSprite(VICSprite &sprite, VIScene &scene);
    void UpdateDirections();

    int interval;               // 0x000: milliseconds
    int f004;
    float f008;
    float f00C;
    float f010;
    float f014;
    float f018;
    float f01C;
    float f020;
    float f024;
    float f028;
    float f02C;
    float f030;
    float f034;
    float height;               // 0x038
    float f03C;
    float f040;
    float f044;
    float f048;
    float f04C;
    float f050;
    float f054;
    float f058;
    float f05C;
    int f060;
    int f064;
    float f068;
    float f06C;
    float f070;
    VIVect3 forward;            // 0x074
    VIVect3 side;               // 0x080
    VIVect3 look;               // 0x08C
    int unknown098[10];
    float pitch;                // 0x0C0
    int unknown0C4[7];
    VIVect3 velocity;           // 0x0E0
    int unknown0EC[3];
    long state;                 // 0x0F8
    int unknown100[6];
    int flags;                  // 0x118
    float walkForce;            // 0x11C
    float f120;
    float f124;
    float f128;
    float f12C;
    int unknown130[22];
    VICSpriteAnimID animation;  // 0x188
};

int VIWalkControl::InitParms()
{
    interval = 32;
    f004 = 200;
    f008 = 0.5f;
    f00C = 3.0f;
    f010 = 8.83333f;
    f014 = 4.416665f;
    f018 = DEGREES(90.0f);
    f01C = DEGREES(45.0f);
    f020 = 3.0f;
    f024 = 0.3f;
    f028 = 0.6f;
    f02C = DEGREES(60.0f);
    f030 = 1.8f;
    height = 1.2f;
    f034 = 0.6f;
    f03C = 0.001f;
    f040 = 0.02f;
    f044 = 0.8f;
    f048 = 0.02f;
    f04C = 0.01f;
    f050 = 0.01f;
    f054 = 0.1f;
    f058 = 0.01f;
    f05C = 0.7f;
    f060 = 1;
    f064 = -1;
    f068 = -1.5607962f;         // a little less than 90 degrees
    f06C = 1.5607962f;
    f070 = DEGREES(30.0f);
    return 0;
}

int VIWalkControl::InitIntermediate()
{
    float seconds = interval * 0.001f;
    float walk = powf(f040, seconds);
    powf(f044, seconds);
    float turn = powf(f04C, seconds);
    float climb = powf(f048, seconds);
    float swim = powf(f050, seconds);
    walkForce = (f00C - f00C * walk) / (walk * seconds);
    f120 = (f010 - f010 * walk) / (walk * seconds);
    f124 = (f018 - f018 * turn) / (turn * seconds);
    f12C = (f020 - f020 * climb) / (climb * seconds);
    f128 = (f01C - f01C * swim) / (swim * seconds);
    UpdateDirections();
    flags = 0;
    return 0;
}
