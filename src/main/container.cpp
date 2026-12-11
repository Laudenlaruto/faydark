// Unit main/Container.
#include "gameobject.h"
#include "trigger.h"
#include "timer.h"
#include "container.h"
#include "monsters.h"
#include "player.h"
#include "vec.h"
#include "map.h"

void objectAddToRunList(GameObject *obj);
extern GameObject::resourceMap *chestResourceList[];
int MC_Busy(void);
int DLG_CheckMutex();
void MC_SaveGameBrowser(int player);
extern const char D_004853A0[];     // "onOnly"
extern const char D_004853A8[];     // "offOnly"
extern const char D_004853E0[];     // "time"
extern const float D_00481598;      // the time step of a frame
extern const float D_004816E0;      // base height of the sparks' glow

// A glowing halo sprite that pulses with the frame counter (orange for sparks).
void Sparks::msg_draw()
{
    float f = isin(frameNm << 10) * 250.0f;
    P_FaceSprite(pos, 5.0f, f + D_004816E0, 0xFF, 0xC8, 0x32, 0x80, haloTexture1, (short)(frameNm << 9), 3);
}

// The same halo in blue.
void IceBall::msg_draw()
{
    float f = isin(frameNm << 10) * 250.0f;
    P_FaceSprite(pos, 5.0f, f + 8000.0f, 0x32, 0x64, 0xFF, 0x80, haloTexture1, (short)(frameNm << 9), 3);
}

// Swings on and off while active; at either end it sends the actions (on, or off when it was swinging down), unless the
// "onOnly" or "offOnly" tag forces the side, and leaves itself ready (flag 0x100000) when not forced.
void Lever::msg_run()
{
    int changed = 0;
    if (active) {
        level += dir * 1.5f * D_00481598;
        if (level >= 1.0f) {
            level = 1.0f;
            changed = 1;
        }
        if (level < 0.0f) {
            level = 0.0f;
            changed = 1;
        }
        if (changed) {
            int on;
            int forced = 0;
            objectRemoveFromRunList(this);
            active = 0;
            on = dir == 1;
            if (findTagInt((char *)D_004853A0, 0)) {
                on = 1;
                forced = 1;
            }
            if (findTagInt((char *)D_004853A8, 0)) {
                on = 0;
                forced = 1;
            }
            objectDoMyActions(this, on);
            dir *= -1;
            if (!forced)
                flags |= 0x100000;
        }
    }
}

// Loads its level, flags, direction and whether it still swings (back in the run list when it does).
int Lever::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    float v = *(float *)(buf - 4);
    buf += 4;
    int fl = *(int *)(buf - 4);
    buf += 1;
    level = v;
    flags = fl;
    signed char c = *(signed char *)(buf - 1);
    buf += 1;
    dir = c;
    signed char d = *(signed char *)(buf - 1);
    active = d;
    if (d != 0)
        objectAddToRunList(this);
    return buf - start;
}

void worldSetDoorCollision(_worldHeader *w, int door, int on);
void worldMoveDoor(_worldHeader *w, int door, Point3 pos, short heading);

// Loads whether the door is open; an open one is moved up out of the way (300 units below its closed place) and drops
// the ready flag.
int DoorSecret::msg_load(char *buf)
{
    char *start = buf;
    buf++;
    char c = buf[-1];
    f58 = c;
    if (c) {
        worldSetDoorCollision(world, f4C, 0);
        worldMoveDoor(world, f4C, Point3(0.0f, 0.0f, -300.0f), 0);
        flags &= 0xFFEFFFFF;
    }
    return buf - start;
}

extern char D_004706A8[];     // "savepnt.lmp"
extern char D_00470700[];     // "float.anm"

// Loads whether it is lit (and how); a lit savepoint switches its light on and floats, and always rejoins the run list.
int Savepoint::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    int v = *(int *)(buf - 4);
    buf++;
    f80 = v;
    if (v) {
        lightActivate(&light);
        fC4 = 1;
        f78 = modelGetActiveChunks((_modelHeader *)resources[1].anim, 1);
        anim.count = 0;
        animAdd(&anim, (AnimationHeader *)lumpFindResource(D_004706A8, D_00470700), 3);
    }
    objectAddToRunList(this);
    int b1 = (signed char)buf[-1];
    buf++;
    fC5 = b1;
    int b2 = (signed char)buf[-1];
    fC6 = b2;
    if (f80)
        fC5 = 1;
    return buf - start;
}

// Saves its five names (through the string pool), its size and its flags.
int Container::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = objectSaveAddToStringPool(f4C);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f50);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f54);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f58);
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool(f5C);
    buf += 4;
    *(short *)buf = (short)radius;
    buf += 2;
    *(short *)buf = (short)height;
    buf += 2;
    *(int *)buf = f68;
    buf += 4;
    return buf - start;
}

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);

// Draws its model (f60, texture f64) with a shadow, turned a quarter turn from its heading.
void Container::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    _drawRecord *rec = modelDrawShadow((_modelHeader *)f60, 1, &mat, 0, 1);
    modelDraw((_modelHeader *)f60, (_texture *)f64, 1, pos, &mat, 0, -1, rec, 0);
}

void matRot(Matrix34 *m, int axis, short ang);

#ifdef NONMATCHING
// 58/61 aligned, same size 0xf4: only the store of mid.x is scheduled later than retail (after the activeChunks load).
// Draws the eyeball and its lid, tilted by the pitch tag and centred on half its height.
void CdEyeball::msg_draw()
{
    struct { float m[16]; } m44;    // retail reserves a 4x4 for the 3x4 transform
    Point3 at = pos;
    matMakeTransYawScale((Matrix34 *)&m44, at, heading, speedScale);
    matRot((Matrix34 *)&m44, 1, f3C0);
    Point3 mid;
    mid.x = pos.x;
    mid.z = pos.z + height * 0.5f;
    mid.y = pos.y;
    modelDraw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 1, mid, (Matrix34 *)&m44, 0, activeChunks, 0, 0);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 1, mid, (Matrix34 *)&m44, 0, activeChunks, 0, 0);
}
#endif

// Looks at its first enemy, never turning more than 0x1770 away from its resting heading.
void CdEyeball::msg_run()
{
    objectActivationCheck(0x258);
    vfn19b();
    if (enemies.first)
        turnToFace(0, ((GameObject *)enemies.first->object)->pos);
    int cur = f3C2;
    int diff = (short)(cur - heading);
    if (diff > 0x1770)
        heading = cur - 0x1770;
    else if (diff < -0x1770)
        heading = cur + 0x1770;
}
GameObject *objectFindObject(char *name);
extern char D_004853C8[];       // "target"

// Names the poke the same as its target does.
int PokeReflector::msg_getPokeName(unsigned short *buf, int who)
{
    *buf = 0;
    if (findTagString(D_004853C8, 0)) {
        GameObject *o = objectFindObject(findTagString(D_004853C8, 0));
        if (o)
            return o->msg_getPokeName(buf, who);
    }
}

void *objectFindObject(char *name, GameObject **out, int mode);

#ifdef NONMATCHING
// 38/43 aligned, same size 0xac: retail reloads found[0] at the top of the loop, here the first test's load is reused
// (lw v0 kept in a2).
// Passes the poke on to everything its target names.
void PokeReflector::msg_poke(int who)
{
    GameObject *found[16];
    if (findTagString(D_004853C8, 0)) {
        objectFindObject(findTagString(D_004853C8, 0), found, 0x10);
        for (GameObject **p = found; *p; p++)
            (*p)->msg_poke(who);
    }
}
#endif

// Draws the door's model turned half way round, then rolled by f58 about the x axis.
void RollDoor::msg_draw()
{
    Matrix34 mat;
    _modelHeader *model = (_modelHeader *)resources[1].anim;
    _texture *tex = (_texture *)resources[2].anim;
    matMakeTransYaw(&mat, pos, heading - 0x8000);
    matRot(&mat, 0, f58);
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
}

float evalHermite(float t, float p0, float p1, float m0, float m1);

// Draws the handle, swung about the x axis by how far it is thrown.
void Lever::msg_draw()
{
    Matrix34 mat;
    _modelHeader *model = (_modelHeader *)resources[1].anim;
    _texture *tex = (_texture *)resources[2].anim;
    matMakeTransYaw(&mat, pos, heading);
    matRot(&mat, 0, (short)evalHermite(level, -7000.0f, 7000.0f, 0.0f, 0.0f));
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
}

struct PlayerSlot {
    char pad0000[0xAC];
    float hp;                   // 0xAC
    char pad00B0[0x5570 - 0xB0];
    GameObject *creature;       // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];
float icos(int a);
float isin(int a);
extern char D_004707E0[];     // "PullLever"
extern char D_004707F0[];     // "PushLever"

#ifdef NONMATCHING
// 56/84 aligned, 8 bytes smaller than retail (0x148 against 0x150): retail multiplies the slot index in the prologue
// (3-operand mult, the 0x5570 offset folded into the %hi/%lo pair), and orders the loads of the subtraction differently.
// Names the poke "PullLever" or "PushLever" by which side of the handle the player stands on.
int Lever::msg_getPokeName(unsigned short *buf, int who)
{
    Point3 p = player[who].creature->pos;
    Point3 fwd(icos(heading - 0x4000), isin(heading - 0x4000), 0.0f);
    Point3 d = p - pos;
    if ((d.x * fwd.x + d.y * fwd.y + d.z * fwd.z) * dir > 0.0f)
        ustrcpy(buf, textGetString(D_004707E0));
    else
        ustrcpy(buf, textGetString(D_004707F0));
    return 1;
}
#endif

int worldGetDoorHeight(_worldHeader *w, int door);

// Loads its door, speed, state and whether it is moving; a moving one rejoins the run list and drops the ready flag.
int RollDoor::msg_load(char *buf)
{
    char *start = buf;
    int a = *(int *)((buf += 4) - 4);
    int b = *(int *)((buf += 4) - 4);
    float c = *(float *)((buf += 4) - 4);
    int d = *(int *)((buf += 4) - 4);
    f4C = b;
    f5A = a;
    f50 = c;
    f54 = d;
    worldSetDoorCollision(world, (short)b, 1);
    f4E = worldGetDoorHeight(world, f4C);
    if (f5A) {
        flags &= 0xFFEFFFFF;
        objectAddToRunList(this);
    }
    return buf - start;
}

// Loads its swing speed, its direction and its angle; one that is swinging rejoins the run list and drops the ready flag.
int DoorSwing::msg_load(char *buf)
{
    char *start = buf;
    int a = *(short *)((buf += 2) - 2);
    f50 = a;
    int b = *(short *)((buf += 2) - 2);
    f58 = b;
    float c = *(float *)((buf += 4) - 4);
    f54 = c;
    if (a) {
        flags &= 0xFFEFFFFF;
        worldSetDoorCollision(world, f4C, 0);
        flags |= 1;
        objectAddToRunList(this);
    }
    unsigned char u = f58;
    float zero = 0.0f;
    Point3 p;
    p.x = zero;
    p.y = zero;
    p.z = zero;
    int dir = (signed char)u;
    worldMoveDoor(world, f4C, p, (short)(f50 * dir));
    return buf - start;
}

extern char D_00485380[];     // "fx.lmp"
extern char D_00470610[];     // "door_stn_open.anm"

// Poked: drops the ready flag and, if it has a door, starts opening with the stone door sound.
void RollDoor::msg_poke(int who)
{
    flags &= 0xFFEFFFFF;
    if (f4C >= 0) {
        objectAddToRunList(this);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470610), this, 1.0f);
        f5A = 1;
    }
}

