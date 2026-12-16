// Unit main/UndeadKnight.
#include "creature.h"
#include "list.h"
#include "vec.h"

// Links the knight to its horse (the list at 0x3C0, one way) and sets bit 0 of its flags.
void UndeadKnight::setHorse(Nightmare *horse)
{
    ListHead *list = (ListHead *)((char *)this + 0x3C0);
    listDestroy(list);
    listOnewayLink(list, (ListHead *)horse, horse);
    flags |= 1;
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the knight, moved back by the offset of attachment 9 while it rides, then its weapon and its shield.
void UndeadKnight::msg_draw()
{
    _drawRecord *rec;
    if (horse.first) {
        Point3 held;
        Point3 offset;
        char dir[0x20];
        Point3 *off = &offset;
        Point3 *p = &pos;
        *p = held;
        heading = 0;
        Point3 origin(0.0f, 0.0f, 0.0f);
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, origin, 0, (AnimationState *)&animation, 9,
                                  off, (Point3 *)dir, speedScale);
        p->x -= off->x;
        p->y -= off->y;
        p->z -= off->z;
        rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    } else {
        rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    }
    if (hasWeapon)
        modelDrawAttachment((_modelHeader *)resources[22].anim, (_texture *)resources[23].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
    if (hasShield)
        modelDrawAttachment((_modelHeader *)resources[24].anim, (_texture *)resources[25].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
}

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts the knight on the boss meter and starts the boss music, one of four tracks.
void UndeadKnight::msg_trigger(int id)
{
    char name[32];
    strcpy(bossMeterName, "UndeadKnight");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    sprintf(name, "mx_boss_generic%d_l.vag", (eRand() & 3) + 1);
    soundStartMusic(name, 0x103);
}

// The meter follows its hit points.
void UndeadKnight::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    strcpy(bossMeterName, "UndeadKnight");
    bossMeterCurrent = (int)hitPoints;
}

#ifdef NONMATCHING
extern GameObject::resourceMap udkResourceMap[];
void objectAddToSlowRunList(GameObject *o);

// Draft (NONMATCHING, 156/191 aligned, 0x308 vs 0x304): retail zeroes 0x3C0 and 0x3C4 right after the vtable store, before the
// attribute reset loop of `attack`; ours stores 0x3C0 in the body (ListHead has no constructor to run there), and the flags and
// literal loads are scheduled differently. The `attack` member is declared under NONMATCHING only: it changes other functions.
// The knight starts without a horse, with a weapon and a shield, and rides in animation 10.
UndeadKnight::UndeadKnight(Point3 at, short h, char **tags) : Creature(at, h, udkResourceMap, 10.0f, tags), f3C4(0)
{
    horse.first = 0;
    c28 = 0x14;
    fAC = 1;
    turnSpeed = 1.2f;
    radius = 20.0f;
    createdFrame = frameNm;
    flags64 |= 0x2020020000LL;
    hasShield = 1;
    f58[0] = -0.2f;
    speedScale = 1.3f;
    hasWeapon = 1;
    f58[3] = 1.0f;
    f58[2] = 1.0f;
    f58[4] = 0.3f;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    setParameters(24.0f, 1.4f, 1.95f, 4.2f, 10.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[10].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.2f, 1, 0.6f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 1, 0.6f, 2, 1.0f, 2, 0.0f, 0);
    setAnimEventFlags(5, 0.3f, 4, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.8f, 1, 1.6f, 4, 0.0f, 0);
    setAnimEventFlags(0xE, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 2.0f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif

#include "monsters.h"
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);

// Draft: the clone's states pick an animation of its model (idle 0, walk 1 and 3, stand 5, the one-shots 13 to 17 with a random
// delay in f100); states 8 and 9 keep the current state, 10 dies, the others go back to state 3.
void UndeadKnightClone::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x78);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[10].anim, 0.1f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        break;
    case 14:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 15:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 17:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 16:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 13:
        animAddOneShot(&animation, (AnimationHeader *)resources[14].anim, 0.1f, 0.1f, 0x808);
        break;
    case 8:
    case 9:
        newState = state;
        break;
    case 10:
        flags |= 0x400D;
        f100 = (GameObject *)(frameNm + 3);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[15].anim, 0.1f, 6);
        vfnC0();
        break;
    default:
        setState(3);
        break;
    }
    state = newState;
}

