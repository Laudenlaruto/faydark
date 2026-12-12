// Unit main/Web.
#include "monsters.h"
#include "web.h"
#include "math3d.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// Starts the strand from one point to the other, living 40 frames, f2C a delay after f30.
void Web::start(Point3 a, Point3 b, int delay)
{
    from = a;
    to = b;
    life = 40;
    active = 1;
    f0C = 0;
    f2C = f30 + delay;
    f38 = 0;
}

#ifdef NONMATCHING
static inline void webNormalize(Point3 *p)
{
    float inv = 1.0f / sqrtf(p->x * p->x + p->y * p->y + p->z * p->z);
    p->x *= inv;
    p->y *= inv;
    p->z *= inv;
}

static inline void webScale(Point3 *p, float s)
{
    p->x *= s;
    p->y *= s;
    p->z *= s;
}
#endif

// Throws the strand from a point at a creature (aimed at a quarter of its height above its feet), going at `speed`.
// NONMATCHING: aligned 64/93 (size 0x178 vs 0x17c); retail reads the aim point `tp` through a pointer late (after the
// subtractions' first operands), and keeps the direction in memory between the normalise and the scale.
#ifdef NONMATCHING
void Web::start(Point3 a, Creature *at, float speed, int delay)
{
    if (target) {
        listDestroy((ListHead *)&target);
        target = 0;
    }
    listOnewayLink((ListHead *)&target, (ListHead *)at, at);
    Point3 tp = at->pos;
    tp.z += at->height * 0.25f;
    Point3 dir;
    dir.y = tp.y - a.y;
    dir.z = tp.z - a.z;
    dir.x = tp.x - a.x;
    webNormalize(&dir);
    webScale(&dir, speed);
    start(a, dir, delay);
}
#endif

// Draws the spit, turned a quarter and scaled.
void PoisonProjectile::msg_draw()
{
    Matrix44 mat;
    Point3 at = pos;
    matMakeTransYawScale((Matrix34 *)&mat, at, heading + 0x4000, scale);
    _modelHeader *model = (_modelHeader *)resources[modelIndex].anim;
    _texture *texture = (_texture *)resources[textureIndex].anim;
    Point3 at2 = pos;
    modelDraw(model, texture, 1, at2, (Matrix34 *)&mat,&animation,-1, 0, 0);
}

void objectAddToRunList(GameObject *o);
void animRandomizeTime(AnimationState *a);

// A spit from one point towards another that gives out 300 frames after it starts.
PoisonProjectile::PoisonProjectile(resourceMap *map, int model, int texture, int anim, int unk, Point3 from, Point3 to,
                                   int h, float s, Creature *owner)
    : Projectile(from, owner, map)
{
    scale = s;
    modelIndex = model;
    textureIndex = texture;
    animIndex = anim;
    f60 = unk;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[animIndex].anim, 1);
    animRandomizeTime(&animation);
    objectAddToRunList(this);
    fA4 = from.z;
    target = to;
    heading = h;
    hit = 0;
    flags |= 1;
    expires = frameNm + 300;
}

extern GameObject::resourceMap smallSpiderResourceMap[];
extern const float D_004813A4, D_004813A8, D_004813AC;
void objectAddToSlowRunList(GameObject *o);
void animRandomizeTime(AnimationState *a);

extern GameObject::resourceMap spiderResourceMap[];
extern char levelName[];
extern "C" char *strstr(const char *, const char *);

// The skin follows the level: an "ice" level makes the white one (1, drawn with its tint turned), a "tower" level the
// other (2).
// NONMATCHING: 72/136 identical (aligned 105/140, size 0x230 vs 0x220); only the order of the float constant loads and
// the event stores around setParameters differs.
#ifdef NONMATCHING
Spider::Spider(Point3 pos, short h, char **tags)
    : Creature(pos, h, spiderResourceMap, (float)(int)((eRand() & 7) + (eRand() & 7) + 0x20), tags)
{
    radius = 48.0f;
    moveSpeed = 80.0f;
    turnSpeed = 0.7f;
    createdFrame = frameNm;
    heading = h;
    active = 0;
    state = 0;
    setParameters(8.0f, 1.0f, 1.6f, 1.6f, 5.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 1);
    animRandomizeTime(&animation);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    objectAddToSlowRunList(this);
    resources[9].anim->events[0].flags = 2;
    resources[9].anim->events[0].time = 0.3f;
    resources[9].anim->events[1].flags = 1;
    resources[9].anim->events[1].time = 0.3f;
    resources[12].anim->events[0].flags = 1;
    resources[12].anim->events[0].time = 0.01f;
    resources[11].anim->events[0].flags = 4;
    resources[11].anim->events[0].time = 0.4f;
    resources[11].anim->events[1].flags = 1;
    resources[11].anim->events[1].time = 0.4f;
    if (strstr(levelName + 0x51, "ice")) {
        kind = 1;
        f58[2] = -1.0f;
        f58[1] = 1.0f;
    } else if (strstr(levelName + 0x51, "tower")) {
        kind = 2;
    }
}
#endif