extern const float D_00481594;
extern const float D_00481560;
extern const float D_00481564;
extern const float D_00481568;
extern char levelName[];
extern char D_00485388[];     // "gothic"
char *strstr(const char *s, const char *sub);

#ifdef NONMATCHING
// 61/73 aligned, 4 bytes smaller than retail (0x120 against 0x124): retail loads f50 (lhu) early, ahead of the bounce tests, and f58
// (lbu + sll/sra) only after them; here the compiler loads f58 first (lb) in the delay slots.
// Runs: swings by its speed, damped; on the gothic levels it bounces back at one end and everywhere else at the other, then
// stops once it is slow enough.
void DoorSwing::msg_run()
{
    float zero = 0.0f;
    f50 = (short)((short)f50 + f54);
    f54 = f54 * D_00481560;
    Point3 p;
    p.x = zero;
    p.y = zero;
    p.z = zero;
    if (strstr(levelName + 0x51, D_00485388)) {
        if ((short)f50 >= 0x43E9 && f54 > zero)
            f54 = -f54 * D_00481564;
    } else {
        if ((short)f50 >= 0x637D && f54 > zero)
            f54 = -f54 * D_00481568;
    }
    unsigned char u = f58;
    int dir = (signed char)u;
    worldMoveDoor(world, f4C, p, (short)(f50 * dir));
    if (fabsf(f54) < 1.0f)
        objectRemoveFromRunList(this);
}
#endif

// Runs: rolls up along its heading while speeding up, switches its collision off after 0x78 frames and stops after 0x96.
void RollDoor::msg_run()
{
    if (f54 >= 0x79)
        worldSetDoorCollision(world, f4C, 0);
    if (f54++ >= 0x97) {
        objectRemoveFromRunList(this);
        flags |= 2;
    } else {
        pos.x -= icos(heading + 0x4000) * f50;
        pos.y -= isin(heading + 0x4000) * f50;
        f58 = (short)(f58 - f50 * 200.0f);
        f50 += D_00481594;
    }
}

extern char D_00485368[];     // "key"
extern char D_004705D0[];     // "DoorLocked"
void playerPlaySound(int who, int sound);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

// Poked: a door with a "key" script only opens when that script allows it, else it says it is locked; once open it starts the stone door sound.
void DoorSecret::msg_poke(int who)
{
    if (findTagString(D_00485368, 0)) {
        if (scriptStart(findTagString(D_00485368, 0)) == 0) {
            playerPlaySound(who, 7);
            hudSetInfoMessage(textGetString(D_004705D0), 0xB4, -1, 0);
            return;
        }
    }
    flags &= 0xFFEFFFFF;
    f58 = 1;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470610), this, 1.0f);
    f54 = frameNm;
}

// Poked: opens the save browser for the poker (unless a card access or dialog is busy), lights up and does its actions.
void Savepoint::msg_poke(int who)
{
    if (!MC_Busy() && !DLG_CheckMutex()) {
        f84 = 1;
        MC_SaveGameBrowser(who);
        lightActivate(&light);
        fC4 = 1;
        objectDoMyActions(this, 1);
    }
}

extern int nmPlayersAlive;
extern int playersAlive[4];
int netPlayerIsLocal(int player);

// Counts the living players within 120 units (fC8, and fC9 if one of them is local); fC6 latches once nobody is within 150.
// fC7 is the count, or -1 when a player whose creature has flag 0x400000 is about too.
void Savepoint::updatePlayersReady()
{
    int near = 0;
    int inner = 0;
    int flagged = 0;
    fC8 = 0;
    fC7 = 0;
    fC9 = 0;
    for (int i = 0; i < nmPlayersAlive; i++) {
        GameObject *c = player[playersAlive[i]].creature;
        if (c && (c->flags & 0x400000))
            flagged = 1;
        int d = (int)distSq(&c->pos, &pos);
        if (d < 0x3840) {
            if (netPlayerIsLocal(playersAlive[i]))
                fC9 = 1;
            near++;
            fC8++;
        }
        inner += d < 0x57E4;
    }
    if (fC6 == 0 && inner == 0)
        fC6 = 1;
    fC7 = near;
    if ((char)near && flagged)
        fC7 = -1;
}

extern ParticleDef teleportParticle1, teleportParticle2;

// NONMATCHING: 111/159 aligned, 0x274 vs 0x27c; the structure is retail's (a pos pointer per loop, signed eRand) but the
// scheduler loads pos.z first and keeps the two Point3 base registers the other way round (s3/s4).
// Sprays two kinds of particles over the pad every frame, scattered across its width and a 65-unit-high column.
#ifdef NONMATCHING
void Teleporter::msg_run()
{
    objectActivationCheck(0x258);
    for (int i = 0; i >= 0; i--) {
        Point3 p;
        Point3 v;
        Point3 *at = &pos;
        float r = (float)(int)eRand() * 0.0000152587890625f + -0.5f;
        p.x = 2.0f * (icos(heading) * r * 27.0f);
        p.y = 2.0f * (isin(heading) * r * 27.0f);
        p.z = 2.0f * (((float)(int)eRand() * 0.0000152587890625f + -0.5f) * 65.0f) + 65.0f + at->z;
        p.x += at->x;
        p.y += at->y;
        v.x = v.y = v.z = 0.0f;
        P_AddParticle(&teleportParticle1, &p, &v, 0.0f);
    }
    for (int i = 0; i >= 0; i--) {
        Point3 p;
        Point3 v;
        Point3 *at = &pos;
        float r = (float)(int)eRand() * 0.0000152587890625f + -0.5f;
        p.x = 2.0f * (icos(heading) * r * 27.0f);
        p.y = 2.0f * (isin(heading) * r * 27.0f);
        p.z = 2.0f * (((float)(int)eRand() * 0.0000152587890625f + -0.5f) * 65.0f) + 65.0f;
        p.x += at->x;
        p.y += at->y;
        p.z += at->z;
        v.x = v.y = v.z = 0.0f;
        P_AddParticle(&teleportParticle2, &p, &v, 0.0f);
    }
}
#endif

extern float D_00481590;

// Draws the crystal (with a shadow); once poked (f80 counts the frames) the ambient light is raised and a pulsing halo
// sprite is placed at its shadow point, where the crystal's light follows.
void Savepoint::msg_draw()
{
    if (f80) {
        int v = f80 * 4 - 0x20;
        v = v >= 0x11 ? 0x10 : v;
        short amb[4] = {v, v, v, 0};
        lightSetAmbientOffset(amb);
    } else {
        static short offset[4];
        lightSetAmbientOffset(offset);
    }
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    _modelHeader *model = (_modelHeader *)resources[1].anim;
    _texture *tex = (_texture *)resources[2].anim;
    _drawRecord *rec = modelDrawShadow(model, 0, &mat, f80 ? &anim : 0, 0);
    modelDraw(model, tex, 0, pos, &mat, f80 ? &anim : 0, f78, rec, 0);
    if (f80) {
        Point3 at;
        float spin;
        modelGetShadowPos(model, &anim, pos, heading, modelGetNmShadowPoints(model) - 1, &at, &spin, 0, 1.0f);
        P_FaceSprite(at, 18.0f, isin(f80 << 9) * 2000.0f + D_00481590, 0x64, 0x64, 0xBC, 0x40, haloTexture2, 0, 2);
        *(Point3 *)&light.x = at;
        lightUpdatePosition(&light);
    }
    lightResetOptionalParams();
}

// Poked: drops the ready flag, shoves its door 8 units along x and does its actions.
void Switch::msg_poke(int who)
{
    flags &= 0xFFEFFFFF;
    Point3 p;
    p.z = p.y = 0.0f;
    p.x = 8.0f;
    worldMoveDoor(world, f4C, p, 0);
    objectDoMyActions(this, 1);
}

// Poked (when its contents flags say so): drops the ready flag and, if idle, starts its state 3 countdown of 0xB4 frames.
void Container::msg_poke(int who)
{
    if (f68 & 4) {
        flags &= 0xFFEFFFFF;
        if (f80 == 0) {
            f80 = 3;
            objectAddToRunList(this);
            f74 = 0xB4;
        }
    }
}

int sprintf(char *, const char *, ...);
extern char D_00470800[];     // "game_leverpull%d.anm"
extern char D_00485360[];     // "disable"
extern char D_00470590[];     // "OpenDoor"

// Poked: drops the ready flag, plays one of its two pull sounds and starts swinging.
void Lever::msg_poke(int who)
{
    char name[0x40];
    flags &= 0xFFEFFFFF;
    sprintf(name, D_00470800, (eRand() & 1) + 1);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, name), this, 1.0f);
    objectAddToRunList(this);
    active = 1;
}

