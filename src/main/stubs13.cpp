// Small member functions of monsters, props and vehicles (stand-in classes; layouts only as far as used).
#include "creature.h"
#include "math3d.h"
#include "body.h"

extern int frameNm;
void soundStopSound(int id);

struct Commander {
    char pad000[0xC];
    GameObject *obj;            // 0xC
};

class VehicleBodySphere : public GameObject {
public:
    GameObject *owner;          // 0x4C
    void msg_collision(GameObject *o);
};
void VehicleBodySphere::msg_collision(GameObject *o) { owner->msg_collision(o); }

class Orc {
public:
    char pad000[0x468];
    Commander *commander;       // 0x468
    int commanderValid();
};
int Orc::commanderValid()
{
    if (commander && !(commander->obj->flags & 8))
        return 1;
    return 0;
}

class WoodElfSoldier {
public:
    char pad000[0x3C0];
    Commander *commander;       // 0x3C0
    int commanderValid();
};
int WoodElfSoldier::commanderValid()
{
    if (commander && !(commander->obj->flags & 8))
        return 1;
    return 0;
}

class Skeleton {
public:
    char pad000[0x3C0];
    struct SkelCommander {
        char pad000[0xC];
        Skeleton *skel;         // 0xC
    } *commander;               // 0x3C0
    int bIsCircular(Skeleton *a, Skeleton *b);
};
int Skeleton::bIsCircular(Skeleton *a, Skeleton *b)
{
    if (!a)
        return 1;
    if (!a->commander)
        return 0;
    if (a->commander->skel == b)
        return 1;
    return bIsCircular(a->commander->skel, b);
}

class NPC {
public:
    char pad000[0xC];
    int flags;                  // 0xC
    char pad010[0x46C - 0x10];
    void *vehicle;              // 0x46C
};

class Vehicle {
public:
    char pad000[0x328];
    float f328;                 // 0x328
    char pad32C[0x3C0 - 0x32C];
    int passengerIds[4];        // 0x3C0
    int maxPassengers;          // 0x3D0
    int passengers;             // 0x3D4
    char pad3D8[0x43C - 0x3D8];
    Quat quat;                  // 0x43C
    char pad44C[0x864 - 0x44C];
    int hasDriver;              // 0x864

    void AddNPCDriver(NPC *npc);
    int haveRoom();
    int isPassenger(int id);
    void startForces();
    void msg_collision(GameObject *o);
    void GetNPCPosition(Point3 *p, short *yaw);
    void getSeatPosition(int seat, Point3 *p);
    void addPassenger(int id);
    void removePassenger(int id);
    void msg_poke(int id);
    void Kick();
    void setMassAndIBody();
    float getEngineTorque();
    void getNewRotAndPos(Point3 *a, Point3 *b, float t, int c, int d);
    void stopGuessForce();
    void changeOrientation(Point3 p);
    float rayHit(Point3 *pos, Point3 *unused, float scale, Point3 *out);
    int getClosestSeat(Point3 *p);
    void startGuessForce();
    void GetPositionAndYaw(Point3 *a, Point3 *out, short *yaw);
    void RemoveNPCDriver(NPC *npc);
    void queryGuessPosition(Point3 *a, Point3 *b);
};

void Vehicle::queryGuessPosition(Point3 *a, Point3 *b)
{
    Point3 *p = (Point3 *)((char *)this + 0x284);
    matTransform(a, (Matrix33 *)((char *)this + 0x480), b);
    float px = p->x;
    a->x = a->x + px;
    a->y = a->y + p->y;
    a->z = a->z + p->z;
}

struct __attribute__((packed, aligned(4))) Quad8 {
    long long a;
};
struct Quad16 {
    Quad8 a, b;
};

void quatToMat(Matrix33 *m, Quat *q);
extern const float D_0048227C;