// NONMATCHING: 68/81 identical (aligned 73/81); only the scheduling of the float constant loads and the stores around
// setParameters differ.
#ifdef NONMATCHING
SmallSpider::SmallSpider(Point3 pos, short h, char **tags) : Creature(pos, h, smallSpiderResourceMap, 1.0f, tags)
{
    turnSpeed = D_004813A4;
    createdFrame = frameNm;
    radius = 5.0f;
    speedScale = D_004813A8;
    moveSpeed = 50.0f;
    heading = h;
    fAC = 0x12;
    flags64 |= 0x8004001000LL;
    f58[2] = 1.0f;
    active = 0;
    setParameters(D_004813AC, D_004813AC, D_004813AC, D_004813AC, D_004813AC, 1);
    state = 0;
    animAdd(&animation, (AnimationHeader *)resources[7].anim, 1);
    animRandomizeTime(&animation);
    state = 0;
    objectAddToSlowRunList(this);
    finishConstruction();
}
#endif

#ifdef NONMATCHING
extern GameObject::resourceMap blackWidowResourceMap[];
int strticmp(const char *a, const char *b);

BlackWidow::BlackWidow(Point3 pos, short h, char **tags, char *name)
    : Creature(pos, h, blackWidowResourceMap, (float)(int)((eRand() & 7) + (eRand() & 7) + 0x20), tags), web(0x23, 0xB4)
{
    heading = h;
    moveSpeed = 140.0f;
    turnSpeed = 0.6999999881f;
    createdFrame = frameNm;
    radius = 15.0f;
    speedScale = 0.5f;
    fAC = 0x12;
    flags64 |= 0x8000001000LL;
    f58[2] = 0.8999999762f;
    active = 0;
    state = 0;
    f3CC = 0;
    f3C0 = 0;
    setParameters(1.0f, 1.199999928f, 1.0f, 1.0f, 1.0f, 1);
    animInitState(&animation);
    if (strticmp(name, "blackwidowpit") == 0) {
        animAdd(&animation, (AnimationHeader *)resources[18].anim, 4);
        flags |= 1;
        flags64 |= 0x01200800LL;
        state = 0x10;
    } else {
        animAdd(&animation, (AnimationHeader *)resources[14].anim, 1);
        animRandomizeTime(&animation);
        state = 0;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x10, 0.3999999762f, 1, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(4, 0.5f, 2, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(6, 0.1999999881f, 2, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(8, 0.2999999821f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(9, 0.2999999821f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(10, 0.2999999821f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(11, 0.2999999821f, 4, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(0x12, 2.299999952f, 1, 0, 0, 0, 0, 0, 0);
    finishConstruction();
}
#endif

extern const float D_004814D0;
extern ParticleDef particlePoisonDrop;
float gameDifficultyScale();
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage,
                        int ignoreFlags);
void floorAdd(Point3 pos, short heading, float size, int a, int b);

// Drips poison while it flies, falling by D_004814D0 a frame; when it lands (or is stopped) it plays its sound, leaves a
// splat on the floor, and hurts what is around it; it deletes itself once its time is out.
void PoisonProjectile::msg_run()
{
    animAdvanceAnimation(&animation, &pos, 0, 0);
    int i = 0;
    do {
        Point3 vel;
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        vel = v;
        vel.x *= 8.0f;
        vel.y *= 8.0f;
        vel.z *= 8.0f;
        P_AddParticle(&particlePoisonDrop, &pos, &vel, 0.0f);
    } while (++i < 4);
    target.z -= D_004814D0;
    int r = move(target);
    if (r) {
        soundPlaySequence((AnimationHeader *)resources[f60].anim, this, 1.0f);
        expires = 0;
        if (r == 1) {
            hit = r;
            float h = worldFindHeight(world, pos, 5.0f);
            if (pos.z < h)
                pos.z = h;
            if (pos.z < fA4 - 24.0f)
                floorAdd(pos, (short)eRand(), (float)(int)(eRand() % 6 + 12), (eRand() & 1) + 4, 0);
        }
        if (hit && f4C.first) {
            objectRadialDamage((GameObject *)f4C.first->object, pos, (int)(2.0f * gameDifficultyScale()), 12.0f, 40.0f,
                               0x10000, 5, 0);
            addEffect(6, pos);
        }
    }
    if (frameNm >= expires)
        delete this;
}

// Passes through its owner's own kind, and is spent on anything that is not another spit.
void PoisonProjectile::msg_collision(GameObject *other)
{
    if (!f4C.first || typeid(*other) != typeid(*(GameObject *)f4C.first->object)) {
        if (typeid(*this) != typeid(*other))
            hit = 1;
    }
}

// Draws the spider with the skin of its kind (resources 3 and 4, or 5 and 6, else 1 and 2).
void Spider::msg_draw()
{
    modelSetShadowScale(2.0f);
    if (kind == 1)
        draw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 0);
    else if (kind == 2)
        draw((_modelHeader *)resources[5].anim, (_texture *)resources[6].anim, 0);
    else
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

// Whatever it bumps into that has flag 0x40 sets it dying (state 10).
void SmallSpider::msg_collision(GameObject *other)
{
    if (other && state != 10 && (other->flags & 0x40))
        setState(10);
    Creature::msg_collision(other);
}

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);

void Spider::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    if (newState != 3)
        moveSpeed = vfnF0();
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 300 + 120);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[8].anim, 0.3f, 3);
        break;
    case 3:
        moveSpeed = vfnE8();
        resetRouting();
        animAddTransitionTo(&animation, (AnimationHeader *)resources[12].anim, 0.3f, 3);
        break;
    case 5:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.09999999404f, 3);
        break;
    case 6:
        animAddTransitionTo(&animation, (AnimationHeader *)resources[13].anim, 0.09999999404f, 3);
        animAddOneShot(&animation, (AnimationHeader *)resources[9].anim, 0.09999999404f, 0.09999999404f, 8);
        f100 = 0;
        break;
    case 9:
        newState = 8;
    case 8:
        if (state == 6 && (animation.status & 8)) {
            newState = 6;
            break;
        }
        soundPlaySound((_vagHeader *)resources[19 + eRand() % 3].anim, &pos, 1.0f, 1.0f, 0.0f);
        animAddOneShot(&animation, (AnimationHeader *)resources[10].anim, 0.09999999404f, 0.09999999404f, 0x10);
        break;
    case 10:
        dropTreasure(pos, heading, 36.0f, 2.0f, 1.4f, 0.6f, 1.4f, 0.25f, "venomsac");
        if (!(flags & 2)) {
            eRand();
            soundPlaySound((_vagHeader *)resources[17].anim, &pos, 1.0f, 1.0f, 0.0f);
        }
        animAddTransitionTo(&animation, (AnimationHeader *)resources[11].anim, 0.3f, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    }
    state = newState;
}

// State 0 waits 120 to 419 frames, 1 wanders to a new spot, 5, 8 and 9 stay in the state it is in, and 10 (dying) leaves a
// splat on the floor, plays one of four death animations and calls vfnC0.
void SmallSpider::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 300 + 120);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[7].anim, 0.3f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[9].anim, 0.3f, 3);
        break;
    case 5:
    case 8:
    case 9:
        newState = state;
        break;
    case 10:
        flags |= 9;
        floorAdd(pos, (short)eRand(), (float)(int)(eRand() % 10 + 10), 6, 1);
        animAddTransitionTo(&animation, (AnimationHeader *)resources[3 + (eRand() & 3)].anim, 0.3f, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    }
    state = newState;
}