// Names the poke "OpenDoor" unless the door is disabled.
int DoorSwing::msg_getPokeName(unsigned short *buf, int who)
{
    if (findTagInt(D_00485360, 0))
        return 0;
    ustrcpy(buf, textGetString(D_00470590));
    return 1;
}

extern char D_00485358[];     // "name"
extern char D_00470640[];     // "triggerName"
extern char D_00470650[];     // "door_floorswitch%d.anm"
void worldFindDoorBoundingBox(_worldHeader *w, int door, Point3 *lo, Point3 *hi);
void worldSetDoorHeight(_worldHeader *w, int door, float height);
int strcmp(const char *a, const char *b);

// Runs: is pressed while an object (one named like its "triggerName" tag, when it has one) stands on it. Pressed it sinks by a
// quarter a frame to one, released it rises back; the sound and the actions go out at each change of side.
#ifdef NONMATCHING
void FloorSwitch::msg_run()
{
    int pressed = 0;
    GameObject *found[0x40];
    Point3 lo;
    Point3 hi;
    worldFindDoorBoundingBox(world, f4C, &lo, &hi);
    hi.z += 6.0f;
    objectFindInBox(lo, hi, found, 0x40);
    char *want = findTagString(D_00470640, 0);
    GameObject **it = found;
    if (*it != 0) {
        do {
            if (!((*it)->flags & 1)) {
                if (want == 0) {
                    pressed = 1;
                    break;
                }
                if ((*it)->findTagString(D_00485358, 0) && strcmp((*it)->findTagString(D_00485358, 0), want) == 0) {
                    pressed = 1;
                    break;
                }
            }
            it++;
        } while (*it != 0);
    }
    int changed = 0;
    switch ((signed char)f50) {
    case 0:
        if (pressed) {
            changed = 1;
            objectAddToRunList(this);
            char name[0x40];
            sprintf(name, D_00470650, (eRand() & 1) + 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, name), this, 1.0f);
            f50 = 1;
        } else if (f54 > 0.0f) {
            f54 -= 0.25f;
            Point3 p;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = -f54;
            worldMoveDoor(world, f4C, p, 0);
            worldSetDoorHeight(world, f4C, (float)f4E - f54);
            if (f54 <= 0.0f)
                objectAddToMediumRunList(this);
        }
        break;
    case 1:
        if (!pressed) {
            f50 = 0;
            changed = 1;
        } else if (f54 < 1.0f) {
            f54 += 0.25f;
            Point3 p;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = -f54;
            worldMoveDoor(world, f4C, p, 0);
            worldSetDoorHeight(world, f4C, (float)f4E - f54);
            if (f54 >= 1.0f)
                objectAddToMediumRunList(this);
        }
        break;
    }
    if (changed) {
        int down = (signed char)f50 ^ 1;
        int on = findTagInt((char *)D_004853A0, 0) == 0 ? down == 0 : 1;
        objectDoMyActions(this, findTagInt((char *)D_004853A8, 0) == 0 ? on : 0);
    }
}
#endif

// Hurt: unless it is already breaking, a container that takes hits starts breaking (faster for a kind-0x800 hit), and one
// that only opens when hurt just opens.
void Container::msg_hurt(float damage, GameObject *from, int kind)
{
    if (f80 != 1) {
        if (f68 & 4) {
            objectAddToRunList(this);
            f80 = 1;
            f74 = 0;
            if (kind & 0x800)
                f74 = 7;
        } else if (f68 & 1) {
            objectAddToRunList(this);
            f80 = 1;
            f74 = 0;
        }
    }
}

extern const char D_004853E8[];     // "count"
extern char D_00470C10[];     // "OpenChest"
extern char D_00470C20[];     // "PickUpGold"
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g,
              float h);

// Triggered on (counts up) or off (counts down): when the count reaches the "count" tag (1 without one) it does its
// actions, as on unless "onOnly" forces on or "offOnly" forces off.
void Counter::msg_trigger(int on)
{
    int target = findTagString((char *)D_004853E8, 0) ? findTagInt((char *)D_004853E8, 0) : 1;
    int hit = 0;
    if (on) {
        int n = f4C + 1;
        f4C = n;
        if (n == target)
            hit = 1;
    } else {
        int old = f4C;
        f4C = old - 1;
        hit = old == target;
    }
    if (hit) {
        int v = findTagInt((char *)D_004853A0, 0) ? 1 : on;
        objectDoMyActions(this, findTagInt((char *)D_004853A8, 0) ? 0 : v);
    }
}

// Names the poke "OpenChest" while it is closed and "PickUpGold" (with the amount) once open and not empty.
int Chest::msg_getPokeName(unsigned short *buf, int who)
{
    unsigned short tmp[200];
    if (!f84) {
        ustrcpy(buf, textGetString(D_00470C10));
        return 1;
    }
    if (f4C > 0) {
        usprintf(tmp, textGetString(D_00470C20), f4C, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        ustrcpy(buf, tmp);
    }
    return 1;
}

Timer::Timer(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 3;
}

Counter::Counter(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 3;
}

extern const char D_00485400[];     // "radius"
extern const char D_00485408[];     // "radius2"
extern const char D_00470830[];     // "standable"

// An invisible blocker: its radius (24, or from the "radius" and "radius2" tags) and, if "standable", a floor of height 1;
// a zero radius makes it hit nothing.
Blocker::Blocker(Point3 pos, short heading, char **tags) : GameObject(pos, 0, tags)
{
    radius = 24.0f;
    this->heading = heading;
    if (findTagString((char *)D_00485400, 0))
        radius = findTagInt((char *)D_00485400, 0);
    if (findTagString((char *)D_00485408, 0))
        radius = findTagInt((char *)D_00485408, 0);
    if (findTagInt((char *)D_00470830, 0)) {
        flags |= 0x10;
        height = 1.0f;
    }
    if (radius == 0.0f)
        flags |= 0x205;
    flags |= 2;
}

void objectAddToSlowRunList(GameObject *o);

Teleporter::Teleporter(Point3 pos, short heading, char **tags) : Creature(pos, heading, 0, 10000.0f, tags)
{
    state = 0;
    flags |= 0xF;
    objectAddToSlowRunList(this);
}

extern GameObject::resourceMap wallEyeResourceMap[];
extern const float D_004816D8;      // 0.01
extern char D_00485410[];   // "pitch"
extern char D_00485418[];   // "scale"

CdEyeball::CdEyeball(Point3 pos, short heading, char **tags) : Creature(pos, heading, wallEyeResourceMap, 1.0f, tags)
{
    f3C2 = heading;
    turnSpeed = 1.0f;
    f3C0 = findTagInt(D_00485410, 0);
    speedScale = 1.0f;
    int scale = findTagInt(D_00485418, 0);
    if (scale)
        speedScale = scale * D_004816D8;
    flags |= 9;
    objectAddToSlowRunList(this);
}

int worldCheckForWater(_worldHeader *w, Point3 pos, float radius, float *height);

Container::Container(Point3 pos, short heading, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 0x10;
    this->heading = heading;
    f78 = -1;
    f74 = 0;
    f7C = worldCheckForWater(world, this->pos, 12.0f, 0);
}

extern char D_00485358[];   // "name"
int worldFindClosestDoor(_worldHeader *w, Point3 pos);
void objectAddToDeleteList(GameObject *o);

// Binds itself to the closest door of the map; a part with none deletes itself.
WorldPart::WorldPart(Point3 pos, resourceMap *res, char **tags) : GameObject(pos, res, tags)
{
    flags |= 0x100003;
    if (findTagString(D_00485358, 0))
        flags &= ~0x100000;
    f4C = worldFindClosestDoor(world, this->pos);
    worldSetDoorCollision(world, f4C, 1);
    f4E = worldGetDoorHeight(world, f4C);
    if (f4C < 0)
        objectAddToDeleteList(this);
}

// Switch::Switch is in switchctor.cpp (it has this constructor inlined).

class Trap : public GameObject {
public:
    char f4C[4];
    Trap(Point3 pos, short heading, char **tags);
#ifdef NONMATCHING
    void msg_run();
#endif
};

Trap::Trap(Point3 pos, short heading, char **tags) : GameObject(pos, 0, 0)
{
    radius = 24.0f;
    flags |= 0x400F;
    for (int i = 3; i >= 0; i--)
        f4C[i] = 0;
    objectAddToSlowRunList(this);
}

#ifdef NONMATCHING
// 76/99 aligned, 0x190 vs 0x198: the logic is retail's (Point3 constructors give its store order, a pointer for the clear
// loop its decrementing pointer); retail computes &inside[0] (s3) before the clear loop, here it is first used after it, and
// the flags test reloads list[i] into a1 instead of v1.
// Hurts each player in its box once per visit (f4C remembers, per player, who was in the box last frame).
void Trap::msg_run()
{
    GameObject *list[128];
    Point3 lo(pos.x - radius, pos.y - radius, pos.z - radius);
    Point3 hi(pos.x + radius, pos.y + radius, pos.z + radius);
    objectFindInBox(lo, hi, list, 128);
    char inside[4];
    char *clear = &inside[3];
    for (int i = 3; i >= 0; i--)
        *clear-- = 0;
    for (int i = 0; list[i]; i++) {
        GameObject *o = list[i];
        if ((o->flags & 0x48) == 0x40) {
            int who = ((Player *)o)->slot;
            inside[who] = 1;
            if (f4C[who] == 0)
                gameAttackResolver(o, this, 20.0f, 30.0f, 10000, 0, 0, 0, 0, false);
        }
    }
    for (int i = 0; i < 4; i++)
        f4C[i] = inside[i];
}
#endif

void soundStopSound(int id);

// A sound that plays from a point in the world; it stops it when it goes.
PointSourceSound::PointSourceSound(Point3 pos, AnimationHeader *anim, void *data, int a, int b, float c)
    : GameObject(pos, 0, 0)
{
    f4C = anim;
    flags |= 0x4003;
    f50 = data;
    f54 = a;
    f58 = b;
    f5C = c;
    f60 = -1;
    objectAddToSlowRunList(this);
}

PointSourceSound::~PointSourceSound()
{
    if (f60 != -1)
        soundStopSound(f60);
}

int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
int soundPlaySound(_vagHeader *vag, Point3 *at, float pitch, float volume, float pan);
void soundMakePersistant(int id);
void soundChangeSequenceVolume(int id, float volume);
void soundPan2D(int id, Point3 *at, float pan);

// Starts its sound when the player comes in range and stops it when they leave; while it plays, follows the volume.
void PointSourceSound::msg_run()
{
    int wasActive = f64;
    f64 = objectActiveProcessing(this, f64, f58);
    if (wasActive == 0) {
        if (f64) {
            if (f60 != -1)
                soundStopSound(f60);
            if (f4C)
                f60 = soundPlaySequence(f4C, pos, f5C);
            if (f50)
                f60 = soundPlaySound((_vagHeader *)f50, 0, 1.0f, f5C, 0.0f);
            soundMakePersistant(f60);
        }
    }
    if (wasActive != 0) {
        if (f64 == 0) {
            if (f60 != -1)
                soundStopSound(f60);
        }
    }
    if (f60 != -1) {
        if (f4C)
            soundChangeSequenceVolume(f60, f5C);
        if (f50)
            soundPan2D(f60, &pos, 1.3f);
    }
}

extern char D_004853F8[];       // "testLoc"
void objectAddString(char *name, GameObject *obj);

// A marker numbered in creation order and named "testLoc".
TestLocation::TestLocation(Point3 pos, short heading, char **tags) : GameObject(pos, 0, tags)
{
    static int locationNumber = 0;
    flags |= 3;
    index = locationNumber++;
    objectAddString(D_004853F8, this);
}

extern Point3 shite;

#ifdef NONMATCHING
// 26/31 aligned, same size 0x7c: only the two float registers are swapped (retail keeps the first float argument in $f21
// and the second in $f20, here the other way round); the store order does not change that.
VehicleBodySphere::VehicleBodySphere(Vehicle *vehicle, float f, float r) : GameObject(shite, 0, 0)
{
    radius = r;
    flags |= 0x4002;
    f4C = vehicle;
    f50 = f;
}
#endif

extern GameObject::resourceMap leverResourceMap[];

Lever::Lever(Point3 pos, int heading, char **tags) : GameObject(pos, leverResourceMap, tags)
{
    this->heading = heading;
    flags |= 0x100001;
    dir = 1;
}

PokeReflector::PokeReflector(Point3 pos, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 0x100003;
}

Weather::Weather(int kind) : GameObject(Point3(0.0f, 0.0f, 0.0f), 0, 0)
{
    f4C = kind;
}

// The first trigger starts the platform off, with a random shake time of 0x10 to 0x17 frames.
void FallPlatform::msg_trigger(int id)
{
    if (f50 == 0) {
        objectAddToRunList(this);
        int r = eRand() & 7;
        f50 = (GameObject *)1;
        f6C = r + 0x10;
    }
}

// Draws the chest's model and texture with a shadow, animated while its animation state has an animation.
void Chest::msg_draw()
{
    Matrix34 mat;
    _modelHeader *model = (_modelHeader *)resources[1].anim;
    _texture *tex = (_texture *)resources[2].anim;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    AnimationState *a = anim.count ? &anim : 0;
    _drawRecord *rec = modelDrawShadow(model, 1, &mat, a, 0);
    modelDraw(model, tex, 1, pos, &mat, a, f54, rec, 0);
}

#ifdef NONMATCHING
extern char D_00470BF0[];
extern const float D_004815E8;
extern const float D_004815EC;
extern const float D_004815F0;
extern const float D_004815F4;
extern ParticleDef fuseParticle asm("fuseParticle_007D7720");
extern ParticleDef smokeParticle asm("smokeParticle_007D7770");
void makeExplosion(Point3 at, float size);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale);
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage,
                        int flags);