void Vehicle::stopGuessForce()
{
    char *o = (char *)this;
    getNewRotAndPos((Point3 *)(o + 0x7E0), (Point3 *)(o + 0x7EC), D_0048227C, 0, 1);
    *(Point3 *)(o + 0x284) = *(Point3 *)(o + 0x10);
    *(Matrix33 *)(o + 0x480) = *(Matrix33 *)(o + 0x45C);
    *(Point3 *)(o + 0x4A4) = *(Point3 *)(o + 0x260);
    *(Point3 *)(o + 0x4B0) = *(Point3 *)(o + 0x278);
    *(Point3 *)(o + 0x10) = *(Point3 *)(o + 0x26C);
    *(Quad16 *)(o + 0x43C) = *(Quad16 *)(o + 0x44C);
    quatToMat((Matrix33 *)(o + 0x45C), (Quat *)(o + 0x43C));
}

void Vehicle::changeOrientation(Point3 p)
{
    Quat half, out;
    half.x = p.x * 0.5f;
    half.y = p.y * 0.5f;
    half.z = p.z * 0.5f;
    half.w = 0.0f;
    quatMul(&out, &quat, &half);
    quat.x += out.x;
    quat.y += out.y;
    quat.z += out.z;
    quat.w += out.w;
    quatNormalize(&quat);
    quatToMat((Matrix33 *)((char *)this + 0x45C), &quat);
}

extern _worldHeader *world;
extern float D_00482284;
float worldTestForbidden(_worldHeader *w, Point3 at, float radius);

float Vehicle::rayHit(Point3 *pos, Point3 *unused, float scale, Point3 *out)
{
    float h = worldTestForbidden(world, *pos, 16.0f);
    float r = D_00482284;
    if (h != 1.0f) {
        h = worldFindHeight(world, *pos, 16.0f);
        h = pos->z - h;
        out->z = 1.0f;
        out->y = 0;
        out->x = 0;
        return h / scale;
    }
    return r;
}

extern float D_00482270;

