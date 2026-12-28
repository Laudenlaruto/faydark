// Vehicle::msg_run (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but only with inline `min.s`/`max.s` (minF, maxF): retail has the constant first (0x270bf4: min.s f12,f12,f1 with 15.0 in f12; 0x270bf8: max.s f12,f22,f12 with -15.0 in f22),
// where C++ (?:, if, <?) puts it second. The same helper as in camera.cpp; needs an entry in tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "math3d.h"
#include "vec.h"
#include "vehicleobject.h"

class GameObject;
struct gameLinePathState;
int objectIsOffGrid(GameObject *o);
int gameLineUpdatePosition(gameLinePathState *s);
extern int localNmPlayersAlive;
extern int frameNm;
extern int gameControlPaused;
unsigned short *textGetString(char *key);
void hudSetInfoMessage(unsigned short *msg, int time, int who, char flag);
void hudClearInfoMessage();
int hudInfoMessageShowing();
int gameButtonToIcon(int button);
void usprintf(unsigned short *out, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);
int netPlayerIsConnected(int who);

static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline double dabs(double d)
{
    if (d < 0.0)
        d = -d;
    return d;
}

struct PlayerSlot {
    char pad0000[0x5570];
    struct Rider *creature;     // 0x5570
    char pad5574[0x5DA1 - 0x5574];
    unsigned char leaveTimer;   // 0x5DA1
    char pad5DA2[0x5DB0 - 0x5DA2];
};
extern PlayerSlot player[];

struct PadSlot {
    char pad00[0x0C];
    unsigned flags;             // 0x0C
    float f10;                  // 0x10
    float stickX;               // 0x14
    float stickY;               // 0x18
    char pad1C[0x58 - 0x1C];
};
extern PadSlot pad[];

struct Rider {
    char pad00[0x0C];
    unsigned flags;             // 0x0C
    char pad10[0x118 - 0x10];
    float yaw;                  // 0x118
    float pitch;                // 0x11C
};

class Vehicle : public VehicleObject {
public:
    char pad04C[0x6E - 0x4C];
    signed char hitTimer;       // 0x6E
    char pad6F[0x290 - 0x6F];
    Point3 shift;               // 0x290
    char pad29C[0x2E4 - 0x29C];
    float f2E4;                 // 0x2E4
    char pad2E8[0x328 - 0x2E8];
    float f328;                 // 0x328
    char pad32C[0x348 - 0x32C];
    float speedSq;              // 0x348
    char pad34C[0x380 - 0x34C];
    float f380;                 // 0x380
    char pad384[0x3BC - 0x384];
    int driver;                 // 0x3BC
    int seat[4];                // 0x3C0
    int seatCount;              // 0x3D0
    int f3D4;                   // 0x3D4
    char pad3D8[0x3EC - 0x3D8];
    int boardedFrame[4];        // 0x3EC
    char pad3FC[0x400 - 0x3FC];
    int hold;                   // 0x400
    char pad404[0x408 - 0x404];
    int helpPending;            // 0x408
    int waiting;                // 0x40C
    char pad410[0x45C - 0x410];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 vel;                 // 0x4A4
    char pad4B0[0x7C8 - 0x4B0];
    Point3 torque;              // 0x7C8
    Point3 force;               // 0x7D4
    char pad7E0[0x828 - 0x7E0];
    Rider *rider[4];            // 0x828
    char pad838[0x860 - 0x838];
    int f860;                   // 0x860
    int ai;                     // 0x864
    char pad868[0x8E0 - 0x868];
    char path[4];               // 0x8E0
    void startForces();
    void doAI();
    void doSteering();
    void doBrakes();
    void doThrottle();
    void doSuspension();
    void doDriveline();
    void doMisc();
    void getNewRotAndPos(Point3 *force, Point3 *torque, float dt, int a, int b);
    int checkWallCollision();
    void backup();
    int finalizePosition();
    void checkVehicleCollision();
    void removePassenger(int who);
    void msg_run();
};

// One frame of the vehicle: waiting and help messages, the force pipeline, wall and ground collision retries, then each rider's
// camera nudge.
void Vehicle::msg_run()
{
    if (objectIsOffGrid((GameObject *)this))
        return;
    if (f328 != 0.0f) {
        f328 -= 60.0f * (1.0f / 60.0f);
        if (f328 < 0.0f)
            f328 = 0.0f;
    }
    if (gameLineUpdatePosition((gameLinePathState *)path)) {
        Point3 t(0.0f, -f380 * 0.5f, 0.0f);
        matTransform(&shift, &orient, &t);
        shift += pos;
    }
    if (localNmPlayersAlive >= 2 && !ai && driver != -1 && f3D4 != localNmPlayersAlive) {
        waiting = 1;
        hudSetInfoMessage(textGetString("vehicleWait"), 180, driver, 0);
    } else if (waiting) {
        waiting = 0;
        hudClearInfoMessage();
    }
    if (!waiting && helpPending && !hold && !hudInfoMessageShowing()) {
        unsigned short buf[256];
        helpPending = 0;
        unsigned short *fmt = textGetString("vehicleHelpDriver");
        float a = gameButtonToIcon(0x40);
        float b = gameButtonToIcon(0x80);
        usprintf(buf, fmt, a, b, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        hudSetInfoMessage(buf, 300, driver, 0);
    }
    startForces();
    if (ai)
        doAI();
    doSteering();
    doBrakes();
    doThrottle();
    if (!eventE8()) {
        doSuspension();
        doDriveline();
        doMisc();
    }
    eventC0();
    if (hold || (!f860 && f2E4 == 0.0f && speedSq < 0.25f)) {
        vel.x = vel.y = vel.z = 0.0f;
    } else {
        getNewRotAndPos(&force, &torque, 1.0f / 60.0f, 0, 0);
    }
    f860 = 0;
    int bounces = 0;
    int tries = 0;
    for (;;) {
        while (checkWallCollision()) {
            getNewRotAndPos(&force, &torque, 1.0f / 60.0f, 0, 0);
            if (tries++ >= 4)
                break;
        }
        if (tries >= 4)
            backup();
        if (hitTimer)
            hitTimer--;
        if (!finalizePosition())
            break;
        if (bounces++ >= 3)
            break;
        getNewRotAndPos(&force, &torque, 1.0f / 60.0f, 0, 0);
        tries = 0;
    }
    checkVehicleCollision();

    for (int i = 0; i < seatCount; i++) {
        int who = seat[i];
        if (who != -1) {
            if (!hold) {
                if (!player[who].creature || (player[who].creature->flags & 8) || !netPlayerIsConnected(who)) {
                    removePassenger(who);
                } else if ((pad[who].flags & 0x10) && boardedFrame[who] != frameNm && !gameControlPaused
                           && (!player[who].creature || !(player[who].creature->flags & 0x400000))) {
                    player[who].leaveTimer = 20;
                    removePassenger(who);
                }
            }
            if (rider[i] && !gameControlPaused
                && (!player[who].creature || !(player[who].creature->flags & 0x400000))) {
                Rider *r = rider[i];
                r->yaw += -pad[who].stickX * 3.0f;
                r->pitch -= pad[who].stickY;
                r->pitch = maxF(-15.0f, minF(15.0f, r->pitch));
            }
        } else {
            Rider *r = rider[i];
            if (r && r->pitch != 0.0f) {
                r->pitch *= 0.84999993f;
                if (dabs(r->pitch) < 1.0)
                    r->pitch = 0.0f;
            }
        }
    }
}
#endif