// NONMATCHING: 139/307 aligned, size 0x460 vs 0x4cc retail. Retail reaches the random vector's x through a register holding &v
// (y and z straight off the stack), keeps `&pos` in s2, and its scaling/abs code is ordered differently; the source form
// behind that is unknown. While the chest burns (f58) it smokes at its fuse attachment point and,
// 90 frames after f50, blows up: sound, explosion, radial damage, scorch mark and a light, then deletes itself.
void Chest::msg_run()
{
    animAdvanceAnimation(&anim, &pos, 0, 0);
    if (f58) {
        Point3 at;
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading, 0, 0, &at, 0, 1.0f);
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        if (v.z < 0.0f)
            v.z = -v.z;
        v.x *= 5.0f;
        v.y *= 5.0f;
        v.z = v.z * 5.0f * 5.0f;
        P_AddParticle(&fuseParticle, &at, &v, 0.0f);
        do {
            v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        if (v.z < 0.0f)
            v.z = -v.z;
        v.x *= D_004815E8;
        v.y *= D_004815E8;
        v.z = v.z * D_004815E8 * D_004815EC;
        P_AddParticle(&smokeParticle, &at, &v, 0.0f);
        if ((float)(frameNm - f50) > 90.0f) {
            Point3 p;
            p.x = pos.x;
            p.y = pos.y;
            p.z = pos.z + D_004815F0;
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470BF0), this, 1.0f);
            makeExplosion(p, 2.0f);
            objectRadialDamage(this, pos, 4, 0.0f, 0.0f, 0x40800, 0, 0);
            Point3 q;
            q.x = pos.x;
            q.y = pos.y;
            q.z = pos.z + 1.0f;
            floorAdd(q, eRand(), 48.0f, 9, 0);
            void *mem = blockAlloc(sizeof(LightEffect));
            if (mem)
                new (mem) LightEffect(pos, 128.0f, 100.0f, 78.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 168.0f, 60.0f, 1.0f, D_004815F4);
            delete this;
        }
    } else if (anim.status & 0x80) {
        f84 = 2;
        objectDoMyActions(this, 1);
        objectRemoveFromRunList(this);
    }
}
#endif

#ifdef NONMATCHING
extern const float D_0048162C;
extern const float D_00481630;
extern const float D_00481634;
extern int blockButton[];
struct PadState {
    int pad00[2];
    int buttons;                     // 0x08
    int pad0C[0x58 / 4 - 3];
};
extern PadState pad[];
extern ParticleDef oniRedParticle;
extern ParticleDef oniBlueParticle;
int playerGetSkillRank(int who, int skill);

// NONMATCHING: 291/319 aligned, size 0x4f4 vs 0x50c (retail fills the clamp's delay slot with the D_00481634 load and has a different prologue order of $f20/$f21). Homes on the nearest player with Life Tap (skill 0x3B), or wanders to a
// random point near itself; a blocking player with life left becomes the target and the ball speeds up with distance.
void OniBall::msg_run()
{
    int best = -1;
    float bestDist = D_0048162C;
    for (int i = 0; i < nmPlayersAlive; i++) {
        int s = playersAlive[i];
        if (playerGetSkillRank(s, 0x3B) > 0) {
            GameObject *c = player[s].creature;
            float d = sqrtf(distSq(&c->pos, &pos));
            if (d < bestDist) {
                best = s;
                bestDist = d;
            }
        }
    }
    int homing = 0;
    if ((int)eRand() % 0x10000 < 0x1428) {
        f68.x = pos.x - 500.0f + (float)(int)(eRand() % 1000);
        f68.y = pos.y - 500.0f + (float)(int)(eRand() % 1000);
        f68.z = pos.z - (float)(int)(eRand() % 500) + 500.0f;
    }
    if (best != -1) {
        if (player[best].hp > 0.0f && (pad[best].buttons & blockButton[best])) {
            GameObject *c = player[best].creature;
            homing = 1;
            f68.x = c->pos.x;
            f68.y = c->pos.y;
            f68.z = c->pos.z + 36.0f;
        }
    }
    int turn = 0x666;
    int speed = 200;
    if (homing) {
        float t = dist2D(&f68, &pos) * D_00481630;
        if (t > 1.0f)
            t = 1.0f;
        else if (t < D_00481634)
            t = D_00481634;
        speed = (int)(t * (float)speed);
    }
    if (!homing)
        turn /= 5;
    short d = (short)(iatan2(f68.y - pos.y, f68.x - pos.x) - heading);
    int a = d < 0 ? -d : d;
    if (a >= turn) {
        if (d <= 0)
            heading = heading - turn;
        else
            heading = heading + turn;
    } else {
        heading = heading + d;
    }
    f5C.x = icos(heading) * (float)speed;
    f5C.y = isin(heading) * (float)speed;
    short t = (short)f5C.y;
    if ((unsigned short)(t + 9) < 0x13)
        f5C.z = 0.0f;
    else
        f5C.z = t > 0 ? 200.0f : -200.0f;
    if (!homing)
        f5C = Point3(icos(heading) * 60.0f, isin(heading) * 60.0f, 50.0f);
    Point3 zero(0.0f, 0.0f, 0.0f);
    if (f74 == 0)
        P_AddParticle(&oniRedParticle, &pos, &zero, 0.0f);
    else
        P_AddParticle(&oniBlueParticle, &pos, &zero, 0.0f);
    move(f5C);
    if (frameNm >= f54)
        delete this;
}
#endif

extern ParticleDef trailParticle asm("trailParticle_007D7540");
extern ParticleDef fireSmokeParticle, fireSmoke, fireHitParticle;
extern const float D_004815B0, D_004815B4, D_004815B8;
int move__10ProjectileG6Point3(Projectile *, Point3);
void lightUpdatePosition(Light *l);