// Waits for its wake-up time (state 0), wanders (state 1), and leaves the run list once its death animation is over (state 10).
void SmallSpider::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    creatureAdvanceAnimation(1.0f);
    slideBack(1.0f);
    switch (state) {
    case 0:
        if ((int)f100 < stunStart)
            setState(1);
        break;
    case 1:
        smartWander();
        break;
    case 10:
        if (animation.status & 0x80)
            objectRemoveFromRunList(this);
        break;
    }
}

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale);

// While hurt, she sheds a part of herself at each health threshold (180 - 20 * i, i = 2..7): an effect at the part's
// attachment and the matching chunk bits lost. The ints from 0x404 are per-part cooldowns (the frame it may next fire).
void SpiderQueen::msg_hurt(float damage, GameObject *from, int kind)
{
    if (processing)
        return;
    Creature::msg_hurt(damage, from, kind);
    for (int i = 2; i < 8; i++) {
        if (hitPoints <= (float)(180 - i * 20) && ((int *)((char *)this + 0x404))[i] == 0) {
            ((int *)((char *)this + 0x404))[i] = stunStart + 20;
            Point3 pt;
            Point3 dir;
            _modelHeader *model = (_modelHeader *)resources[1].anim;
            Point3 at = pos;
            modelGetCharAttachmentPos(model, at, heading, &animation, i, &pt, &dir, speedScale);
            addEffect(3, pt);
            switch (i - 2) {
            case 0: chunkSet |= 0x8021041; break;
            case 1: chunkSet |= 0x42082; break;
            case 2: chunkSet |= 0x184104; break;
            case 3: chunkSet |= 0x10208208; break;
            case 4: chunkSet |= 0x3810410; break;
            case 5: chunkSet |= 0x1400820; break;
            }
        }
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    strcpy(bossMeterName, "Shelox");
    bossMeterCurrent = (int)hitPoints;
}

// A web strung between two points; its middle (f6C, copied to f78) is halfway, and it lives 600 frames.
// NONMATCHING: aligned 52/100 (size 0x190 vs 0x180); retail hoists the float loads and the 0.5 constant above the byte
// stores, and the sum/halving looks like inlined struct code that the explicit field form does not reproduce.
#ifdef NONMATCHING
WebTrap::WebTrap(Point3 a, Point3 b) : GameObject(a, 0, 0)
{
    f4C = 0;
    f54 = b;
    f84 = 0;
    c29 = -1;
    c28 = -1;
    f9C = 0;
    f84 = 0x32;
    f98 = 1;
    f50 = frameNm + 600;
    Point3 mid;
    Point3 sum;
    sum.z = pos.z + f54.z;
    sum.x = pos.x + f54.x;
    sum.y = pos.y + f54.y;
    flags |= 1;
    mid.z = sum.z * 0.5f;
    mid.x = sum.x * 0.5f;
    mid.y = sum.y * 0.5f;
    f88.first = 0;
    f94 = 0;
    f6C = mid;
    f78 = f6C;
    objectAddToRunList(this);
    f8C = (GameObject *)lumpFindResource("fx.lmp", "spiderweb.tex");
    f90 = 0;
}
#endif

// NONMATCHING: aligned 202/253 (size equal); the Web member is a placement new here (a null test the original has not)
// and the registers of this/h/tags are rotated (retail keeps h in s1, this in s3).
#ifdef NONMATCHING
extern GameObject::resourceMap spiderQueenResourceMap[];

SpiderQueen::SpiderQueen(Point3 pos, short h, char **tags)
    : Creature(pos, h, spiderQueenResourceMap, (float)(int)((eRand() & 7) + (eRand() & 7) + 0x20), tags)
{
    new (pad3C8) Web(0x29, 0xF0);
    heading = h;
    c28 = 100;
    createdFrame = frameNm;
    fAC = 0x13;
    moveSpeed = 120.0f;
    turnSpeed = 0.6999999881f;
    radius = 70.0f;
    homeRadius = 2000.0f;
    fE4 = -50.0f;
    flags64 |= 0x8020002000LL;
    f58[2] = 1.0f;
    active = 0;
    state = 0;
    speedScale = 1.0f;
    mode = 0;
    setParameters(68.0f, 1.399999976f, 4.0f, 4.199999809f, 10.5f, 1);
    int *arr = (int *)((char *)this + 0x404);
    for (int i = 7; i >= 0; i--)
        arr[i] = 0;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[14].anim, 1);
    animRandomizeTime(&animation);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, 0);
    objectAddToSlowRunList(this);
    setAnimEventFlags(0x10, 0.2999999821f, 1, 0.5f, 1, 0.6999999881f, 1, 0, 0);
    setAnimEventFlags(0x11, 1.299999952f, 1, 2.5f, 1, 2.599999905f, 1, 0, 0);
    setAnimEventFlags(0xC, 0.1999999881f, 1, 0.8999999762f, 2, 1.099999905f, 1, 0, 0);
    setAnimEventFlags(0x15, 0.3999999762f, 1, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(0xD, 0.5f, 1, 1.5f, 2, 0, 0, 0, 0);
    setAnimEventFlags(0xE, 0.5f, 1, 1.5f, 2, 0, 0, 0, 0);
    setAnimEventFlags(0xF, 0.5f, 1, 1.5f, 2, 0, 0, 0, 0);
    setAnimEventFlags(4, 0.1999999881f, 1, 0, 0, 0, 0, 0, 0);
    setAnimEventFlags(6, 0.2999999821f, 1, 1.299999952f, 2, 2.0f, 4, 0, 0);
    setAnimEventFlags(5, 6.0f, 8, 0, 0, 0, 0, 0, 0);
    finishConstruction();
}
#endif