#ifdef NONMATCHING
void *blockAlloc(int n);

// Draft: like the clone's, with the extra states: 19 summons a clone in front of its target (or of itself), 10 drops treasure
// and has the clone attack it, 8 and 9 keep their state while it rides or fights.
// NONMATCHING: 351/412 aligned, size 0x64c vs 0x670; case 19 Point3 temporaries and frame size still differ.
void UndeadKnight::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    flags64 &= ~0x200LL;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 0x78);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[10].anim, 0.1f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.1f, 0x803);
        animGlobalSync(&animation);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        break;
    case 14:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[3].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 15:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[4].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 17:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[6].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 16:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[5].anim, 0.1f, 0.1f, 0x808);
        f100 = (GameObject *)(eRand() % 20);
        break;
    case 13:
        animAddOneShot(&animation, (AnimationHeader *)resources[14].anim, 0.1f, 0.1f, 0x808);
        break;
    case 18:
        flags64 |= 0x200LL;
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        break;
    case 19: {
        Point3 at;
        if (enemies.first) {
            GameObject *t = (GameObject *)enemies.first->object;
            Point3 base = t->pos;
            at = base;
            at += Point3(icos(heading - 0x7FFF) * 36.0f, isin(heading - 0x7FFF) * 36.0f, 0.0f);
        } else {
            at = pos;
            at += Point3(icos(heading) * 120.0f, isin(heading) * 120.0f, 0.0f);
        }
        UndeadKnightClone *c = (UndeadKnightClone *)blockAlloc(0xA90);
        if (c) {
            new (c) UndeadKnightClone(at, heading, 0);
            c->flags |= 2;
            listOnewayLink((ListHead *)((char *)this + 0x3C4), (ListHead *)c, c);
        }
        animAddTransitionTo(&animation, (AnimationHeader *)resources[10].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[8].anim, 0.1f, 0.1f, 0x808);
        break;
    }
    case 20:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.1f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[12].anim, 0.1f, 0.1f, 0x808);
        break;
    case 8:
        if ((state == 6 && (animation.status & 8)) || state == 9 || horse.first)
            newState = state;
        else
            animAddOneShot(&animation, (AnimationHeader *)resources[9].anim, 0.1f, 0.1f, 0x10);
        break;
    case 9:
        if (horse.first)
            newState = state;
        else
            animAddTransitionTo(&animation, (AnimationHeader *)resources[10].anim, 0.3f, 3);
        break;
    case 10:
        dropTreasure(pos, heading, 36.0f, 2.0f, 1.8f, 0.6f, 2.0f, 0.25f, 0);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[15].anim, 0.1f, 6);
        if (f3C4)
            gameAttackResolver((GameObject *)((__listNode *)f3C4)->object, this, 5000.0f, 5000.0f, 0x2710, 0, 0x40, 0, 0, false);
        vfnC0();
        break;
    default:
        setState(3);
        break;
    }
    state = newState;
}

extern "C" int strcmp(const char *a, const char *b);
extern char levelName[];
extern const char D_004858B8[]; // "battle3"