inline void sparkSample(GameObject *o, Point3 *v)
{
    do {
        v->x = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        v->y = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
        v->z = 2.0f * ((float)(int)o->eRand() * (1.0f / 65536.0f)) - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

// NONMATCHING: 137/429 aligned, size 0x5bc vs 0x6b4 (retail resamples the five fire-smoke vectors twice, the first sample and its
// scaling being dead, like IceBall's peeled loop; the source form is unknown). Flies along f58 until the end frame (f54; 0 once it has hit something): three trail
// particles, five fire smoke, now and then a spark trail behind it, and its light follows. At the end it bursts into 50 fire
// particles and, with damage (fB0), an explosion and a radial hit credited to the caster, then deletes itself.
#ifdef NONMATCHING
void Sparks::msg_run()
{
    float s = D_004815B0;
    if (frameNm < f54) {
        if (move(f58) == 1)
            f54 = 0;
        soundPan2D(fA4, &pos, 1.0f);
        Point3 v;
        for (int i = 0; i < 3; i++) {
            sparkSample(this, &v);
            v.x *= s;
            v.y *= s;
            v.z *= s;
            P_AddParticle(&trailParticle, &pos, &v, 0.0f);
        }
        for (int i = 0; i < 5; i++) {
            sparkSample(this, &v);
            v.x *= s;
            v.y *= s;
            v.z *= s;
            P_AddParticle(&fireSmokeParticle, &pos, &v, 0.0f);
        }
        if (eRand() & 1) {
            Point3 vel(f58.x * D_004815B4, f58.y * D_004815B4, f58.z * D_004815B4);
            Point3 back(vel.x * 5.0f, vel.y * 5.0f, vel.z * 5.0f);
            Point3 at(pos.x - back.x, pos.y - back.y, pos.z - back.z);
            sparkSample(this, &v);
            v.x *= 10.0f;
            v.y *= 10.0f;
            v.z *= 10.0f;
            P_AddParticle(&fireSmoke, &at, &v, 0.0f);
        }
        light.x = pos.x;
        light.y = pos.y;
        light.z = pos.z;
        lightUpdatePosition(&light);
        return;
    }
    float h = D_004815B8;
    Point3 v;
    for (int i = 0; i < 50; i++) {
        sparkSample(this, &v);
        v.x *= h;
        v.y *= h;
        v.z *= h;
        P_AddParticle(&fireHitParticle, &pos, &v, 0.0f);
    }
    if (fB0 > 0) {
        GameObject *src = this;
        if (f4C.first)
            src = (GameObject *)f4C.first->object;
        makeExplosion(pos, 2.0f);
        objectRadialDamage(src, pos, fB0, 40.0f, (float)fB4, 0x40820, fB0, 0);
    }
    if (this)
        delete this;
}
#endif

extern ParticleDef unholyAuraParticle;
extern const float D_00481638, D_0048163C, D_00481640, D_00481644, D_00481648, D_0048164C, D_00481650;
extern _texture *haloTexture6;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);

// NONMATCHING: 177/399 aligned, size 0x634 vs 0x63c (retail spills the owner and &owner->pos to the stack, 0x130 frame vs our
// 0x120, so every register after that differs; the structure and constants follow the asm). While its owner (f98, a creature) lives the aura swirls: an unholy particle ring that
// closes in as the end frame (f4C) nears, then rings of halo sprites that spin with the frame; when the owner is gone (f54 == 1)
// it fades out (f58 is the fade) and deletes itself.
#ifdef NONMATCHING
void UnholyAura::msg_run()
{
    if (!f98.first)
        return;
    GameObject *owner = (GameObject *)f98.first->object;
    if (*(int *)((char *)owner + 0x3B0) == 0)
        f54 = 1;
    float k = D_00481638;
    if (f54 == 1)
        f58 = f58 - D_0048163C;
    if ((float)(frameNm - f4C) < 30.0f) {
        int base = (int)((float)(f4C - frameNm) * k);
        for (int a = base - 0x4000; a < base + 0xC000; a += 0x2000) {
            float r = (float)(f4C - frameNm) * D_00481640;
            Point3 zero(0.0f, 0.0f, 0.0f);
            Point3 d(r * icos(a), r * isin(a), 0.0f);
            Point3 v(pos.x + d.x, pos.y + d.y, pos.z);
            P_AddParticle(&unholyAuraParticle, &v, &zero, 0.0f);
            int i = 2;
            do {
                i--;
                Point3 j((float)eRand() * 0.000015258789f, (float)eRand() * 0.000015258789f, 0.0f);
                v.x += j.x;
                v.y += j.y;
                v.z += j.z;
                P_AddParticle(&unholyAuraParticle, &v, &zero, 0.0f);
            } while (i >= 0);
        }
    }
    if ((float)(frameNm - f4C) < 60.0f)
        f58 = f58 + D_00481644;
    Point3 *at = &owner->pos;
    for (int fp = 0; fp >= -0x1D; fp--) {
        float fl = (float)fp;
        int n = frameNm - f4C;
        if (n >= 0x41)
            n = 0x40;
        int base = (int)(fl * k);
        int alpha = (int)(f58 - 64.0f + (float)n - (float)(fp * 4) + -128.0f - fl * isin(frameNm << 9));
        if (alpha < 0)
            alpha = 0;
        for (int a = base - 0x4000; a < base + 0xC000; a += 0x2000) {
            Point3 d(fl * icos(a), fl * isin(a), 0.0f);
            P_FaceSprite(Point3(at->x + d.x, at->y + d.y, at->z), 6.0f, D_00481648, -(fp * 2), 0x19, -(fp * 2), alpha,
                         haloTexture6, 0, 2);
        }
    }
    int a = -0x4000;
    do {
        int n = frameNm - f4C;
        if (n >= 0x61)
            n = 0x60;
        int alpha = (int)(f58 - 96.0f + (float)n - isin(frameNm << 9) * -30.0f);
        if (alpha < 0)
            alpha = 0;
        Point3 d(icos(a) * -30.0f, isin(a) * -30.0f, 0.0f);
        a += 0x1D1;
        P_FaceSprite(Point3(at->x + d.x, at->y + d.y, at->z), 6.0f, D_0048164C, 0x40, 0x19, 0x40, alpha, haloTexture6, 0, 2);
    } while (a < 0xC000);
    a = -0x4000;
    do {
        int alpha = (int)(f58 - isin(frameNm << 9) * -15.0f + -64.0f);
        if (alpha < 0)
            alpha = 0;
        Point3 d(icos(a) * -15.0f, isin(a) * -15.0f, 0.0f);
        a += 0x438;
        P_FaceSprite(Point3(at->x + d.x, at->y + d.y, at->z), 6.0f, D_00481650, 0x40, 0x19, 0x40, alpha, haloTexture6, 0, 2);
    } while (a < 0xC000);
    if (f58 <= 0.0f && f54 == 1 && this)
        delete this;
}
#endif

// Loads what msg_save wrote and looks the model and texture up in the lump.
int Container::msg_load(char *buf)
{
    char *start = buf;
    f4C = (char *)objectSaveGetFromStringPool(*(int *)((buf += 4) - 4));
    f50 = (char *)objectSaveGetFromStringPool(*(int *)((buf += 4) - 4));
    f54 = (char *)objectSaveGetFromStringPool(*(int *)((buf += 4) - 4));
    f58 = (char *)objectSaveGetFromStringPool(*(int *)((buf += 4) - 4));
    f5C = (char *)objectSaveGetFromStringPool(*(int *)((buf += 4) - 4));
    radius = *(short *)((buf += 2) - 2);
    height = *(short *)((buf += 2) - 2);
    f68 = *(int *)((buf += 4) - 4);
    f60 = lumpFindResource(f4C, f50);
    f64 = lumpFindResource(f4C, f54);
    if (f68 & 4)
        flags |= 0x100000;
    return buf - start;
}

// Started by a trigger: runs for the "time" tag's seconds, then does the actions of the id.
void Timer::msg_trigger(int id)
{
    objectAddToRunList(this);
    int t = findTagInt((char *)D_004853E0, 0);
    f50 = id;
    f4C = t * 60;
}

void Timer::msg_run()
{
    if (--f4C <= 0) {
        objectDoMyActions(this, f50);
        objectRemoveFromRunList(this);
    }
}

extern char netNetworkMode;

// A creature walking into it pushes it along, unless that creature's own push is already moving it faster.
void Container::msg_collision(GameObject *other)
{
    struct CreatureView {
        char pad00[0x471];
        unsigned char f471;
        char pad472[0x4AC - 0x472];
        float f4AC;
        float f4B0;
    };
    CreatureView *c = (CreatureView *)other;
    if (netNetworkMode == 0 && (other->flags & 0x40) && !(f68 & 8) && c->f471 == 0) {
        Point3 d(c->f4AC, c->f4B0, 0.0f);
        float r = 1.0f / sqrtf(d.x * d.x + d.y * d.y);
        d.x *= r;
        d.y *= r;
        if (f6C.x * d.x + f6C.y * d.y < 52.0f) {
            f6C.x += c->f4AC * 0.52f;
            f6C.y += c->f4B0 * 0.52f;
        }
        objectAddToRunList(this);
    }
}

void objectUpdateInGrid(GameObject *o);

// Burns for `seconds`; the owner it is linked to decides whether it also hits what stands on it.
FireTrail::FireTrail(Point3 pos, Point3 dir, int kind, GameObject *owner, float seconds) : GameObject(pos, 0, 0)
{
    flags |= 0x421A;
    ListHead *list = &f60;
    list->first = 0;
    if (owner)
        listOnewayLink(list, (ListHead *)owner, owner);
    radius = 12.0f;
    height = 12.0f;
    if (list->first && (((GameObject *)list->first->object)->flags & 0x40)) {
        flags |= 0x800;
        objectUpdateInGrid(this);
        radius = 28.0f;
    }
    f4C = dir;
    f5C = kind;
    f58 = frameNm + (int)(seconds * 60.0f);
    objectAddToRunList(this);
}

// Lasts `seconds`, and flags the creature its owner is hurting (the first one on its list).
UnholyAura::UnholyAura(Point3 pos, GameObject *owner, float seconds, _vagHeader *sound) : GameObject(pos, 0, 0)
{
    struct Target {
        char pad00[0x3B0];
        int f3B0;
    };
    ListHead *list = &f98;
    Light *l = &light;
    l->mode = 0;
    l->castsFloorLight = 0;
    list->first = 0;
    flags |= 0x4001;
    if (owner)
        listOnewayLink(list, (ListHead *)owner, owner);
    objectAddToRunList(this);
    f4C = frameNm;
    f54 = -1;
    f58 = 0;
    seconds *= 60.0f;
    f50 = (int)(frameNm + seconds);
    if (list->first)
        ((Target *)list->first->object)->f3B0 = 1;
}

extern GameObject::resourceMap crystalResourceMap[];
extern char D_004853B8[];       // "crystal"

// NONMATCHING (38/105 aligned): retail divides 1.0 by 0.0 at run time (we fold it to a constant load), copies the position
// through a second Point3 temporary, and orders the light stores differently.
#ifdef NONMATCHING
// A crystal that saves the game when poked: a white-blue light that stays off until it is activated.
Savepoint::Savepoint(Point3 pos, short h, char **tags) : GameObject(pos, crystalResourceMap, tags)
{
    light.castsFloorLight = 0;
    *(Point3 *)&light.x = pos;
    light.worldDirW = 0.0f;
    light.worldDirZ = 1.0f / 0.0f;
    light.radius = 0.0f;
    light.worldRadius = 0.0f;
    light.intensity = 1.0f / 0.0f;
    light.worldCol[2] = 300;
    light.worldCol[3] = -16;
    light.colB = 300;
    light.f10 = -16;
    light.worldCol[1] = 140;
    light.colR = 140;
    light.colG = 140;
    light.worldCol[0] = 140;
    light.mode = 0;
    lightAdd(&light);
    c28 = 0x24;
    flags |= 0x100008;
    f84 = 0;
    fC5 = 0;
    fC6 = 0;
    lightDeactivate(&light);
    map::addIcon(&pos, 0, D_004853B8, 0, 0, 0, 0, 0);
    animInitState(&anim);
    f78 = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    heading = h;
    objectAddToRunList(this);
    fC4 = 1;
}
#endif

void matRot(Matrix34 *a, int axis, short angle);
void matTrans(Matrix34 *a, float x, float y, float z);

// NONMATCHING: every instruction matches except the stack layout (our frame is 0x10 smaller: retail keeps a separate
// slot for the pos - off temporary besides the Point3 argument copies).
#ifdef NONMATCHING
void WeaponRack::msg_draw()
{
    item::description *d = &f50;
    _modelHeader *model = (_modelHeader *)item::globalItem[item::getProxyMeshId(d)].resource0;
    _texture *tex = (_texture *)item::globalItem[item::getProxyMeshId(d)].resource1;
    Matrix34 mat;
    Point3 off(0.0f, 0.0f, 14.0f);
    matMakeTransYaw(&mat, pos - off, heading + 0xBB8);
    item::setupHalo(d, 5.0f);
    if ((unsigned char)d->entry->weaponKind < 2) {
        matTrans(&mat, 0.0f, 0.0f, 28.0f);
        matRot(&mat, 0, -0x4000);
    } else {
        matRot(&mat, 0, 0x4000);
    }
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
}
#endif

extern char D_004853D0[];   // "random"
extern char D_004853D8[];   // "arrows"

// NONMATCHING: 104/109 aligned; the inlined item::description constructor's first loop keeps the -1 in $a0 and the counter
// in $v1 in retail (ours the other way round).
#ifdef NONMATCHING
WeaponRack::WeaponRack(Point3 pos, int h, char **tags) : GameObject(pos, 0, tags)
{
    heading = h;
    c28 = 40;
    flags |= 0x100001;
    float value = gameItemTreasureRamp();
    value *= (int)eRand() * 0.0000152587890625f * 0.1f + 0.95f;
    value *= (worldDifficulty * 0.2f + 0.8f) * 200.0f;
    if (findTagString(D_004853D0, 0))
        value *= findTagFloat(D_004853D0, 0);
    if (!item::createRandom(&f50, (int)value, 0, -1, 1)) {
        item::create(D_004853D8, &f50, -1, 0);
        f50.quantity = 40;
    }
}
#endif

extern char D_00470908[];   // "spel_cas_otiluk.anm"

// NONMATCHING (80/99 aligned): same instructions, but our register choice for the Point3 temporary and the 100/-32/255
// light constants differs, which reorders the light stores.
#ifdef NONMATCHING
// A glowing ball of ice: a blue light that follows it, and the casting sound.
IceBall::IceBall(Point3 pos, Point3 dir, Creature *owner, _vagHeader *v1, _vagHeader *v2, int n) : Projectile(pos, owner, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 at = pos;
    *(Point3 *)&l->x = at;    l->worldCol[1] = 100;
    l->worldCol[3] = -32;
    l->colG = 100;
    l->f10 = -32;
    l->worldRadius = 120.0f;
    l->worldDirZ = 0.0000694444388f;
    l->worldCol[2] = 255;
    l->radius = 120.0f;
    l->intensity = 0.0000694444388f;
    l->colB = 255;
    l->worldDirW = 0.0f;
    l->colR = 0;
    l->worldCol[0] = 0;
    l->mode = 0;
    lightAdd(l);
    f58 = dir;
    fA8 = n;
    f54 = frameNm + 600;
    flags |= 1;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470908), this, 1.0f);
    fA0 = v2;
}
#endif