// Draws the queen with a big shadow.
void SpiderQueen::msg_draw()
{
    modelSetShadowScale(4.0f);
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    modelResetOptionalParams();
}

// The trigger puts the queen on the boss meter and starts her music.
void SpiderQueen::msg_trigger(int id)
{
    strcpy(bossMeterName, "Shelox");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    soundStartMusic("mx_boss_act1_spidboss_l.vag", 0x103);
}

// She can grab what she is fighting when it is charmable and not being knocked back (not in the modes 0x10 and 0x11).
int SpiderQueen::canGrab()
{
    int grab = 0;
    if ((unsigned)(mode - 0x10) >= 2) {
        if (enemies.first) {
            Creature *target = (Creature *)enemies.first->object;
            if ((target->flags & 0x20) && target->slideSpeed == 0.0f)
                grab = 1;
        }
    }
    return grab;
}

// Marks body part `part` as lost; the first eight throw what was showing of them off as a chunk.
void BlackWidow::loseBodyPart(int part)
{
    int valid = 1;
    long long before = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    switch (part) {
    case 0: chunkSet |= 1; break;
    case 1: chunkSet |= 2; break;
    case 2: chunkSet |= 4; break;
    case 3: chunkSet |= 8; break;
    case 4: chunkSet |= 0x10; break;
    case 5: chunkSet |= 0x20; break;
    case 6: chunkSet |= 0x40; break;
    case 7: chunkSet |= 0x80; break;
    case 8: valid = 0; chunkSet |= 0x100; break;
    case 9: valid = 0; chunkSet |= 0x200; break;
    case 10: valid = 0; chunkSet |= 0x400; break;
    case 11: valid = 0; chunkSet |= 0x800; break;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    before &= ~activeChunks;
    if (valid) {
        int model = 0xE;
        if (flags64 & 0x1000000)
            model = 0x10E;
        GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
        if (chunk)
            new (chunk) GutChunk(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                                 (char *)resources[1].id, (char *)resources[2].id, before, model, 2, speedScale);
    }
}

void DrawWebSplay(Point3 a, int i, Point3 b, int life, int n, int five, float scale, GameObject *obj,
                  _modelHeader *model, AnimationState *anim);

#ifdef NONMATCHING
#include "vec.h"
void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0,
            unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1, float width);

// Draws the strand from a point: a line to the middle of the way, then the splay (on the creature it is stuck to).
// NONMATCHING: aligned 84/147 (size equal, 0x24c vs the 0x24c of the draft); retail writes the middle straight into its
// slot (sp+0x20) with the sum in sp+0x30, while `mid = sum * 0.5f` goes through a copy; the frame is 0x90 vs 0xa0.
void Web::draw(Point3 p)
{
    if (life <= 0)
        return;
    Point3 mid;
    Point3 sum = p + from;
    mid = sum * 0.5f;
    P_Line(p, mid, 255, 255, 255, (unsigned char)life, 255, 255, 255, 0, 0.0f);
    if (f0C) {
        if (target) {
            if (((Creature *)target->object)->flags & 0x20) {
                _modelHeader *m = ((Creature *)target->object)->getModel();
                DrawWebSplay(mid, 0, from, life, active, 5, *(float *)&pad04, (Creature *)target->object, m,
                             &((Creature *)target->object)->animation);
            } else {
                _modelHeader *m = ((Creature *)target->object)->getModel();
                DrawWebSplay(mid, 0, from, life, active, 5, *(float *)&pad04, (Creature *)target->object, m, 0);
            }
            return;
        }
    }
    DrawWebSplay(mid, 0, from, life, active, 5, *(float *)&pad04, 0, 0, 0);
}
#endif