// Draft: the afterimage is a Creature with a white-ish light at 0x9C0 and its own light position at 0x9F0.
// NONMATCHING: the two empty loops (inlined array constructors) and the light/field layout past 0x9C0 are only reproduced by offset.
UndeadKnightClone::UndeadKnightClone(Point3 at, short h, char **tags) : Creature(at, h, udkResourceMap, 10.0f, tags)
{
    Point3 spot = at;
    Light *l = (Light *)((char *)this + 0x9C0);
    l->castsFloorLight = 0;
    *(Point3 *)((char *)this + 0x9F0) = spot;
    l->worldCol[0] = 0xFF;
    l->worldCol[2] = 0x80;
    l->colR = 0xFF;
    l->colG = 0x80;
    l->colB = 0x80;
    l->worldCol[1] = 0x80;
    l->worldRadius = 120.0f;
    l->worldDirZ = 0.00006944444f;
    l->worldCol[3] = -0x10;
    l->radius = 120.0f;
    l->intensity = 0.00006944444f;
    l->worldDirW = 0;
    l->f10 = -0x10;
    l->mode = 0;
    lightAdd(l);
    c28 = 0x14;
    flags64 |= 0x2202002LL << 16;
    radius = 20.0f;
    createdFrame = frameNm;
    *((char *)this + 0xAC) = 1;
    *(int *)((char *)this + 0xA88) = 1;
    f58[0] = -0.2f;
    f58[2] = 0.6f;
    f58[4] = 0.3f;
    speedScale = 1.3f;
    moveSpeed = 0;
    turnSpeed = 1.2f;
    damageTaken = 0;
    active = 0;
    state = 0;
    *(int *)((char *)this + 0x9FC) = 1;
    *(float *)((char *)this + 0x64) = 1.0f;
    if (!strcmp(levelName + 0x51, D_004858B8))
        setParameters(1.4f, 1.2f, 1.0f, 1.0f, 0.01f, 1);
    else
        setParameters(1.4f, 1.2f, 1.0f, 1.0f, 1.2f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[10].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.2f, 1, 0.6f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 1, 0.6f, 2, 1.0f, 2, 0.0f, 0);
    setAnimEventFlags(5, 0.3f, 4, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.8f, 1, 1.6f, 4, 0.0f, 0);
    setAnimEventFlags(0xE, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

extern unsigned int asyncRandState;
extern _texture *haloTexture5;
extern float D_00481D14, D_00481D18, D_00481D1C;
void modelGetCharAttachmentMatrix(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Matrix34 *out, float scale);

static inline int asyncRand()
{
    asyncRandState = asyncRandState * 0x19660D + 0x3C6EF35F;
    return asyncRandState >> 16;
}

// Draft: 64 glowing sprites trail the afterimage (a sphere-random kick, pulled back once they stray past the clone's radius),
// then the two ghost layers are drawn through the model's attachment 0 and 1 when switched on at 0x9FC and 0xA88.
// NONMATCHING: the sprite loop is written from the asm; the constants D_00481D14.. are unnamed and the spills (sq) are not reproduced.
void UndeadKnightClone::msg_draw()
{
    Point3 *trail = (Point3 *)((char *)this + 0x3C0);
    Point3 *drift = (Point3 *)((char *)this + 0x6C0);
    for (int i = 0; i < 64; i++) {
        Point3 r;
        do {
            r.x = (float)asyncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            r.y = (float)asyncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            r.z = (float)asyncRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
        } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
        r.x *= 1.5f;
        r.y *= 1.5f;
        r.z *= 1.5f;
        if (radius * D_00481D1C * 6.25f * radius < trail[i].x * trail[i].x + trail[i].y * trail[i].y + trail[i].z * trail[i].z)
            r += trail[i] * D_00481D14;
        drift[i] += r;
        drift[i] = drift[i] * D_00481D18;
        trail[i] += drift[i];
        Point3 at = trail[i] + pos;
        at.z += radius;
        at.z += *(float *)((char *)this + 0x20) * 0.75f;
        P_FaceSprite(at, 30.0f, 500.0f, 0, 0, 0, 200, haloTexture5, 0, 0);
    }
    if (*(int *)((char *)this + 0x9FC)) {
        _modelHeader *m = getModel();
        Point3 p, d;
        Matrix34 mat;
        modelGetCharAttachmentPos(m, pos, heading, &animation, 0, &p, &d, speedScale);
        modelGetCharAttachmentMatrix((_modelHeader *)resources[1].anim, pos, heading, &animation, 0, &mat, speedScale);
        modelDraw((_modelHeader *)resources[22].anim, (_texture *)resources[23].anim, 1, p, &mat, &animation, activeChunks, 0, 0);
    }
    if (*(int *)((char *)this + 0xA88)) {
        _modelHeader *m = getModel();
        Point3 p, d;
        Matrix34 mat;
        modelGetCharAttachmentPos(m, pos, heading, &animation, 1, &p, &d, speedScale);
        modelGetCharAttachmentMatrix((_modelHeader *)resources[1].anim, pos, heading, &animation, 1, &mat, speedScale);
        modelDraw((_modelHeader *)resources[24].anim, (_texture *)resources[25].anim, 1, p, &mat, &animation, activeChunks, 0, 0);
    }
}
#endif
