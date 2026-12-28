// Vehicle::doSteering (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but only with inline `min.s`/`max.s` (minF, maxF): retail has the constant first (0x274e18: min.s f0,f0,f12 with 1.0 in f0),
// where C++ (?:, if, <?) puts it second. The same helper as in camera.cpp; needs an entry in tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "player.h"
#include "math3d.h"
#include "vec.h"

extern "C" float atan2f(float, float);
extern "C" float acosf(float);
extern char cutMode;
extern int gameControlPaused;

#define DT (1.0f / 60.0f)

static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// Makes `v` one long; its length before.
static inline float normalize(Point3 &v)
{
    float len = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    v *= 1.0f / len;
    return len;
}

struct PlayerSlot {
    char pad0000[0x5570];
    Player *creature;           // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

struct PadSlot {
    char pad00[0x14];
    float stick;                // 0x14
    char pad18[0x58 - 0x18];
};
extern PadSlot pad[];

struct PathNode {
    char pad00[0x10];
    Point3 at;                  // 0x10
    char pad1C[0x910 - 0x1C];
    Point3 *line;               // 0x910
};

class Vehicle : public GameObject {
public:
    virtual void vfn88();       // 0x88
    virtual void vfn90();       // 0x90
    virtual void vfn98();       // 0x98
    virtual void vfnA0();       // 0xA0
    virtual void vfnA8();       // 0xA8
    virtual void vfnB0();       // 0xB0
    virtual void vfnB8();       // 0xB8
    virtual void vfnC0();       // 0xC0
    virtual void vfnC8();       // 0xC8
    virtual void vfnD0();       // 0xD0
    virtual void vfnD8();       // 0xD8: the horn / steering click
    char pad_vehicle[0x6C - sizeof(GameObject)];
    char c6C;                   // 0x6C
    char pad6D[0x254 - 0x6D];
    float f254;                 // 0x254
    float f258;                 // 0x258
    char pad25C[0x2F0 - 0x25C];
    float f2F0;                 // 0x2F0
    char pad2F4[0x320 - 0x2F4];
    float steer;                // 0x320
    char pad324[0x33C - 0x324];
    float f33C;                 // 0x33C
    char pad340[0x348 - 0x340];
    float speedSq;              // 0x348
    char pad34C[0x354 - 0x34C];
    float f354;                 // 0x354
    float f358;                 // 0x358
    float f35C;                 // 0x35C
    float f360;                 // 0x360
    char pad364[0x3B8 - 0x364];
    float lastStick;            // 0x3B8
    int driver;                 // 0x3BC
    char pad3C0[0x3FC - 0x3C0];
    int f3FC;                   // 0x3FC
    int hold;                   // 0x400
    char pad404[0x45C - 0x404];
    float orient[2];            // 0x45C
    char pad464[0x4A4 - 0x464];
    Point3 vel;                 // 0x4A4
    char pad4B0[0x7BC - 0x4B0];
    float f7BC;                 // 0x7BC
    float f7C0;                 // 0x7C0
    char pad7C4[0x864 - 0x7C4];
    int chase;                  // 0x864
    char pad868[0x8DC - 0x868];
    PathNode *target;           // 0x8DC
    void doSteering();
};

// Turns the steering towards what the driver asks for (stick), or towards the path target when the vehicle drives itself.
void Vehicle::doSteering()
{
    if (hold)
        return;
    float diff = f360 - f35C;
    float lim = f35C + diff * minF(1.0f, speedSq / 15.0f);
    float aim;
    if (chase) {
        if (target) {
            float d = distanceToPlane(target->line, target->line + 2, &target->at);
            if (0.0f < d)
                aim = lim;
            else
                aim = -lim;
        } else {
            float a = atan2f(f7BC, -f7C0) * 57.2948f;
            float b = atan2f(f254, -f258) * 57.2948f;
            float half = f354 * 0.5f;
            aim = b - a;
            if (!f3FC) {
                float m = f33C < 0.0f ? -f33C : f33C;
                if (half < m) {
                    float x = (m - half) / half * 10.0f;
                    if (f33C < 0.0f)
                        x = -x;
                    aim += x;
                }
            }
            if (180.0f < aim)
                aim -= 360.0f;
            else if (aim < -180.0f)
                aim += 360.0f;
            if (aim < -lim)
                aim = -lim;
            if (lim < aim)
                aim = lim;
        }
        steer += (aim - steer) * 0.25f * (60.0f * DT);
        return;
    }
    float stick = pad[driver].stick;
    if (c6C) {
        if (--c6C)
            goto skip;
    }
    if (lastStick * stick < 0.0f || (lastStick == 0.0f && stick != 0.0f)) {
        vfnD8();
        c6C = 10;
    }
skip:
    lastStick = stick;
    if (1.0f < stick)
        stick = 1.0f;
    if (stick < -1.0f)
        stick = -1.0f;
    if (gameControlPaused || (player[driver].creature && (player[driver].creature->flags & 0x400000)))
        stick = 0.0f;
    if (cutMode)
        stick = f2F0;
    float ang = 0.0f;
    Point3 v = vel;
    Point3 dir(orient[0], orient[1], 0.0f);
    normalize(dir);
    float len = normalize(v);
    if (len > 2.0f)
        ang = 90.0f - acosf(dot(v, dir)) * 57.2948f;
    ang *= 0.5f;
    float want;
    if (driver != -1 && (stick < 0.0f ? -stick : stick) > 0.125f)
        want = ang + lim * -stick;
    else
        want = ang;
    float step;
    if (steer < want)
        step = f358 * DT;
    else if (steer > want)
        step = -f358 * DT;
    else
        step = 0.0f;
    if (step > 0.0f) {
        if (steer + step > want)
            step = want - steer;
    }
    if (step < 0.0f) {
        if (steer + step < want)
            step = want - steer;
    }
    steer += step;
    if (steer < -lim)
        steer = -lim;
    if (lim < steer)
        steer = lim;
}
#endif