// Draws the two strands of the trap (each a splay, on the creature it holds) and a sprite at each end.
void WebTrap::msg_draw()
{
    if (f88.first && (((Creature *)f88.first->object)->flags & 0x20)) {
        DrawWebSplay(pos, (signed char)f84, f6C, 0, f98, 10, f9C, (Creature *)f88.first->object,
                     ((Creature *)f88.first->object)->getModel(), &((Creature *)f88.first->object)->animation);
        DrawWebSplay(f54, (signed char)f84, f78, 0, f98, 10, f9C, (Creature *)f88.first->object,
                     ((Creature *)f88.first->object)->getModel(), &((Creature *)f88.first->object)->animation);
    } else {
        DrawWebSplay(pos, (signed char)f84, f6C, 0, f98, 10, f9C, 0, 0, 0);
        DrawWebSplay(f54, (signed char)f84, f78, 0, f98, 10, f9C, 0, 0, 0);
    }
    P_FaceSprite(pos, 0.0f, 9000.0f, 255, 255, 255, f90, (_texture *)f8C, (short)(int)this, 1);
    P_FaceSprite(f54, 0.0f, 9000.0f, 255, 255, 255, f90, (_texture *)f8C, (short)((int)this + 0x4000), 1);
}

// NONMATCHING: aligned 239/276 (size 0x448 vs 0x458); retail keeps only &from in s1 and `now` in s2, ours holds the
// address twice (s1 = s2) and rotates the saved registers, and orders the distance test's loads differently.
#ifdef NONMATCHING
// Moves the strand three steps a frame (from the thrower `p`): onto the ground it leaves a WebTrap, on a creature it
// sticks and holds it (slowing it, turning it towards `p`), and gives out when its time is up.
void Web::run(Point3 p, int now)
{
    if (now < f2C) {
        if (f0C == 0) {
            for (int i = 0; i < 3; i++) {
                from.x += to.x * 0.01666666567f;
                from.y += to.y * 0.01666666567f;
                from.z += to.z * 0.01666666567f;
                if (from.z <= worldFindHeight(world, from, 5.0f)) {
                    WebTrap *t = new (blockAlloc(0xA0)) WebTrap(p, from);
                    breakWeb();
                    break;
                }
                if (target == 0) {
                    breakWeb();
                } else {
                    Creature *c = (Creature *)target->object;
                    if (c->flags & 0x20) {
                        if (c->slideSpeed > 0.0f || (c->flags & 0x28) == 0x28) {
                            breakWeb();
                        } else {
                            Point3 q = c->pos;
                            q.z += ((Creature *)target->object)->height * 0.5f;
                            float dx = q.x - from.x;
                            float dy = q.y - from.y;
                            if (sqrtf(dx * dx + dy * dy) < ((Creature *)target->object)->radius) {
                                f0C = 1;
                                f2C = pad34 + now;
                                active = 5;
                                pad04 = 0x3F800000;
                            }
                        }
                    } else {
                        WebTrap *t = new (blockAlloc(0xA0)) WebTrap(p, from);
                        breakWeb();
                        break;
                    }
                }
            }
            if (f0C == 0)
                return;
        }
        if (target && (((Creature *)target->object)->flags & 0x20)) {
            if (*(float *)&pad04 < ((Creature *)target->object)->radius)
                *(float *)&pad04 += 0.5f;
            ((Creature *)target->object)->slideSpeed = 160.0f;
            ((Creature *)target->object)->hurtDir = iatan2(((Creature *)target->object)->pos.y - p.y,
                                                          ((Creature *)target->object)->pos.x - p.x) - 0x7FFF;
            from = ((Creature *)target->object)->pos;
            from.z += ((Creature *)target->object)->height * 0.5f;
            if (f38 < now && (((Creature *)target->object)->flags & 0x40) &&
                *(int *)((char *)target->object + 0x578) == 1) {
                if (--active == 0)
                    breakWeb();
                f38 = now + 30;
            }
        } else if (f0C) {
            breakWeb();
        }
    } else {
        if (f2C == now) {
            breakWeb();
            return;
        }
        if (f2C != 1)
            f2C = 0;
        f0C = 0;
        if (life > 0)
            life -= 3;
        if (life < 0)
            life = 0;
        if (target) {
            listDestroy((ListHead *)&target);
            target = 0;
        }
    }
}
#endif

#ifdef NONMATCHING
extern char D_0046FEA0[];

static inline AnimationHeader *bres(Creature *c, int i)
{
    return (AnimationHeader *)c->resources[i].anim;
}

