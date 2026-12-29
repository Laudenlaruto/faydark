// VIWalkControl: how something with legs moves through a scene (srs/VIWalkControl). The class is partial.
#ifndef VIWALKCONTROL_H
#define VIWALKCONTROL_H

#include "vimath.h"

class VIScene;
class VICSprite;

// what the feet stand on and what they stand in; "surface": the head is above it
enum {
    WALK_ONFLOOR = 0x0001,
    WALK_BLOCKED = 0x0002,
    WALK_WATER = 0x0004,
    WALK_WATERSURFACE = 0x0008,
    WALK_LAVA = 0x0010,
    WALK_LAVASURFACE = 0x0020,
    WALK_SLIME = 0x0040,
    WALK_SLIMESURFACE = 0x0080,
    WALK_TURNING = 0x0100,      // to targetHeading
    WALK_MUD = 0x0800,
    WALK_MUDSURFACE = 0x1000,
    WALK_MUDFLOOR = 0x2000,
    WALK_UNDER = 0x0854,
    WALK_SURFACE = 0x10A8
};

class VIWalkControl {
public:
    static VIVect3 Gravity;
    static VIVect3 WGravity;

    int InitParms();
    int SetLocation(const VIVect3 &place, const VIVect3 &turn, VIScene &scene);
    int Process(int check, VIScene &scene);
    int Walk(float x, float y);
    int UpdateSprite(VICSprite &sprite, VIScene &scene);
    int UpdatePhysics(float seconds);
    int Move(int check, VIScene &scene);
    int CalcFit(int check, VIScene &scene, VIVect3 &place, VIVect3 &floor, VIVect3 &ceiling);

    int interval;               // 0x000: milliseconds
    int f004;
    float f008;
    float f00C;
    float f010;
    float f014;
    float f018;
    float f01C;
    float f020;
    float stepUp;               // 0x024
    float stepDown;             // 0x028
    float f02C;
    float clearance;            // 0x030: between floor and ceiling
    float radius;               // 0x034
    float height;               // 0x038
    float f03C;
    float floorDrag;            // 0x040
    float airDrag;              // 0x044
    float liquidDrag;           // 0x048
    float turnDrag;             // 0x04C
    float f050;
    float probe;                // 0x054: how far above and below the place
    float f058;
    float f05C;
    int hasGravity;             // 0x060
    int sceneMask;              // 0x064
    float pitchLow;             // 0x068
    float pitchHigh;            // 0x06C
    float f070;
    VIVect3 forward;            // 0x074
    VIVect3 side;               // 0x080
    VIVect3 look;               // 0x08C
    int unknown098[6];
    VIVect3 location;           // 0x0B0
    VIVect3 angles;             // 0x0BC
    VIVect3 speed;              // 0x0C8
    VIVect3 turnSpeed;          // 0x0D4
    VIVect3 force;              // 0x0E0
    VIVect3 turnForce;          // 0x0EC
    int state;                  // 0x0F8: WALK_*
    float floorHeight;          // 0x0FC
    int unknown100;
    float lift;                 // 0x104
    float targetHeading;        // 0x108
    int unknown10C;
    float floorSlope;           // 0x110
    int unknown114;
    int flags;                  // 0x118
    float walkForce;            // 0x11C
    int unknown120[6];
    VIVect3 lastLocation;       // 0x138
    VIVect3 lastAngles;         // 0x144
    int unknown150[12];
    int lastState;              // 0x180
    float lastFloorHeight;      // 0x184
    int animation;              // 0x188
    float lastLift;             // 0x18C
    long unknown190;
#ifdef VIWALKCONTROL_1A0            // its real size; the first classes made from it here count from 0x1A8
    int unknown198[2];
#else
    int unknown198[4];
#endif
};

#endif
