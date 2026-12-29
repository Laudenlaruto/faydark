// VIWalkControl: the floor under it and the ceiling over it. The class is partial.
#include "vimath.h"
#include "viwalkcollide.h"

class VIWalkFloorFilter : public VISceneFilter {
public:
    virtual int Accept(int what);
};

class VICSprite;

enum VIWalkAnimation {
    WALKANIMATION_STAND, WALKANIMATION_WALK, WALKANIMATION_BACK, WALKANIMATION_RUN, WALKANIMATION_TURNLEFT, WALKANIMATION_TURNRIGHT, WALKANIMATION_FALL,
    WALKANIMATION_LEFT = 10, WALKANIMATION_RIGHT, WALKANIMATION_SWIM, WALKANIMATION_FLOAT
};

// Where it is and how it moves.
struct VIWalkPhysics {
    long time;                  // 0x00
    VIVect3 location;           // 0x08
    VIVect3 angles;             // 0x14
    VIVect3 speed;              // 0x20
    VIVect3 turnSpeed;          // 0x2C
    VIVect3 force;              // 0x38
    VIVect3 turnForce;          // 0x44
    int state;                  // 0x50: WALK_*
    float floorHeight;          // 0x54
    VIWalkAnimation animation;  // 0x58
    float lift;                 // 0x5C
    float targetHeading;        // 0x60
    VIVect3 floorNormal;        // 0x64
};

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
    WALK_CAMERATURNS = 0x0200,
    WALK_SCENEFLOOR = 0x0400,   // not that of an actor
    WALK_MUD = 0x0800,
    WALK_MUDSURFACE = 0x1000,
    WALK_MUDFLOOR = 0x2000,
    WALK_UNDER = 0x0854,
    WALK_SURFACE = 0x10A8
};

class VIWalkControl {
public:
    VIWalkControl();
    int SetLocation(const VIVect3 &place, const VIVect3 &turn, VIScene &scene);
    int Process(int check, VIScene &scene);
    int Walk(float x, float y);
    int Run(float x, float y);
    int Move(float x, float y);
    int ViewRelativeMove(const VIVect3 &view, float x, float y);
    int ViewRelativeWalk(const VIVect3 &view, float x, float y);
    int SetTargetHeading(float heading);
    int SetUpdatePhysics(VIWalkPhysics &physics, VIScene &scene);
    int CalcPitchRollToLandscape(VIVect3 &angles) const;
    int UpdatePhysics(float seconds);
    int Move(int check, VIScene &scene);
    int UpdateDirections();
    int UpdateLocomotion(float seconds);
    int CalcFit(int check, VIScene &scene, VIVect3 &place, VIVect3 &floor, VIVect3 &ceiling);
    int CalcFloor(VIScene &scene, VIVect3 &place, VIVect3 &floor);
    int AutoPitch(float seconds);
    int InitIntermediate();
    int ClearForces();
    int UpdateSprite(VICSprite &sprite, VIScene &scene);

    int interval;               // 0x000: milliseconds
    int longest;                // 0x004
    float moves;                // 0x008: slower than this is not moving
    float walkSpeed;            // 0x00C
    float runSpeed;             // 0x010
    float unknown14;
    float turnSpeed;            // 0x018
    float unknown1C[5];
    float clearance;            // 0x030: between floor and ceiling
    float radius;               // 0x034
    float height;               // 0x038
    float floorRadius;          // 0x03C
    float unknown40[6];
    float walkFrom;             // 0x058: how far the stick must go
    float runFrom;              // 0x05C
    int hasGravity;             // 0x060
    int sceneMask;              // 0x064
    float unknown68[3];
    VIVect3 forward;            // 0x074
    VIVect3 side;               // 0x080
    VIVect3 look;               // 0x08C
    VIVect3 unknown98;
    VIWalkPhysics now;          // 0x0A8
    int flags;                  // 0x118
    float walkForce;            // 0x11C
    float runForce;             // 0x120
    int unknown124[3];
    VIWalkPhysics last;         // 0x130
};

int VIWalkControl::CalcFit(int check, VIScene &scene, VIVect3 &place, VIVect3 &floor, VIVect3 &ceiling)
{
    VICollSphere sphere;
    VIWalkFloorFilter filter;
    filter.Init(sceneMask);
    now.state &= ~WALK_SCENEFLOOR;
    floor = place;
    floor[1] -= clearance;
    if (sphere.Init(place, floor, floorRadius) < 0)
        return -1;
    if (scene.Collide(sphere, filter)) {
        floor = sphere.GetHitPoint();
        now.floorNormal = sphere.GetHitNormal();
        if (filter.unknown0[1] == -1)
            now.state |= WALK_SCENEFLOOR;
    } else {
        floor = sphere.end;
        now.floorNormal.Set(0.0f, 0.0f, 0.0f);
    }
    if (!check) {
        ceiling = place;
        ceiling[1] = floor[1];
        ceiling[1] += clearance + clearance;
        if (sphere.Init(place, ceiling, floorRadius) < 0)
            return -1;
        if (scene.Collide(sphere, filter))
            ceiling = sphere.GetHitPoint();
        else
            ceiling = sphere.end;
    } else {
        ceiling = place;
        ceiling[1] = floor[1];
        ceiling[1] += clearance + clearance;
    }
    return 0;
}

int VIWalkControl::CalcFloor(VIScene &scene, VIVect3 &place, VIVect3 &floor)
{
    VICollSphere sphere;
    VIWalkFloorFilter filter;
    filter.Init(sceneMask);
    now.state &= ~WALK_SCENEFLOOR;
    floor = place;
    floor[1] -= clearance;
    if (sphere.Init(place, floor, floorRadius) < 0)
        return -1;
    if (scene.Collide(sphere, filter)) {
        floor = sphere.GetHitPoint();
        now.floorNormal = sphere.GetHitNormal();
        if (filter.unknown0[1] == -1)
            now.state |= WALK_SCENEFLOOR;
    } else {
        floor = sphere.end;
        now.floorNormal.Set(0.0f, 0.0f, 0.0f);
    }
    return 0;
}
