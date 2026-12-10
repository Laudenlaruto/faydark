// Vehicle::msg_run (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft: the per-frame update (messages, forces, collision retries, passengers' camera nudge); the flow follows retail,
// the double-precision tail (fptodp/dpcmp on the camera pitch) and the register allocation have not been worked on.
#ifdef NONMATCHING
#include "math3d.h"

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
extern const float D_00482160;
extern const float D_00482164;
extern const float D_00482168;
extern const float D_0048216C;
extern const float D_00482170;
extern char D_00475F58[];
extern char D_00475F68[];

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
    float stickX;               // 0x10
    float stickY;               // 0x14
    char pad18[0x58 - 0x18];
};
extern PadSlot pad[];

struct Rider {
    char pad00[0x0C];
    unsigned flags;             // 0x0C
    char pad10[0x118 - 0x10];
    float yaw;                  // 0x118
    float pitch;                // 0x11C
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x290 - 0x1C];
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
    char pad3D8[0x400 - 0x3D8];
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
    virtual void vfnC0();       // placeholders for the two virtual calls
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
    unsigned short buf[256];
    Point3 t;
    if (objectIsOffGrid((GameObject *)this))
        return;
    if (f328 != 0.0f) {
        f328 = f328 - D_00482160;
        if (f328 < 0.0f)
            f328 = 0.0f;
    }
    if (gameLineUpdatePosition((gameLinePathState *)path)) {
        t.x = 0.0f;
        t.y = -f380 * 0.5f;
        t.z = 0.0f;
        matTransform(&shift, &orient, &t);
        shift.x += pos.x;
        shift.y += pos.y;
        shift.z += pos.z;
    }
    if (localNmPlayersAlive >= 2 && !ai && driver != -1 && f3D4 != localNmPlayersAlive) {
        waiting = 1;
        hudSetInfoMessage(textGetString(D_00475F58), 180, driver, 0);
    } else if (waiting) {
        hudClearInfoMessage();
        waiting = 0;
    }
    if (!waiting && helpPending && !hold && !hudInfoMessageShowing()) {
        helpPending = 0;
        unsigned short *fmt = textGetString(D_00475F68);
        int a = gameButtonToIcon(0x40);
        int b = gameButtonToIcon(0x80);
        usprintf(buf, fmt, (float)a, (float)b, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        hudSetInfoMessage(buf, 300, driver, 0);
    }
    startForces();
    if (ai)
        doAI();
    doSteering();
    doBrakes();
    doThrottle();
    vfnC0();
    doSuspension();
    doDriveline();
    doMisc();
    vfnC0();
    if (hold || (!f860 && f2E4 == 0.0f && speedSq < 0.25f)) {
        vel.x = 0.0f;
        vel.z = 0.0f;
        vel.y = 0.0f;
    } else {
        getNewRotAndPos(&force, &torque, D_00482164, 0, 0);
    }
    f860 = 0;
    int bounces = 0;
    int tries = 0;
    for (;;) {
        if (checkWallCollision()) {
            getNewRotAndPos(&force, &torque, D_00482168, 0, 0);
            if (tries++ < 4)
                continue;
        }
        if (tries >= 4)
            backup();
        if (((char *)this)[0x6E])
            ((char *)this)[0x6E]--;
        if (finalizePosition() && bounces++ < 3) {
            getNewRotAndPos(&force, &torque, D_0048216C, 0, 0);
            tries = 0;
            continue;
        }
        break;
    }
    checkVehicleCollision();
    for (int i = 0; i < seatCount; i++) {
        int who = seat[i];
        Rider *r = rider[i];
        if (who == -1) {
            if (r && r->pitch != 0.0f) {
                r->pitch = r->pitch * D_00482170;
                double d = r->pitch;
                if (d < 0.0)
                    d = -d;
                if (d < 0.01)
                    r->pitch = 0.0f;
            }
            continue;
        }
        if (!hold) {
            Rider *c = player[who].creature;
            if (!c || !(c->flags & 8)) {
                if (netPlayerIsConnected(who)) {
                    if ((pad[who].flags & 0x10) && ((int *)this)[0x3EC / 4 + who] != frameNm && !gameControlPaused) {
                        if (!c || !(c->flags & 0x400000)) {
                            player[who].leaveTimer = 20;
                            removePassenger(who);
                        }
                    }
                }
            } else {
                removePassenger(who);
            }
        }
        r = rider[i];
        if (r && !gameControlPaused && (!player[who].creature || !(player[who].creature->flags & 0x400000))) {
            r->yaw += -pad[who].stickX * 3.0f;
            float p = r->pitch - pad[who].stickY;
            float lim = 15.0f;
            r->pitch = p < lim ? p : lim;
            if (r->pitch < -15.0f)
                r->pitch = -15.0f;
        }
    }
}
#endif