int Vehicle::getClosestSeat(Point3 *p)
{
    // NONMATCHING (54/56 aligned): retail loads D_00482270 before the loop test and fills the branch delay slot with `best = -1`.
    int i = 1;
    float bestDist = D_00482270;
    int best = -1;
    for (; i < maxPassengers; i++) {
        if (passengerIds[i] == -1) {
            Point3 v;
            getSeatPosition(i, &v);
            float dx = v.x - p->x;
            float dy = v.y - p->y;
            float d = __builtin_sqrtf(dx * dx + dy * dy);
            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    return best;
}

#ifdef NONMATCHING
// FAKEMATCH: matches only with the six zero stores made through volatile pointers (retail's store order).
void Vehicle::startGuessForce()
{
    char *o = (char *)this;
    *(Point3 *)(o + 0x260) = *(Point3 *)(o + 0x4A4);
    *(Point3 *)(o + 0x278) = *(Point3 *)(o + 0x4B0);
    *(Point3 *)(o + 0x26C) = *(Point3 *)(o + 0x10);
    *(Quad16 *)(o + 0x44C) = *(Quad16 *)(o + 0x43C);
    volatile float *f = (volatile float *)(o + 0x7E0);
    volatile float *g = (volatile float *)(o + 0x7EC);
    float z = 0.0f;
    f[2] = z;
    f[0] = z;
    f[1] = z;
    g[2] = z;
    g[0] = z;
    g[1] = z;
}
#endif

extern float D_00482280;

float Vehicle::getEngineTorque()
{
    char *o = (char *)this;
    float t, sc, a, b, v;
    float *tb;
    int i, j;
    if (*(int *)(o + 0x400) != 0)
        return 0.0f;
    t = *(float *)(o + 0x2EC);
    sc = *(float *)(o + 0x2E4);
    tb = (float *)(*(char **)(o + 0x804) + 8);
    i = (int)(t * D_00482280);
    j = i + 1;
    if (i >= 10)
        i = 9;
    if (j >= 10)
        j = 9;
    float *tbj = tb;
    tbj = (float *)((unsigned)(j * 4) + (unsigned)tbj);
    b = *tbj;
    tb = (float *)((unsigned)(i * 4) + (unsigned)tb);
    a = *tb;
    v = a + (b - a) * ((t - (float)(i * 1000)) * D_00482280);
    v *= sc;
    if (sc == 0.0f)
        v -= t * *(float *)(o + 0x394);
    return v;
}

void Vehicle::GetPositionAndYaw(Point3 *a, Point3 *out, short *yaw)
{
    Point3 v;
    matTransform(&v, (Matrix33 *)((char *)this + 0x45C), a);
    Point3 *p = (Point3 *)((char *)this + 0x10);
    v.x += p->x;
    v.y += p->y;
    v.z += p->z;
    *out = v;
    *yaw = iatan2(-*(float *)((char *)this + 0x46C), -*(float *)((char *)this + 0x468));
}

void Vehicle::RemoveNPCDriver(NPC *npc)
{
    Creature *c = (Creature *)npc;
    hasDriver = 0;
    c->flags &= ~1;
    if (c->findTagString("showName", 0))
        c->flags |= 0x100000;
    c->setState(0);
    *(int *)((char *)c + 0x46C) = 0;
}

extern const float D_00482274;
extern const float D_00482278;

void Vehicle::setMassAndIBody()
{
    char *o = (char *)this;
    float m = *(float *)(o + 0x374);
    float x = *(float *)(o + 0x378) * D_00482274;
    float y = *(float *)(o + 0x37C) * D_00482274;
    float z = *(float *)(o + 0x380) * D_00482274;
    float a, b, c, r;
    *(float *)(o + 0x29C) = m;
    x = x * x;
    y = y * y;
    z = z * z;
    r = 1.0f / m;
    a = m * (x + y) * D_00482278;
    c = m * (z + y) * D_00482278;
    b = m * (x + z) * D_00482278;
    *(float *)(o + 0x2A0) = r;
    *(float *)(o + 0x4C0) = a;
    *(float *)(o + 0x4BC) = c;
    *(float *)(o + 0x4C4) = b;
    *(float *)(o + 0x4CC) = 1.0f / a;
    *(float *)(o + 0x4C8) = 1.0f / c;
    *(float *)(o + 0x4D0) = 1.0f / b;
}

extern char levelName[];
extern "C" int strcmp(const char *, const char *);

void Vehicle::msg_poke(int id) { addPassenger(id); }

void Vehicle::Kick()
{
    if (strcmp(levelName + 0x51, "lava2") == 0) {
        removePassenger(0);
        removePassenger(1);
        removePassenger(2);
        removePassenger(3);
    }
}

void Vehicle::GetNPCPosition(Point3 *p, short *yaw)
{
    getSeatPosition(0, p);
    *yaw = iatan2(-*(float *)((char *)this + 0x46C), -*(float *)((char *)this + 0x468));
}

void Vehicle::msg_collision(GameObject *o)
{
    if ((o->flags & 0x40) && *(int *)((char *)o + 0x530))
        return;
    listOnewayLink((ListHead *)((char *)this + 0x858), (ListHead *)o, o);
}

#ifdef NONMATCHING
// FAKEMATCH: matches only with the zero stores made through a volatile pointer (retail's store order).
void Vehicle::startForces()
{
    volatile float *f = (volatile float *)this;
    float z = 0.0f;
    f[0x7C8 / 4] = z;
    f[0x7DC / 4] = z;
    f[0x7D8 / 4] = z;
    f[0x7D4 / 4] = z;
    f[0x7D0 / 4] = z;
    f[0x7CC / 4] = z;
}
#endif

int Vehicle::isPassenger(int id)
{
    int i;
    for (i = 0; i < maxPassengers; i++) {
        if (passengerIds[i] == id)
            return 1;
    }
    return 0;
}

void Vehicle::AddNPCDriver(NPC *npc)
{
    hasDriver = 1;
    npc->vehicle = this;
    npc->flags = (npc->flags | 1) & 0xFFEFFFFF;
}

int Vehicle::haveRoom()
{
    if (passengers >= maxPassengers)
        return 0;
    if (f328 != 0.0f)
        return 0;
    return 1;
}

class AutoProp {
public:
    char pad000[0xC];
    int flags;                  // 0xC
    void setPassableState(bool b);
};

class HackDoor : public AutoProp {
public:
    void setPassableState(bool b);
};
void HackDoor::setPassableState(bool b)
{
    AutoProp::setPassableState(b);
    flags |= 1;
}

extern "C" int sprintf(char *, const char *, ...);
void *lumpFindResource(char *lump, char *name);
void soundChangeSequenceVolume(int id, float v);
void soundMakePersistant(int id);

class LavaTractor {
public:
    char pad000[0x2E4];
    float rpm;                  // 0x2E4
    char pad2E8[0x3BC - 0x2E8];
    int f3BC;                   // 0x3BC
    char pad3C0[0x938 - 0x3C0];
    int sound1;                 // 0x938
    int sound2;                 // 0x93C
    void eventActivate();
    void eventGasOn();
    void eventGasOff();
    void eventCollisionWall(Point3 *vel, Point3 *normal);
    void eventCurRPM();
    void eventSteeringChange();
    void eventDeActivate();
};

// Starts the idle and move loops; the move loop begins silent and both stay alive.
void LavaTractor::eventActivate()
{
    sound1 = soundPlaySequence((AnimationHeader *)lumpFindResource("tractor.lmp", "lavatractor_idle.anm"), (GameObject *)this, 1.0f);
    sound2 = soundPlaySequence((AnimationHeader *)lumpFindResource("tractor.lmp", "lavatractor_move.anm"), (GameObject *)this, 1.0f);
    soundChangeSequenceVolume(sound2, 0.0f);
    soundMakePersistant(sound1);
    soundMakePersistant(sound2);
}

// Plays one of the three accelerate sounds.
void LavaTractor::eventGasOn()
{
    char buf[0x80];
    unsigned int rnd = ((GameObject *)this)->eRand();
    int index = (rnd % 3u) + 1;
    sprintf(buf, "lavatractor_accelerate%d.anm", index);
    int res = (int)lumpFindResource("tractor.lmp", buf);
    soundPlaySequence((AnimationHeader *)res, (GameObject *)this, 1.0f);
}

// Plays one of the three decelerate sounds.
void LavaTractor::eventGasOff()
{
    char buf[0x80];
    unsigned int rnd = ((GameObject *)this)->eRand();
    int index = (rnd % 3u) + 1;
    sprintf(buf, "lavatractor_decelerate%d.anm", index);
    int res = (int)lumpFindResource("tractor.lmp", buf);
    soundPlaySequence((AnimationHeader *)res, (GameObject *)this, 1.0f);
}

// A hard enough hit (the wall normal against the velocity) plays one of the three metal collision sounds.
void LavaTractor::eventCollisionWall(Point3 *vel, Point3 *normal)
{
    char buf[0x80];
    if (normal->x * vel->x + normal->y * vel->y + normal->z * vel->z < -2.6469669342042f) {
        unsigned int rnd = ((GameObject *)this)->eRand();
        int index = (rnd % 3u) + 1;
        sprintf(buf, "lavatractor_coll_metal%d.anm", index);
        soundPlaySequence((AnimationHeader *)lumpFindResource("tractor.lmp", buf), (GameObject *)this, 1.0f);
    }
}

// Cross-fades the idle and move loops by the engine speed.
void LavaTractor::eventCurRPM()
{
    if (f3BC == -1)
        return;
    soundChangeSequenceVolume(sound1, 1.0f - rpm);
    soundChangeSequenceVolume(sound2, rpm);
}

// Plays one of the three wheel-turn sounds.
void LavaTractor::eventSteeringChange()
{
    char buf[0x80];
    unsigned int rnd = ((GameObject *)this)->eRand();
    int index = (rnd % 3u) + 1;
    sprintf(buf, "lavatractor_wheel_turn%d.anm", index);
    int res = (int)lumpFindResource("tractor.lmp", buf);
    soundPlaySequence((AnimationHeader *)res, (GameObject *)this, 1.0f);
}
void LavaTractor::eventDeActivate()
{
    soundStopSound(sound1);
    soundStopSound(sound2);
}

struct WebTarget {
    char pad000[0xC];
    struct Owner {
        char pad000[0xC];
        int flags;              // 0xC
        char pad010[0x2F4 - 0x10];
        int f2F4;               // 0x2F4
    } *owner;                   // 0xC
};

class Web {
public:
    char pad000[0xC];
    int f0C;                    // 0xC
    char pad010[0x1C - 0x10];
    WebTarget *target;          // 0x1C
    char pad020[0x2C - 0x20];
    int active;                 // 0x2C

    void breakWeb();
};
void Web::breakWeb()
{
    if (f0C && target) {
        WebTarget::Owner *o = target->owner;
        if (o->flags & 0x20)
            o->f2F4 = 0;
    }
    active = 0;
}