void BlackWidow::setState(int newState)
{
#define b ((char *)this)
    int st = newState;
    if (setStateProcessing(&st))
        return;
    if (st != 3)
        moveSpeed = 140.75f;
    switch (st) {
    case 0:
        *(int *)(b + 0x100) = stunStart + eRand() % 60;
        animAddTransitionTo(&animation, bres(this, 14), 0.2999999821f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, bres(this, 17), 0.2999999821f, 3);
        break;
    case 3:
        moveSpeed = 140.75f;
        f3C0 = stunStart + eRand() % 180 + 180;
        resetRouting();
        animAddTransitionTo(&animation, bres(this, 17), 0.2999999821f, 3);
        break;
    case 5:
        if (state == 0x10)
            st = 0x10;
        else
            animAddTransitionTo(&animation, bres(this, 15), 0.09999999404f, 3);
        break;
    case 6:
        animAddTransitionTo(&animation, bres(this, 15), 0.09999999404f, 3);
        animAddOneShot(&animation, bres(this, 6), 0.009999999776f, 0.009999999776f, 8);
        *(int *)(b + 0x100) = eRand() % 15 + 15;
        break;
    case 15:
        *(int *)(b + 0x3C4) = 1;
        animAddTransitionTo(&animation, bres(this, 15), 0.09999999404f, 3);
        animAddOneShot(&animation, bres(this, 4), 0.009999999776f, 0.09999999404f, 8);
        *(int *)(b + 0x100) = eRand() % 15 + 15;
        break;
    case 13:
        web.reset();
        animAddTransitionTo(&animation, bres(this, 15), 0.09999999404f, 3);
        animAddOneShot(&animation, bres(this, 16), 0.09999999404f, 0.09999999404f, 8);
        *(int *)(b + 0x100) = 0;
        break;
    case 14:
        animAddTransitionTo(&animation, bres(this, 7), 0.09999999404f, 3);
        f3C0 = stunStart + 300;
        break;
    case 9:
        if (state == 0x10)
            st = 0x10;
        else
            animAddTransitionTo(&animation, bres(this, 14), 0.2999999821f, 3);
        break;
    case 8:
        if (state == 9 || state == 0x10 || (state == 6 && !(((unsigned short *)&animation)[3] & 8)))
            st = state;
        else
            animAddOneShot(&animation, bres(this, 13), 0.09999999404f, 0.09999999404f, 0x10);
        break;
    case 10:
        *(int *)(b + 0x3C4) = 0;
        loseBodyPart(eRand() & 7);
        if (eRand() % 3 == 0)
            loseBodyPart(8);
        dropTreasure(pos, heading, 36.0f, 2.0f, 1.599999905f, 0.5999999642f, 1.399999976f, 0.25f, D_0046FEA0);
        animAddTransitionTo(&animation, bres(this, 8 + (eRand() & 3)), 0.2999999821f, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    case 16:
        break;
    }
    state = st;
    if (st != 0x10) {
        flags64 &= ~0x800LL;
        if (st != 10)
            flags &= ~1;
    }
#undef b
}
#endif

void floorAdd(Point3 pos, short heading, float size, int a, int b);

// States: 1 wanders, 3 chases its enemy (growling), 5 waits for a chance to attack, 6 bites, 8 waits for its attack
// animation, 10 (dying) lays down gore and leaves the run list.
void Spider::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    if (!objectActivationCheck(600))
        return;
    int adv = creatureAdvanceAnimation(1.0f);
    if (radius == 48.0f)
        slideBack(0.5f);
    else
        slideBack(1.0f);
    switch (state) {
    case 0:
        break;
    case 1:
        smartWander();
        break;
    case 3:
        if (adv & 1) {
            if (typeid(*this) == typeid(SmallSpider))
                soundPlaySound((_vagHeader *)resources[14].anim, &pos, 2.0f, 1.0f, 0.0f);
            else
                soundPlaySound((_vagHeader *)resources[14].anim, &pos, 1.0f, 1.0f, 0.0f);
        }
        persue2((GameObject *)enemies.first->object, 300.0f, ((GameObject *)enemies.first->object)->radius + radius,
                0.0f);
        break;
    case 5:
        if (bExitStatePersueIdle())
            setState(3);
        break;
    case 6:
        if (adv & 1)
            soundPlaySound((_vagHeader *)resources[15 + (eRand() & 1)].anim, &pos, 1.0f, 1.0f, 0.0f);
        if (enemies.first) {
            if (adv & 2) {
                if (typeid(*this) == typeid(SmallSpider))
                    produceMeleeDamage(36.0f, statA, statB, statC, 4, 0);
                else
                    produceMeleeDamage(36.0f, statA, statB, statC, 0x10004, 0);
                f100 = (GameObject *)(stunStart + eRand() % 15 + 15);
            }
            if (animation.status & 8)
                turnToFaceEnemy();
        }
        if (!(animation.status & 8))
            f100 = (GameObject *)((int)f100 - 1);
        if ((int)f100 <= 0)
            setState(3);
        break;
    case 8:
        if (!(animation.status & 0x10))
            setState(3);
        break;
    case 10:
        if (kind != 2) {
            if ((adv & 4) && !(flags & 2)) {
                int n = 6;
                if (kind == 1)
                    n = 10;
                if (typeid(*this) == typeid(SmallSpider))
                    floorAdd(pos, eRand(), (float)(int)(eRand() % 10 + 30), n, 1);
                else
                    floorAdd(pos, eRand(), (float)(int)(eRand() % 10 + 50), n, 1);
            }
        }
        if (animation.status & 0x80)
            objectRemoveFromRunList(this);
        break;
    }
}

