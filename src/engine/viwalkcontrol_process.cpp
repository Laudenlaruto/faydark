// VIWalkControl: how something with legs moves through a scene. The class is partial.
#define VIWALKCONTROL_PROCESS
#define VIVECT3_CROSS
#include "vimath.h"

extern "C" {
float atan2f(float y, float x);
float fabsf(float number);
}

class VIScene {
public:
    long GetTime();
};

static inline void SetScaled(VIVect3 &v, const VIVect3 &w, float s) { v.x = w.x * s; v.y = w.y * s; v.z = w.z * s; }

enum VICSpriteAnimID { VICSPRITE_SWIM = 7 };

class VIHSprite {
public:
    int BlendToCenterTransform(VIVect3 &center, const VIVect3 &turn, float size, const VIVect3 &place, int time, VIScene &scene);

    float GetScale() const { return scale; }

    int unknown0[52];
    float scale;                // 0xD0
};

class VICSprite : public VIHSprite {
public:
    int SetLocomotion(VICSpriteAnimID animation, VIScene &scene);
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

VIWalkControl::VIWalkControl()
{
}

int VIWalkControl::SetLocation(const VIVect3 &place, const VIVect3 &turn, VIScene &scene)
{
    int turning = last.state & WALK_TURNING;
    last.time = scene.GetTime();
    last.location = place;
    last.speed.Set(0.0f, 0.0f, 0.0f);
    last.force.Set(0.0f, 0.0f, 0.0f);
    last.angles = turn;
    last.angles.y = 0.0f;
    last.angles.z = 0.0f;
    last.turnSpeed.Set(0.0f, 0.0f, 0.0f);
    last.turnForce.Set(0.0f, 0.0f, 0.0f);
    last.animation = WALKANIMATION_STAND;
    last.lift = 0.0f;
    last.floorHeight = place.y;
    last.targetHeading = last.angles.x;
    last.floorNormal.Set(0.0f, 1.0f, 0.0f);
    last.state = turning | WALK_ONFLOOR;
    now = last;
    InitIntermediate();
    return 0;
}

int VIWalkControl::Process(int check, VIScene &scene)
{
    int before = now.state;
    long left = scene.GetTime() - last.time;
    int limit = check ? longest : interval;
    while (left > 0) {
        long step;
        if (longest < left) {
            step = left - longest;
            now.time = last.time + step;
        } else {
            step = limit < left ? limit : left;
            now.time = last.time + step;
            float seconds = (int)step * 0.001f;
            UpdatePhysics(seconds);
            AutoPitch(seconds);
            Move(check, scene);
            UpdateDirections();
            UpdateLocomotion(seconds);
        }
        left -= step;
        last = now;
    }
    if (!check)
        ClearForces();
    flags = 0;
    if (!(before & WALK_ONFLOOR) && (now.state & WALK_ONFLOOR) && !(now.state & WALK_UNDER) && !(before & WALK_UNDER))
        flags = 16;
    return 0;
}

int VIWalkControl::Run(float x, float y)
{
    VIVect3 step;
    VIVect3 unused;
    if ((now.state & WALK_ONFLOOR) || (now.state & WALK_BLOCKED) || (now.state & WALK_UNDER) || (now.state & WALK_SURFACE)) {
        step.Set((x >? -1.0f) <? 1.0f, (y >? -1.0f) <? 1.0f, 0.0f);
        if (step.Magnitude() > 1.0f)
            step.Normalize();
        if (x > runFrom) {
            if (!((now.state & WALK_UNDER) || (now.state & WALK_SURFACE))) {
                if (!(now.state & WALK_MUDFLOOR))
                    now.force.AddScaled(forward, runForce * step.x);
                else
                    now.force.AddScaled(forward, walkForce * step.x);
            } else {
                if (!((now.state & WALK_MUD) || (now.state & WALK_MUDSURFACE)))
                    now.force.AddScaled(look, runForce * step.x);
                else
                    now.force.AddScaled(look, walkForce * step.x);
            }
            now.force.AddScaled(side, runForce * step.y);
        } else {
            if (!((now.state & WALK_UNDER) || (now.state & WALK_SURFACE)))
                now.force.AddScaled(forward, walkForce * step.x);
            else
                now.force.AddScaled(look, walkForce * step.x);
            now.force.AddScaled(side, walkForce * step.y);
        }
    }
    return 0;
}

// As Move(), but the direction is seen from the camera.
int VIWalkControl::ViewRelativeMove(const VIVect3 &view, float x, float y)
{
    VIVect2 stick;
    VIVect3 ahead;
    VIVect3 up;
    VIVect3 across;
    VIVect3 way;
    if (now.state & WALK_CAMERATURNS)
        return Move(x, 0.0f);
    if ((now.state & WALK_ONFLOOR) || (now.state & WALK_BLOCKED) || (now.state & WALK_UNDER) || (now.state & WALK_SURFACE)) {
        float pitch;
        float roll;
        float heading;
        stick.Set(x, y);
        float size = stick.Magnitude();
        stick.Normalize();
        ahead = view;
        ahead[1] = 0.0f;
        ahead.Normalize();
        up.Set(0.0f, 1.0f, 0.0f);
        across.Cross(ahead, up);
        across.Normalize();
        if (size > walkFrom) {
            SetScaled(way, ahead, stick.x);
            way.AddScaled(across, stick.y);
            if (size > runFrom) {
                if (!((now.state & WALK_MUD) || (now.state & WALK_MUDSURFACE) || (now.state & WALK_MUDFLOOR)))
                    now.force.AddScaled(way, runForce);
                else
                    now.force.AddScaled(way, walkForce);
            } else {
                now.force.AddScaled(way, walkForce);
            }
            way.HPR(&heading, &pitch, &roll);
        } else {
            heading = now.targetHeading;
        }
        SetTargetHeading(heading);
    }
    return 0;
}

// As Walk(), but the direction is seen from the camera.
int VIWalkControl::ViewRelativeWalk(const VIVect3 &view, float x, float y)
{
    VIVect2 stick;
    VIVect3 ahead;
    VIVect3 up;
    VIVect3 across;
    VIVect3 way;
    if (now.state & WALK_CAMERATURNS)
        return Walk(x, 0.0f);
    if ((now.state & WALK_ONFLOOR) || (now.state & WALK_BLOCKED) || (now.state & WALK_UNDER) || (now.state & WALK_SURFACE)) {
        float pitch;
        float roll;
        float heading;
        stick.Set(x, y);
        float size = stick.Magnitude();
        stick.Normalize();
        ahead = view;
        ahead[1] = 0.0f;
        ahead.Normalize();
        up.Set(0.0f, 1.0f, 0.0f);
        across.Cross(ahead, up);
        across.Normalize();
        if (size > walkFrom) {
            SetScaled(way, ahead, stick.x);
            way.AddScaled(across, stick.y);
            now.force.AddScaled(way, walkForce);
            way.HPR(&heading, &pitch, &roll);
        } else {
            heading = now.targetHeading;
        }
        SetTargetHeading(heading);
    }
    return 0;
}

int VIWalkControl::SetUpdatePhysics(VIWalkPhysics &physics, VIScene &scene)
{
    VIVect3 from;
    VIVect3 floor;
    last = physics;
    last.time = scene.GetTime();
    now = last;
    InitIntermediate();
    if (last.state & WALK_ONFLOOR) {
        from = last.location;
        from[1] += height;
        if (CalcFloor(scene, from, floor) < 0)
            return -1;
        last.location = floor;
        now.location = last.location;
    }
    return 0;
}

int VIWalkControl::CalcPitchRollToLandscape(VIVect3 &turn) const
{
    VIVect3 up;
    VIVect3 ahead;
    VIVect3 across;
    if (last.state & WALK_SCENEFLOOR) {
        up = last.floorNormal;
        ahead.HPR(turn[0], 0.0f, 0.0f);
        across.Cross(up, ahead);
        across.Normalize();
        ahead.Cross(across, up);
        turn.y = -atan2f(ahead.y, sqrtf(1.0f - ahead.y * ahead.y));
        turn.z = atan2f(across.y, sqrtf(1.0f - across.y * across.y));
    } else {
        turn.z = turn.y = 0.0f;
    }
    return 0;
}

int VIWalkControl::UpdateLocomotion(float seconds)
{
    VIVect3 speed;
    speed = now.location - last.location;
    float aheadSpeed = speed.Dot(forward) / seconds;
    float sideSpeed = speed.Dot(side) / seconds;
    if (!((now.state & WALK_UNDER) || (now.state & WALK_SURFACE))) {
        if (now.state & WALK_ONFLOOR) {
            if (aheadSpeed > walkSpeed + (runSpeed - walkSpeed) * 0.1f)
                now.animation = WALKANIMATION_RUN;
            else if (sideSpeed > moves && fabsf(sideSpeed) > fabsf(aheadSpeed) && last.animation != WALKANIMATION_WALK && last.animation != WALKANIMATION_BACK)
                now.animation = WALKANIMATION_RIGHT;
            else if (sideSpeed < -moves && fabsf(sideSpeed) > fabsf(aheadSpeed) && last.animation != WALKANIMATION_WALK && last.animation != WALKANIMATION_BACK)
                now.animation = WALKANIMATION_LEFT;
            else if (sideSpeed > moves && fabsf(sideSpeed) > fabsf(aheadSpeed) * 1.5f)
                now.animation = WALKANIMATION_RIGHT;
            else if (sideSpeed < -moves && fabsf(sideSpeed) > fabsf(aheadSpeed) * 1.5f)
                now.animation = WALKANIMATION_LEFT;
            else if (aheadSpeed > moves)
                now.animation = WALKANIMATION_WALK;
            else if (aheadSpeed < -moves)
                now.animation = WALKANIMATION_BACK;
            else if (now.turnSpeed.x > turnSpeed * 0.5f)
                now.animation = WALKANIMATION_TURNLEFT;
            else if (now.turnSpeed.x < -(turnSpeed * 0.5f))
                now.animation = WALKANIMATION_TURNRIGHT;
            else
                now.animation = WALKANIMATION_STAND;
        } else {
            now.animation = WALKANIMATION_FALL;
        }
    } else {
        if (fabsf(now.turnSpeed[1]) > turnSpeed * 0.25f || fabsf(now.turnSpeed[0]) > turnSpeed * 0.25f || aheadSpeed > moves || fabsf(sideSpeed) > moves)
            now.animation = WALKANIMATION_SWIM;
        else
            now.animation = WALKANIMATION_FLOAT;
    }
    return 0;
}

int VIWalkControl::UpdateSprite(VICSprite &sprite, VIScene &scene)
{
    VIVect3 center(0.0f, height * sprite.GetScale(), 0.0f);
    VIVect3 turn;
    VIVect3 place;
    if (!(flags & 16))
        sprite.SetLocomotion((VICSpriteAnimID)last.animation, scene);
    else
        sprite.SetLocomotion(VICSPRITE_SWIM, scene);
    if ((now.state & WALK_UNDER) && !(now.state & WALK_SURFACE)) {
        turn.Set(0.0f, now.angles.y, 0.0f);
        place.Set(0.0f, 0.0f, 0.0f);
    } else {
        if (now.state & WALK_SURFACE)
            place.Set(0.0f, height - height * sprite.GetScale(), 0.0f);
        else
            place.Set(0.0f, 0.0f, 0.0f);
        turn.Set(0.0f, 0.0f, 0.0f);
    }
    sprite.BlendToCenterTransform(center, turn, 1.0f, place, 400, scene);
    return 0;
}