#ifdef NONMATCHING
extern char D_00470920[];   // "hit_iceball%d.anm"
extern const float D_004815C0;
extern ParticleDef iceBallParticle1;
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage,
                        int flags);

// NONMATCHING: 148/290 aligned, size 0x3a8 vs 0x488. Retail keeps `speed` in $f24 for the whole function, emits the
// radial-damage call sites in the opposite order (pos copied from s3 first) and has the particle loop's sampling code
// twice (peeled first iteration); the source form of that duplication is unknown.
// Flies on f58 a frame at a time, trailing three frost particles. When it lands or hits something it bursts: an effect,
// a light, the hit sound, and radial damage around it (credited to its owner); it deletes itself at f54.
void IceBall::msg_run()
{
    float speed = D_004815C0;
    int r = move(f58);
    if (r) {
        addEffect(10, pos);
        f54 = 0;
        void *mem = blockAlloc(sizeof(LightEffect));
        if (mem)
            new (mem) LightEffect(pos, 200.0f, 200.0f, 255.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 180.0f, 120.0f, 1.0f, 1.0f);
        char name[32];
        sprintf(name, D_00470920, (eRand() & 3) + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, name), this, 1.0f);
        GameObject *owner = 0;
        if (f4C.first)
            owner = (GameObject *)f4C.first->object;
        if (owner && (owner->flags & 0x40))
            objectRadialDamage(this, pos, fA8, 40.0f, 80.0f, 0x40500, 0x40, 0);
        else
            objectRadialDamage(this, pos, fA8, 40.0f, 80.0f, 0x40500, 0x40, 0);
    }
    soundPan2D(fA4, &pos, 1.0f);
    int i = 0;
    Point3 v;
    do {
        do {
            v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        v.x *= speed;
        v.y *= speed;
        v.z *= speed;
        P_AddParticle(&iceBallParticle1, &pos, &v, 0.0f);
    } while (++i < 3);
    *(Point3 *)&light.x = pos;
    lightUpdatePosition(&light);
    if (frameNm >= f54)
        delete this;
}
#endif

// A container made from code, with its own lump and resource names; bit 4 of `contents` makes it ready to be poked.
Container::Container(Point3 pos, short h, char *lump, char *name0, char *name1, char *name2, char *name3, int rad, int ht,
                     int contents, char **tags) : GameObject(pos, 0, tags)
{
    flags |= 0x10;
    f78 = -1;
    f68 = contents;
    heading = h;
    f54 = name1;
    f58 = name2;
    f5C = name3;
    f4C = lump;
    f50 = name0;
    f74 = 0;
    f60 = lumpFindResource(lump, name0);
    f64 = lumpFindResource(f4C, f54);
    radius = rad;
    height = ht;
    if (f68 & 4)
        flags |= 0x100000;
    f7C = worldCheckForWater(world, this->pos, 12.0f, 0);
}

extern char D_004708D0[];   // "spel_ew_shockfire.anm"

#ifdef NONMATCHING
// match.py: 108/108 identical, but listing it in decompiled.txt breaks the full-image check (the loader image
// comes out 3880 bytes short before atanhi); the cause is not found yet, so it stays unlisted.
// A burst of sparks with an orange light, thrown by a spell.
Sparks::Sparks(Point3 pos, Point3 dir, Creature *owner, _vagHeader *v1, _vagHeader *v2, int a, int b, int c, int d)
    : Projectile(pos, owner, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 at = pos;
    *(Point3 *)&l->x = at;
    l->radius = 120.0f;
    l->intensity = 0.0000694444388f;
    l->colR = 318;
    l->colG = 193;
    l->f10 = -32;
    l->worldRadius = 120.0f;
    l->worldDirZ = 0.0000694444388f;
    l->worldCol[0] = 318;
    l->worldCol[1] = 193;
    l->worldCol[3] = -32;
    l->worldDirW = 0.0f;
    l->colB = 0;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    f58 = dir;
    f54 = frameNm + 600;
    fB0 = c;
    fB4 = d;
    fA8 = b;
    fAC = a;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004708D0), this, 1.0f);
    fA0 = v2;
}
#endif

short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
void P_ExtendTrail(int id, Point3 p);

#ifdef NONMATCHING
// match.py: aligned 120/135 (size 0x21c vs 0x210). Retail keeps 0.0f in $f20 (mtc1 zero,$f20 before the base ctor call)
// for the worldDirW and radius stores; ours stores `zero` directly, so the schedule differs.
LostSoul::LostSoul(Point3 pos, Point3 dir, int h, _vagHeader *v, int a, int b)
    : Projectile(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 at = pos;
    *(Point3 *)&l->x = at;
    l->radius = 120.0f;
    l->intensity = 0.0000694444388f;
    l->colR = 172;
    l->colG = 252;
    l->colB = 500;
    l->f10 = -32;
    l->worldRadius = 120.0f;
    l->worldDirZ = 0.0000694444388f;
    l->worldCol[0] = 172;
    l->worldCol[1] = 252;
    l->worldCol[2] = 500;
    l->worldCol[3] = -32;
    l->worldDirW = radius = 0.0f;
    l->mode = 0;
    lightAdd(l);
    heading = h;
    f58 = dir;
    fA8 = b;
    fA4 = a;
    flags |= 0x4001;
    if (a == 1)
        f54 = frameNm + 60;
    else
        f54 = frameNm + 600;
    objectAddToRunList(this);
    fAC = P_StartTrail(4, 750, 0.322f, 4, 107, 100, 234, 171);
    P_ExtendTrail(fAC, this->pos);
    if (fA4 == 1 && fA8 == 0)
        lightDeactivate(l);
}
#endif