#ifdef NONMATCHING
void SpiderQueen::setState(int newState)
{
    int st = newState;
    if (setStateProcessing(&st))
        return;
    if (st != 3)
        moveSpeed = 120.0f;
    switch (st) {
    case 0:
        *(int *)((char *)this + 0x100) = stunStart + eRand() % 300 + 120;
        animAddTransitionTo(&animation, bres(this, 11), 0.2999999821f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        animAddTransitionTo(&animation, bres(this, 18), 0.2999999821f, 3);
        break;
    case 3:
        moveSpeed = 120.0f;
        resetRouting();
        animAddTransitionTo(&animation, bres(this, 18), 0.2999999821f, 3);
        break;
    case 5:
        animAddTransitionTo(&animation, bres(this, 11), 0.09999999404f, 3);
        break;
    case 20:
        animAddOneShot(&animation, bres(this, 12), 0.09999999404f, 0.09999999404f, 8);
        *(int *)((char *)this + 0x3C0) = 0;
        break;
    case 19:
        animAddTransitionTo(&animation, bres(this, 11), 0.09999999404f, 3);
        animAddOneShot(&animation, bres(this, 17), 0.09999999404f, 0.09999999404f, 8);
        break;
    case 16:
        animAddOneShot(&animation, bres(this, 13), 0.09999999404f, 0.09999999404f, 8);
        mode = 16;
        *(int *)((char *)this + 0x3C0) = 0;
        break;
    case 17:
        if (enemies.first) {
            GameObject *o = (GameObject *)enemies.first->object;
            if ((short)(iatan2(o->pos.y - pos.y, o->pos.x - pos.x) - heading) > 0)
                animAddOneShot(&animation, bres(this, 14), 0.09999999404f, 0.09999999404f, 8);
            else
                animAddOneShot(&animation, bres(this, 15), 0.09999999404f, 0.09999999404f, 8);
        }
        *(int *)((char *)this + 0x3C0) = 0;
        mode = 17;
        break;
    case 6:
        animAddOneShot(&animation, bres(this, 4), 0.09999999404f, 0.09999999404f, 8);
        mode = 6;
        break;
    case 15:
        animAddOneShot(&animation, bres(this, 6), 0.009999999776f, 0.09999999404f, 8);
        *(int *)((char *)this + 0x3C0) = 0;
        mode = 15;
        break;
    case 18:
        animAddOneShot(&animation, bres(this, 16), 0.009999999776f, 0.09999999404f, 8);
        mode = 18;
        break;
    case 13:
        ((Web *)pad3C8)->reset();
        animAddTransitionTo(&animation, bres(this, 20), 0.09999999404f, 3);
        animAddOneShot(&animation, bres(this, 21), 0.09999999404f, 0.09999999404f, 8);
        *(int *)((char *)this + 0x100) = 0;
        mode = 13;
        break;
    case 14:
        animAddTransitionTo(&animation, bres(this, 20), 0.09999999404f, 3);
        break;
    case 9:
        animAddTransitionTo(&animation, bres(this, 11), 0.09999999404f, 3);
        break;
    case 8:
        if (state == 9 || state == 0x14 || ((state == 6 || state == 0x12) && (animation.status & 8))) {
            st = state;
            break;
        }
        if (enemies.first) {
            Creature *o = (Creature *)enemies.first->object;
            if (o->flags & 0x20)
                o->slideSpeed = 0;
        }
        {
            unsigned short a = hurtDir;
            if ((unsigned short)(a + 0x1FFF) < 0x3FFF)
                animAddOneShot(&animation, bres(this, 7), 0.09999999404f, 0.09999999404f, 0x10);
            else if ((unsigned short)(a - 0x2001) < 0x3FFF)
                animAddOneShot(&animation, bres(this, 10), 0.09999999404f, 0.09999999404f, 0x10);
            else if ((short)a < -0x2000 && (short)a >= -0x5FFF)
                animAddOneShot(&animation, bres(this, 9), 0.09999999404f, 0.09999999404f, 0x10);
            else
                animAddOneShot(&animation, bres(this, 8), 0.09999999404f, 0.09999999404f, 0x10);
        }
        break;
    case 10: {
        radius = 65.0f;
        Point3 off;
        off.x = icos(heading) * 60.0f;
        off.y = isin(heading) * 60.0f;
        off.z = 0;
        Point3 at;
        at.x = pos.x + off.x;
        at.y = pos.y + off.y;
        at.z = pos.z;
        dropTreasure(at, heading, 36.0f, 1.0f, 6.0f, 1.0f, 6.0f, 1.0f, D_0046FEA0);
        flags &= ~1;
        animAddTransitionTo(&animation, bres(this, 5), 0.2999999821f, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    }
    }
    state = st;
}
#endif

#ifdef NONMATCHING
// NONMATCHING rough draft: the strand from `a` to `b`, `n` points either on a perpendicular fan or on the shadow points
// of the creature it is stuck to, each drawn with P_Line; then `five` shorter jittered lines per point.
void DrawWebSplay(Point3 a, int i, Point3 b, int life, int n, int five, float scale, GameObject *obj,
                  _modelHeader *model, AnimationState *anim)
{
    if (!i && !life)
        return;
    if (!n)
        return;
    Point3 dir;
    if (n > 1) {
        Point3 d = b - a;
        dir.x = -d.y;
        dir.y = d.x;
        dir.z = d.z;
        float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        float k = scale / (float)(n - 1);
        dir.x = dir.x * inv * k;
        dir.y = dir.y * inv * k;
        dir.z = dir.z * inv * k;
    }
    int pts = 0;
    unsigned seed = (unsigned)obj;
    if (obj && model)
        pts = modelGetNmShadowPoints(model);
    Point3 cur, prev;
    for (int j = 0; j < n; j++) {
        if (obj && pts) {
            Point3 at = ((Creature *)obj)->pos;
            modelGetShadowPos(model, anim, at, 0, (seed >> 16) % pts, &cur, 0, 0, 1.0f);
            seed = seed * 0x19660D + 0x3C6EF35F;
        } else {
            float m = (float)((j + 1) / 2);
            float sgn = (j & 1) ? 1.0f : -1.0f;
            Point3 off;
            off.x = dir.x * m * sgn;
            off.y = dir.y * m * sgn;
            off.z = dir.z * m * sgn;
            cur.x = b.x + off.x;
            cur.y = b.y + off.y;
            cur.z = b.z + off.z;
        }
        Point3 link = cur;
        if (j == 0)
            prev = cur;
        P_Line(a, cur, 255, 255, 255, (unsigned char)i, 255, 255, 255, (unsigned char)life, 0.0f);
        if (j && five) {
            Point3 s = cur - a;
            Point3 t = prev - a;
            float k = 1.0f / (float)five;
            s = s * k;
            t = t * k;
            Point3 p = cur, q = prev;
            for (int m = five; m > 0; m--) {
                p = p - s * 0.25f;
                q = q - t * 0.25f;
                int al = ((i < life ? i : life) >> 2) & 0xFF;
                P_Line(p, q, 255, 255, 255, (unsigned char)al, 255, 255, 255, 255, 0.0f);
            }
        }
        prev = link;
    }
}
#endif

#ifdef NONMATCHING
// Casts a ray from the trap toward its far end, stopping the web on the first creature it meets (not spiders), then
// drags the middle/end points, ticks the timers and deletes the trap when it has run out.
// NONMATCHING rough draft.
void WebTrap::msg_run()
{
    if (!f4C) {
        Point3 from;
        from.x = pos.x;
        from.y = pos.y;
        from.z = pos.z + 24.0f;
        Point3 dir;
        dir.x = f54.x - pos.x;
        dir.y = f54.y - pos.y;
        dir.z = f54.z - pos.z;
        GameObject *hit = this;
        do {
            float t = worldHitscanWithObjects(world, from, dir, 1200.0f, hit, &hit, 0, 0);
            if (hit && (hit->flags & 0x60)) {
                if (!(typeid(*hit) == typeid(BlackWidow)) && !(typeid(*hit) == typeid(SpiderQueen))) {
                    Point3 off;
                    off.x = dir.x * t;
                    off.y = dir.y * t;
                    off.z = dir.z * t;
                    *(int *)&f4C = 1;
                    Point3 at;
                    at.x = pos.x + off.x;
                    at.y = pos.y + off.y;
                    at.z = pos.z + off.z;
                    f60 = at;
                    f98 = 4;
                    listOnewayLink(&f88, (ListHead *)hit, hit);
                    hit = 0;
                }
            }
            Point3 step;
            step.x = dir.x * t;
            step.y = dir.y * t;
            step.z = dir.z * t;
            Point3 np;
            np.x = from.x + step.x;
            np.y = from.y + step.y;
            np.z = from.z + step.z;
            from = np;
            dir.x = f54.x - from.x;
            dir.y = f54.y - from.y;
            dir.z = f54.z - from.z;
        } while (hit);
    }
    if (f4C || f88.first) {
        if (!f88.first) {
            f50 = 0;
        } else {
            Creature *c = (Creature *)f88.first->object;
            if (f9C < c->radius)
                f9C = f9C + 0.5f;
            if ((signed char)f84 == 0x32 && (c->flags & 0x20)) {
                float dx = c->pos.x - f60.x;
                float dy = c->pos.y - f60.y;
                c->slideSpeed = (dx * dx + dy * dy) * 3.0f;
                ((Creature *)f88.first->object)->hurtDir = -0x4000 - iatan2(dx, c->pos.y - f60.y);
            } else if ((signed char)f84 == 0x31) {
                if (c->flags & 0x20)
                    c->slideSpeed = 0;
            }
            if (f94 < frameNm) {
                Creature *d = (Creature *)f88.first->object;
                if ((d->flags & 0x40) && *(int *)((char *)d + 0x578) == 1) {
                    if (f98 < 2)
                        f50 = 0;
                    else
                        f98 = f98 - 1;
                    f94 = frameNm + 0x11;
                }
            }
        }
    }
    if (frameNm < f50 || f50 == -1) {
        if (f4C && f88.first) {
            f6C = ((GameObject *)f88.first->object)->pos;
        } else {
            Point3 sum;
            sum.x = pos.x + f54.x;
            sum.y = pos.y + f54.y;
            sum.z = pos.z + f54.z;
            f6C.x = sum.x * 0.5f;
            f6C.y = sum.y * 0.5f;
            f6C.z = sum.z * 0.5f;
        }
        f78 = f6C;
    } else {
        Point3 d;
        d.x = f6C.x - pos.x;
        d.y = f6C.y - pos.y;
        d.z = f6C.z - pos.z;
        float inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        d.x = d.x * inv * 900.0f;
        d.y = d.y * inv * 900.0f;
        d.z = d.z * inv * 900.0f;
        f6C.x = f6C.x - d.x * 0.8f;
        f6C.y = f6C.y - d.y * 0.8f;
        f6C.z = f6C.z - d.z * 0.8f;
        Point3 e;
        e.x = f78.x - f54.x;
        e.y = f78.y - f54.y;
        e.z = f78.z - f54.z;
        inv = 1.0f / sqrtf(e.x * e.x + e.y * e.y + e.z * e.z);
        e.x = e.x * inv * 900.0f;
        e.y = e.y * inv * 900.0f;
        e.z = e.z * inv * 900.0f;
        f78.x = f78.x - e.x * 0.8f;
        f78.y = f78.y - e.y * 0.8f;
        f78.z = f78.z - e.z * 0.8f;
    }
    if ((signed char)f84 > 0)
        f84 = f84 - 1;
    if (frameNm >= f50 && f50 != -1) {
        if (f90 <= 0)
            f90 = 0;
        else
            f90 = f90 - 2;
    } else {
        f84 = 0x32;
        if (f90 < 0x46)
            f90 = f90 + 2;
    }
    if ((signed char)f84 <= 0)
        delete this;
}
#endif