extern const float D_00481628;

#ifdef NONMATCHING
// match.py: 100/111 identical, aligned 103/111. Left: the slti/li schedule of the `% 0x10000` and the $f0/$f1
// numbering of the maxHitPoints * D_00481628 product (retail loads the constant into $f0, the hp into $f1).
OniBall::OniBall(Point3 pos, int, GameObject *owner, _vagHeader *) : Projectile(pos, 0, 0)
{
    Light *l = &light;
    l->mode = 0;
    l->castsFloorLight = 0;
    radius = 0.0f;
    heading = eRand();
    flags |= 0x4000;
    f54 = frameNm + 600;
    if ((int)eRand() % 0x10000 < 0x7333) {
        f74 = 0;
        ((Creature *)owner)->timers[8] = 30;
    } else {
        f74 = 1;
        ((Creature *)owner)->timers[10] = 30;
    }
    ((Creature *)owner)->f0FC = frameNm;
    f58 = (int)(D_00481628 * ((Creature *)owner)->maxHitPoints);
    objectAddToRunList(this);
    this->pos.z += 36.0f;
    f68.x = this->pos.x - 50.0f + (float)(int)(eRand() % 100);
    f68.y = this->pos.y - 50.0f + (float)(int)(eRand() % 100);
    f68.z = this->pos.z + (float)(int)(eRand() % 2000) + 36.0f;
}
#endif

extern char D_004708E8[];   // sound lump of the sparks' hit

#ifdef NONMATCHING
// Draft, not yet compared: the description's attribute loops are the usual unreproduced shape (see DummyDamager::msg_collision).
// A spell's sparks hit an enemy of the caster once: a flash of light, a sound and an attack worth 0 with attribute 0x1F
// carrying the spell's two values.
void Sparks::msg_collision(GameObject *other)
{
    GameObject *owner = 0;
    if (f4C.first)
        owner = (GameObject *)f4C.first->object;
    if (f54 && owner) {
        if (((Creature *)owner)->isEnemy(other)) {
            void *mem = blockAlloc(sizeof(LightEffect));
            if (mem)
                new (mem) LightEffect(pos, 255.0f, 200.0f, 100.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 180.0f, 120.0f, 1.0f, 1.0f);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_004708E8), this, 1.0f);
            item::description desc;
            int va = fAC;
            int vb = fA8;
            for (int n = 0; n < 4; n++) {
                if (desc.attributes[n].type == -1 || desc.attributes[n].type == 0x1F) {
                    desc.attributes[n].type = 0x1F;
                    desc.attributes[n].value = 100;
                    desc.attributes[n].v1 = va;
                    desc.attributes[n].v2 = vb;
                    break;
                }
            }
            gameAttackResolver(other, owner, 0.0f, 0.0f, 10000000, 0, 0, 0xC060, &desc, false);
            f54 = 0;
        }
    }
}
#endif

#ifdef NONMATCHING
// Draft. Chains the platforms: the neighbours (box of 156 x 156 x 60) that are FallPlatforms not yet visited this frame and
// not triggered are picked at random until one of them finds a path; a platform with f68 set ends the chain.
int FallPlatform::findPath(int depth)
{
    f6A = depth;
    f60 = frameNm;
    if ((signed char)f68) {
        f64 = frameNm;
        return 1;
    }
    GameObject *list[16];
    Point3 lo, hi;
    lo.x = pos.x - 156.0f;
    lo.y = pos.y - 156.0f;
    lo.z = pos.z - 60.0f;
    hi.x = pos.x + 156.0f;
    hi.y = pos.y + 156.0f;
    hi.z = pos.z + 60.0f;
    objectFindInBox(lo, hi, list, 16);
    for (;;) {
        int n = 0;
        if (list[0]) {
            GameObject **p = list;
            GameObject **q = list;
            do {
                GameObject *o = *p;
                if (o != this) {
                    if (typeid(*o) == typeid(FallPlatform) && ((FallPlatform *)o)->f60 != frameNm &&
                        ((FallPlatform *)o)->f50 == 0) {
                        n++;
                        *q = *p;
                        q++;
                    }
                }
                p++;
            } while (*p);
        }
        int r = 0;
        if (n) {
            r = ((FallPlatform *)list[eRand() % n])->findPath(f6A + 1);
            if (r == 0)
                continue;
            f64 = frameNm;
        }
        return r;
    }
}
#endif

extern char D_00470670[];   // "door_fallplatform%d.anm"
extern const float D_00481570, D_00481574, D_00481578;
void worldSetDoorFlash(_worldHeader *w, int door, int on);

// NONMATCHING: 254/364 aligned, size 0x598 vs 0x5b0 (states 2-4 are close; state 0's typeid loops differ: retail keeps the list base in s5 and
// calls the virtual through the neighbour in a different register). A door platform's state (f50): 0 waits until something stands on it (then starts the
// chain of neighbours via findPath and tells the ones off the path to trigger), 1 shakes (the door flashes on some
// frames) and plays a sound, 2 falls with an increasing speed, 3 waits 4 frames, 4 rises back in 60 frames on a hermite curve.
#ifdef NONMATCHING
void FallPlatform::msg_run()
{
    switch ((int)f50) {
    case 0: {
        GameObject *found[0x40];
        Point3 lo, hi;
        worldFindDoorBoundingBox(world, f4C, &lo, &hi);
        lo.z -= 12.0f;
        hi.z += 6.0f;
        objectFindInBox(lo, hi, found, 0x40);
        int on = 0;
        for (int i = 0; found[i]; i++) {
            if (found[i]->flags & 1)
                continue;
            on = 1;
            break;
        }
        if (!on)
            break;
        if ((signed char)f69) {
            findPath(0);
            static GameObject *list[0x20];
            Point3 a, b;
            a.x = pos.x - 156.0f;
            a.y = pos.y - 156.0f;
            a.z = pos.z - 60.0f;
            b.x = pos.x + 156.0f;
            b.y = pos.y + 156.0f;
            b.z = pos.z + 60.0f;
            objectFindInBox(a, b, list, 0x20);
            int best = 0;
            for (GameObject **p = list; *p; p++) {
                if (*p != this && typeid(**p) == typeid(FallPlatform) && ((FallPlatform *)*p)->f64 == frameNm &&
                    best < ((FallPlatform *)*p)->f6A)
                    best = ((FallPlatform *)*p)->f6A;
            }
            for (GameObject **p = list; *p; p++) {
                if (*p != this && typeid(**p) == typeid(FallPlatform) &&
                    (((FallPlatform *)*p)->f64 != frameNm || ((FallPlatform *)*p)->f6A < best))
                    (*p)->msg_trigger(1);
            }
        }
        objectAddToRunList(this);
        f50 = (GameObject *)1;
        break;
    }
    case 1: {
        int n = f54;
        f54 = n + 1;
        if ((unsigned)(n - 3) < 3)
            worldSetDoorFlash(world, f4C, 1);
        if ((unsigned)(f54 - 15) < 3)
            worldSetDoorFlash(world, f4C, 1);
        if (((signed char)f69 ? 0x31 : 0x22) - f6C < f54) {
            f54 = 0;
            f50 = (GameObject *)2;
            char name[0x40];
            sprintf(name, D_00470670, eRand() % 3 + 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, name), this, 1.0f);
        }
        break;
    }
    case 2: {
        f58 += D_00481570;
        f5C += f58 * D_00481574;
        Point3 p;
        p.x = 0.0f;
        p.y = 0.0f;
        p.z = -f5C;
        worldMoveDoor(world, f4C, p, 0);
        worldSetDoorHeight(world, f4C, (float)(int)((float)f4E - f5C));
        if (f5C > 720.0f) {
            f54 = 0;
            f50 = (GameObject *)3;
            objectAddToSlowRunList(this);
        }
        break;
    }
    case 3:
        if (f54++ >= 4) {
            f50 = (GameObject *)4;
            objectAddToRunList(this);
            f54 = -(eRand() & 0x1F);
        }
        break;
    case 4: {
        f54++;
        if (f54 >= 0) {
            float t = (float)(60 - f54) * D_00481578;
            if (t < 0.0f) {
                t = 0.0f;
                worldSetDoorHeight(world, f4C, (float)f4E);
                objectAddToMediumRunList(this);
                f54 = 0;
                f58 = t;
                f5C = t;
                f50 = 0;
            }
            float h = evalHermite(t, 0.0f, 1.0f, 0.0f, 2.0f);
            Point3 p;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = h * -360.0f;
            worldMoveDoor(world, f4C, p, (short)(int)(p.z * 153.0f));
        }
        break;
    }
    }
}
#endif

extern const float D_00481608;   // radius of the soul's spiral trail
void lightUpdatePosition(Light *l);

#ifdef NONMATCHING
// Draft, not yet compared. A soul with no target (fA4 == 0) turns 500 per frame and drifts on a circle of 240 at height 50;
// one with a target (fA4 != 0) rises by 50 when it has less than 30 frames left. Each frame it moves by f58 and extends its
// trail with a point that spirals round the direction of travel (the axes are the horizontal normal and straight up).
void LostSoul::msg_run()
{
    if (fA4 == 0) {
        heading += 500;
        f58 = Point3(icos(heading) * 240.0f, isin(heading) * 240.0f, 50.0f);
    } else if ((double)(f54 - frameNm) < 30.0) {
        f58.z += 50.0f;
    }
    Projectile::move(f58);
    float r = D_00481608;
    Point3 side(f58.y, -f58.x, 0.0f);
    Point3 up(0.0f, 0.0f, 1.0f);
    float inv = 1.0f / sqrtf(side.x * side.x + side.y * side.y + side.z * side.z);
    side = side * inv;
    side = side * (icos(frameNm * 0x1AE0) * r);
    up = up * (isin(frameNm * 0x1AE0) * r);
    Point3 at = side + up;
    at += pos;
    P_ExtendTrail(fAC, at);
    if (fA8) {
        light.x = pos.x;
        light.y = pos.y;
        light.z = pos.z;
        lightUpdatePosition(&light);
    }
    if (frameNm >= f54)
        delete this;
}
#endif

#ifdef NONMATCHING
// match.py: aligned 66/93 (size 0x17c vs 0x180). Left: retail walks the attribute slots with two induction pointers (type at
// +0, the three stores at +2..+6 through a second one) and the flag test `!!(flags & 0x40)` / `other` register (t3 vs t2).
// Burns whoever walks through it (every twelfth frame), except its owner and, when the owner is a player, other players.
void FireTrail::msg_collision(GameObject *other)
{
    if (!other)
        return;
    if (f60.first) {
        GameObject *owner = (GameObject *)f60.first->object;
        if (owner == other)
            return;
        if ((owner->flags & 0x40) && (other->flags & 0x40))
            return;
    }
    if (frameNm % 12 != 0)
        return;
    int byPlayer = 0;
    if (f60.first)
        byPlayer = !!(((GameObject *)f60.first->object)->flags & 0x40);
    item::description desc;
    int kind = byPlayer ? 1 : 3;
    int n = 0;
    for (item::attribute *a = desc.attributes; n < 4; n++, a++) {
        if (a->type == -1 || a->type == 0x15) {
            a->type = 0x15;
            a->v2 = 0;
            a->v1 = kind;
            a->value = kind;
            break;
        }
    }
    gameAttackResolver(other, f60.first ? (GameObject *)f60.first->object : 0, 0.0f, 0.0f, 100000, 0, 0, 0x100C040, &desc, false);
}
#endif

extern ParticleDef fireTrailParticle, trackfireTrailParticle;
extern const float D_0048157C, D_00481580;

// NONMATCHING: 108/170 aligned, 0x294 vs 0x2a8 (retail keeps five Point3 slots, the copies w/u get folded here). Four sparks per frame, each thrown from a random point in the unit sphere,
// shrinking as the trail's end frame approaches; the trail removes itself once the end frame is reached.
#ifdef NONMATCHING
void FireTrail::msg_run()
{
    int left = f58 - frameNm;
    float fade = (float)left * D_0048157C;
    if (fade > 1.0f)
        fade = 1.0f;
    float speed = D_00481580;
    for (int i = 3; i >= 0; i--) {
        float t = (float)(int)eRand() * 0.0000152587890625f;
        float s = 1.0f - t;
        Point3 p(pos.x * t + f4C.x * s, pos.y * t + f4C.y * s, pos.z * t + f4C.z * s);
        Point3 d;
        float len;
        do {
            d.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            d.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            len = d.x * d.x + d.y * d.y + d.z * d.z;
        } while (len > 1.0f);
        Point3 w = d;
        Point3 u(w.x * speed, w.y * speed, w.z * speed);
        Point3 v = u;
        v.z += 7.5f;
        v.x *= fade;
        v.y *= fade;
        v.z *= fade;
        P_AddParticle((signed char)f5C ? &trackfireTrailParticle : &fireTrailParticle, &p, &v, 0.0f);
    }
    if (left <= 0)
        delete this;
}
#endif

extern char D_00485448[];   // the key of the items a chest holds by name
extern char D_00485450[];   // the key of the number of potions
extern char D_00470990[];
extern char D_00470C30[];
extern char D_00470C48[];
extern const float D_004815F8;
extern const float D_004815FC;
extern int catagry_1401[] asm("catagry.1401");
extern int levelFlags;
void hudGivePlayerGold(int player, Point3 at, int amount);

// Throws item `d` out of the chest as a prop, at a random heading around the chest's.
static inline void chestThrowItem(Chest *c, item::description *d)
{
    PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
    if (p) {
        Point3 off, at;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 12.0f;
        at.x = c->pos.x + off.x;
        at.y = c->pos.y;
        at.z = c->pos.z + off.z;
        new (p) PhProp(at, D_00470990, item::globalItem[item::getProxyMeshId(d)].name0,
                       item::globalItem[item::getProxyMeshId(d)].name1, 1, 0x441, d, 1.0f);
    }
    if (p) {
        int a = ((int)c->eRand() & 0x3FFF) - 0x2000;
        Point3 v;
        v.x = icos(c->heading + a);
        v.y = isin(c->heading + a);
        v.z = 0.0f;
        *(float *)((char *)p + 0xFC) = v.x * 24.0f;
        *(float *)((char *)p + 0x100) = v.y * 24.0f;
        p->initStuff(0x441);
    }
}

// NONMATCHING: 261/470 aligned, 0x6cc vs retail 0x77c (retail keeps 0x200 of stack: three separate description + Point3 slots; hoisting the descriptions made it worse). The first poke opens the chest (sound, animation, joins the run list) and throws
// its contents out: the items it names, a number of potions, and random treasure; the next ones take its gold.
#ifdef NONMATCHING
void Chest::msg_poke(int who)
{
    if (f84 == 0) {
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470C30), this, 1.0f);
        animAdd(&anim, (AnimationHeader *)resources[3].anim, 0x204);
        f84 = 1;
        objectAddToRunList(this);
        f50 = frameNm;
        if (f4C <= 0)
            flags &= 0xFFEFFFFF;
        for (int i = 0; findTagString(D_00485448, i); i++) {
            item::description d;
            item::create(findTagString(D_00485448, i), &d, -1, 0);
            chestThrowItem(this, &d);
        }
        for (int i = 0; i < findTagInt(D_00485450, 0); i++) {
            item::description d;
            item::makeRandomPotion(&d);
            chestThrowItem(this, &d);
        }
        for (int i = 0; findTagString(D_004853D0, i); i++) {
            item::description d;
            float value = findTagFloat(D_004853D0, i) * gameItemTreasureRamp();
            value *= ((float)(int)eRand() * 0.0000152587890625f * D_004815F8 + D_004815FC) * 600.0f;
            if (levelFlags & 0x10000)
                value += value;
            if (levelFlags & 0x8000)
                value += value;
            unsigned r = eRand();
            if (item::createRandom(&d, (int)value, catagry_1401[r % 3], -1, 1))
                chestThrowItem(this, &d);
        }
        return;
    }
    f54 = 1;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470C48), this, 1.0f);
    hudGivePlayerGold(who, pos, f4C);
    f4C = 0;
}
#endif

extern const float D_00481610;
extern const float D_00481614;
extern const float D_00481618;
extern const float D_0048161C;
extern const float D_00481620;
extern const float D_00481624;
extern char D_00470C60[];
extern char D_00470C70[];
extern ParticleDef rootParticle;
void P_ExtendTrail(int id, Point3 p);

// The model of `o` (the virtual at vtable +0x80, called through the table).
static inline _modelHeader *objectModel(GameObject *o)
{
    struct Entry {
        short off;
        short pad;
        _modelHeader *(*fn)(void *);
    };
    Entry *e = (Entry *)(*(char **)((char *)o + 0x48) + 0x80);
    return e->fn((char *)o + e->off);
}

// NONMATCHING: 119/318 aligned, 0x4b0 vs retail 0x500 (the head is near: retail loads D_00481610 into $f21 first and keeps 20.0f/0.0f in $f22/$f23 for the whole function; our static ResourceMaps are not guarded the same way). The root turns and drags itself around its target (fB0): it follows the target at 20
// units, sprinkles leaf particles from the target's shadow points, and dies at its end frame.
#ifdef NONMATCHING
void Root::msg_run()
{
    heading += 0x1FF;
    float zero = 0.0f;
    float twenty = 20.0f;
    float k = D_00481610;
    float cx = icos(heading) * k;
    float cy = isin(heading) * k;
    Point3 dir(cx, cy, D_00481614);
    f5C = dir;
    Point3 side;
    side.x = f5C.y;
    GameObject *t = fB0;
    f5C.z = (float)fBC * D_00481618;
    side.y = -f5C.x;
    side.z = zero;
    float inv = 1.0f / sqrtf(side.x * side.x + side.y * side.y + side.z * side.z);
    side.x *= inv;
    side.y *= inv;
    side.z *= inv;
    pos.x = t->pos.x + icos(frameNm << 11) * twenty;
    pos.y = t->pos.y + isin(frameNm << 11) * twenty;
    pos.z = pos.z + f5C.z;
    if ((float)(frameNm - f54) < 90.0f)
        P_ExtendTrail(fB8, pos);
    static ResourceMap leafVif(D_00485380, D_00470C60);
    static ResourceMap leafTex(D_00485380, D_00470C70);
    _modelHeader *model = objectModel(t);
    int n = modelGetNmShadowPoints(model);
    if (n != 0) {
        for (int i = 0; i < n; i++) {
            Point3 p = t->pos;
            Point3 sp;
            float spin;
            modelGetShadowPos(model, (AnimationState *)((char *)t + 0x120), p, t->heading, i, &sp, &spin, 0, 1.0f);
            if ((int)eRand() % 0x10000 < 0x17A && sp.z < (float)(frameNm - f54) * 1.5f) {
                Point3 off;
                off.x = 0.0f;
                off.y = 0.0f;
                off.z = 36.0f;
                Point3 at;
                at.x = t->pos.x + off.x;
                at.y = t->pos.y;
                at.z = t->pos.z + off.z;
                sp.x += (sp.x - at.x) * D_0048161C;
                sp.y += (sp.y - at.y) * D_0048161C;
                sp.z += (sp.z - at.z) * D_0048161C;
                Point3 r;
                r.x = ((float)(int)eRand() * 0.0000152587890625f - 0.5f) * D_00481620;
                r.y = ((float)(int)eRand() * 0.0000152587890625f - 0.5f) * D_00481620;
                r.z = ((float)(int)eRand() * 0.0000152587890625f - 0.5f) * D_00481620;
                sp.x += r.x;
                sp.y += r.y;
                sp.z = sp.z + r.z + D_00481624;
                Point3 zv;
                zv.x = 0.0f;
                zv.y = 0.0f;
                zv.z = 0.0f;
                P_AddParticle(&rootParticle, &sp, &zv, 0.0f);
            }
        }
    }
    if (frameNm >= f58)
        delete this;
}
#endif
