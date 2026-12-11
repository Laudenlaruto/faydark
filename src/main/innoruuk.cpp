// Unit main/Innoruuk.
#include "innoruuk.h"
#include "vec.h"
#ifdef NONMATCHING
#include "net.h"
#endif

void modelSetRelightAttachment(Point3 pos);
void modelDrawAttachment(_modelHeader *model, _texture *tex, int flags, _modelHeader *parent, _drawRecord *rec,
                         unsigned long mask, int a, int b);
void modelResetOptionalParams();

// Draws it; while f3C0 is set its second model goes on it, relit with its own ambient offset.
void Innoruuk::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C0) {
        modelSetRelightAttachment(pos);
        lightSetAmbientOffset(glow);
        modelDrawAttachment((_modelHeader *)resources[0x15].anim, (_texture *)resources[0x16].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
        lightResetOptionalParams();
        modelResetOptionalParams();
    }
}

// Whether the shock already went through `o`.
int HateProjectile::alreadyChained(GameObject *o)
{
    for (__listNode *n = chain.first; n; n = n->next) {
        if (n->object == o)
            return 1;
    }
    return 0;
}

void lightAdd(Light *l);
void objectAddToRunList(GameObject *o);
short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
void P_ExtendTrail(int id, Point3 p);

#ifdef NONMATCHING
void P_SetTrailWidth(int id, int width);
void lightUpdatePosition(Light *l);
// A hate soul for 600 frames: in its first 15 its trail widens; afterwards it turns 500..999 per frame (the other way when
// fA0 is set) and drifts on a circle of 540 at height 50. Moves by dir and extends its trail with a point spiralling round
// the direction of travel.
// match.py: aligned 143/263 (size 0x424 vs 0x3d4). Left: retail shares one copy tail for the two eRand branches
// (separate Point3 temps, one pointer in s0); ours copies dir in each branch.
void HateSoul::msg_run()
{
    int age = frameNm - f54;
    if (age < 15) {
        P_SetTrailWidth(fA8, (int)((float)age * 0.06666666269f * 700.0f + 35.0f));
        dir = Point3(icos(heading) * 540.0f, isin(heading) * 540.0f, 50.0f);
    } else {
        if (fA0 == 0) {
            heading += eRand() % 500 + 500;
            dir = Point3(icos(heading) * 540.0f, isin(heading) * 540.0f, 50.0f);
        } else {
            heading -= eRand() % 500 + 500;
            dir = Point3(icos(heading) * 540.0f, isin(heading) * 540.0f, 50.0f);
        }
    }
    move(dir);
    float r = 0.7539999485f;
    Point3 side(dir.y, -dir.x, 0.0f);
    Point3 up(0.0f, 0.0f, 1.0f);
    float inv = 1.0f / sqrtf(side.x * side.x + side.y * side.y + side.z * side.z);
    side = side * inv;
    side = side * (icos(frameNm * 0x1AE0) * r);
    up = up * (isin(frameNm * 0x1AE0) * r);
    Point3 at = side + up;
    at += pos;
    P_ExtendTrail(fA8, at);
    if (fA4) {
        light.x = pos.x;
        light.y = pos.y;
        light.z = pos.z;
        lightUpdatePosition(&light);
    }
    if (frameNm - f54 >= 601)
        delete this;
}
#endif

#ifdef NONMATCHING
// match.py: aligned 108/127 (size 0x1f4 vs 0x1fc). Same as LostSoul: retail keeps 0.0f in $f20 across the base constructor
// call for the worldDirW and radius stores; ours stores `zero` directly, so the whole store schedule differs.
// A hate soul: an orange glow that drifts along; half of them keep the light off at first (fA0 = 1 with fA4 = 0).
HateSoul::HateSoul(Point3 pos, Point3 dir, int h, int unused, int a) : Projectile(pos, 0, 0)
{
    float zero = 0.0f;
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 at = pos;
    *(Point3 *)&l->x = at;
    l->radius = 120.0f;
    l->intensity = 6.944443885e-05f;
    l->colR = 200;
    l->colG = 30;
    l->colB = 0;
    l->f10 = -32;
    l->worldRadius = 120.0f;
    l->worldDirZ = 6.944443885e-05f;
    l->worldCol[0] = 200;
    l->worldCol[1] = 30;
    l->worldCol[2] = 0;
    l->worldCol[3] = -32;
    l->worldDirW = radius = zero;
    l->mode = 0;
    lightAdd(l);
    heading = h;
    this->dir = dir;
    fA0 = eRand() & 1;
    fA4 = a;
    flags |= 0x4003;
    f54 = frameNm;
    objectAddToRunList(this);
    fA8 = P_StartTrail(8, 35, 0.3219999969f, 4, 135, 100, 171, 255);
    P_ExtendTrail(fA8, this->pos);
    if (fA0 == 1 && fA4 == 0)
        lightDeactivate(l);
}
#endif

#ifdef NONMATCHING
// match.py: 73/93 identical, aligned 79/93. Left: the order of the Light field stores (the scheduler interleaves the
// halfword and float stores differently) and the registers of the position temporary (a2 for us, a1 in retail).
// A beam of hate light from `from`: a purple-red glow that follows it for three seconds, linked to the creature it is aimed at.
HateBeam::HateBeam(int a, Point3 from, Point3 to, Creature *target, Skill *skill) : GameObject(from, 0, 0)
{
    Point3 p = from;
    ListHead *list = &segments;
    Light *l = &light;
    list->first = 0;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = p;
    l->worldCol[0] = 115;
    l->colR = 115;
    l->worldRadius = 156.0f;
    l->worldDirZ = 4.109138536e-05f;
    l->worldCol[1] = 10;
    l->worldCol[3] = -32;
    l->radius = 156.0f;
    l->intensity = 4.109138536e-05f;
    l->worldDirW = 0.0f;
    l->colG = 10;
    l->colB = 0;
    l->f10 = -32;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    f_A8 = a;
    flags |= 0x421B;
    if (target)
        listOnewayLink(list, (ListHead *)target, target);
    this->skill = skill;
    endFrame = frameNm + 180;
    objectAddToRunList(this);
}
#endif

#ifdef NONMATCHING
// match.py: aligned 161/206 (size equal, 0x338). Left: register assignment (retail keeps model in s5, the index in s4 and
// hoists &q, &v and &d but not &p) and the x-first schedule of the position adds.
extern ParticleDef disintoInnoruukParticle;
static inline void pointAddTo(Point3 *a, const Point3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}
// He falls apart: sprays particles from the points of his model (as many as the cube of the point's scale allows), pushed by `push` along the heading.
void Innoruuk::deathEffect(GameObject *o, _modelHeader *model, AnimationState *anim, Point3 at, short heading, float scale,
                           float push)
{
    if (model) {
        if (o)
            o->flags |= 2;
        float acc = 0.0f;
        int n = modelGetNmShadowPoints(model) / 2;
        for (int i = 0; i < n; i++) {
            Point3 p;
            float s;
            modelGetShadowPos(model, anim, at, heading, i, &p, &s, 0, scale);
            acc += s * s * s;
            while (acc > 0.0f) {
                acc -= 7.499999609e+12f;
                float r = s * 9.999999747e-06f * 15.34999943f;
                Point3 q;
                float ra = (float)(int)eRand();
                float rb = (float)(int)eRand();
                float rc = (float)(int)eRand();
                q.x = (ra * 1.52587890625e-05f - 0.5f) * r;
                q.y = (rb * 1.52587890625e-05f - 0.5f) * r;
                q.z = (rc * 1.52587890625e-05f - 0.5f) * r;
                pointAddTo(&q, &p);
                Point3 v;
                float rd = (float)(int)eRand();
                float re = (float)(int)eRand();
                float rf = (float)(int)eRand();
                v.x = rd * 1.52587890625e-05f * 4.139999866f;
                v.y = re * 1.52587890625e-05f * 4.139999866f;
                v.z = rf * 1.52587890625e-05f * 4.139999866f;
                if (push != 0.0f) {
                    Point3 d;
                    d.x = icos(heading) * push;
                    d.z = 0.0f;
                    d.y = isin(heading) * push;
                    pointAddTo(&q, &d);
                }
                P_AddParticle(&disintoInnoruukParticle, &q, &v, (float)(int)eRand() * 1.52587890625e-05f * 0.3999999762f);
            }
        }
    }
}
#endif

HateBeam::~HateBeam() {}

#ifdef NONMATCHING
// match.py: aligned 92/113 (size 0x1c0 vs 0x1c4). Left: the order of the Light field stores, where the 156.0f literal is
// loaded, and the store schedule after lightAdd.
extern char D_00485278[];   // "fx.lmp"
extern char D_0046EF48[];   // "spel_ew_shock.anm"
// A shock of hate: a purple-red glow that is linked to the object it came from, with four jumps to make.
HateProjectile::HateProjectile(Point3 pos, short h, GameObject *parent, Skill *skill, int a, AnimationHeader *anim)
    : GameObject(pos, 0, 0)
{
    Point3 p = pos;
    Light *l = &light;
    candidates.first = 0;
    chain.first = 0;
    l->castsFloorLight = 0;
    *(Point3 *)&l->x = p;
    l->worldDirZ = 4.109138536e-05f;
    l->worldRadius = 156.0f;
    l->worldCol[0] = 115;
    l->worldCol[1] = 15;
    l->radius = 156.0f;
    l->intensity = 4.109138536e-05f;
    l->worldCol[3] = -32;
    l->colR = 115;
    l->colG = 15;
    l->worldDirW = 0.0f;
    l->colB = 0;
    l->f10 = -32;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    hits.first = 0;
    this->anim = anim;
    flags |= 1;
    heading = h;
    endFrame = frameNm;
    this->skill = skill;
    radius = 24.0f;
    f180 = a;
    if (parent)
        listOnewayLink(&hits, (ListHead *)parent, parent);
    maxChain = 4;
    f5C = 350;
    objectAddToRunList(this);
    f181 = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485278, D_0046EF48), this, 1.0f);
}
#endif

// Links the nearest object (in the plane) inside its range that the shock has not been through yet; with jumps left it
// goes on from there and again from where it was.
void HateProjectile::buildShockChainList(Point3 *from)
{
    if (maxChain && chainCount == maxChain)
        return;
    float bestDist = 99980000.0f;
    GameObject *best = 0;
    for (__listNode *n = candidates.first; n; n = n->next) {
        GameObject *o = (GameObject *)n->object;
        if (o && !(o->flags & 8)) {
            Point3 *p = &o->pos;
            float dx = p->x - from->x;
            float dy = p->y - from->y;
            float d = dx * dx + dy * dy;
            if (d < range && d < bestDist && !alreadyChained(o)) {
                bestDist = d;
                best = o;
            }
        }
    }
    if (best) {
        listOnewayLink(&chain, &best->list00, best);
        if (maxChain) {
            chainCount++;
            buildShockChainList(&best->pos);
            buildShockChainList(from);
        }
    }
}

// The chained shock's glow: fades in over the last 180 frames before its end frame, pulsing with the frame counter.
void HateProjectile::msg_draw()
{
    float k = (float)(endFrame - frameNm + 180) * 0.03333333135f;
    if (k > 1.0f)
        k = 1.0f;
    float s = isin((frameNm % 32768) * 0xA8D);
    float a = k * 10000.0f;
    P_FaceSprite(pos, 0.0f, (float)(int)(a + s * (float)(int)(a * 0.25f)), 0x50, 0, 0, (int)(k * 128.0f), haloTexture5,
                 (short)(frameNm << 10), 1);
}

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts him on the boss meter and starts his music.
void Innoruuk::msg_trigger(int id)
{
    strcpy(bossMeterName, "Innoruuk");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    soundStartMusic("mx_boss_act5_innoruuk_l.vag", 0x103);
}

// The meter follows his hit points.
void Innoruuk::msg_hurt(float damage, GameObject *from, int kind)
{
    if (f3D8 == 0) {
        Creature::msg_hurt(damage, from, kind);
        bossMeterCurrent = (int)hitPoints;
    }
}

// Creature::updateEnemy without the confusion branch and the distance checks: keeps the current enemy (or whoever hurt him
// while the attacker is inside 0.707 of his home radius) and otherwise picks the best enemy near home.
void Innoruuk::updateEnemy()
{
    if (processing)
        return;
    GameObject *target = 0;
    if (enemies.first) {
        if (isEnemy(firstEnemy()))
            target = firstEnemy();
    }
    if (!target) {
        if (hurtBy.first) {
            if (isEnemy((GameObject *)hurtBy.first->object)) {
                GameObject *h = (GameObject *)hurtBy.first->object;
                float homeDist = distSq(&home, &h->pos);
                if (homeRadius * homeRadius * 0.7069999576f < homeDist)
                    target = h;
            }
        }
    }
    if (!target || !((stunStart ^ frameSlot) & 0x1F)) {
        GameObject *list[128];
        Point3 lo, hi;
        float reach = homeRadius * 0.7069999576f;
        Point3 *plo = &lo, *phi = &hi;
        plo->x = home.x - reach;
        lo.y = home.y - reach;
        lo.z = home.z - reach;
        phi->x = home.x + reach;
        hi.y = home.y + reach;
        hi.z = home.z + reach;
        int bestScore = 0;
        objectFindInBox(lo, hi, list, 128);
        float bestDist = homeRadius * homeRadius;
        for (int i = 0; list[i]; i++) {
            int score = isEnemy(list[i]);
            if (score) {
                GameObject *o = list[i];
                float dist = distSq(&pos, &o->pos);
                if (dist < bestDist)
                    score++;
                if (hurtBy.first && o == (GameObject *)hurtBy.first->object)
                    score++;
                if (enemies.first && o == (GameObject *)enemies.first->object)
                    score++;
                int better = 0;
                if (bestScore < score || (score == bestScore && dist < bestDist))
                    better = 1;
                if (better) {
                    target = list[i];
                    bestDist = dist;
                    bestScore = score;
                }
            }
        }
    }
    if (!target || (enemies.first && enemies.first->object != target)) {
        listDestroy(&enemies);
        enemies.first = 0;
    }
    if (target && !enemies.first)
        listOnewayLink(&enemies, &target->list00, target);
}

#ifdef NONMATCHING
extern GameObject::resourceMap innoruukResourceMap[];
extern char levelName[];
extern int frameNm;
void lightAdd(Light *l);
void objectAddToSlowRunList(GameObject *o);
extern "C" int strcmp(const char *, const char *);

// match.py: aligned 263/332 (size 0x52c vs 0x544). Left: retail schedules the Light stores and the constant loads
// differently (the 1/0 division is hoisted ahead of the pos copy). Fields without a name in the headers go through offsets.
Innoruuk::Innoruuk(Point3 pos, short h, char **tags) : Creature(pos, h, innoruukResourceMap, 10.0f, tags)
{
    char *b = (char *)this;
    *(int *)(b + 0x3DC) = 0;
    Light *l = (Light *)(b + 0x3F8);
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&l->x = p;
    l->colR = 0x73;
    l->worldCol[0] = 0x73;
    l->worldDirW = 0.6999999881f;
    l->worldDirZ = 1.0f / 0.0f;
    l->worldCol[1] = 0xF;
    l->worldCol[3] = -0x20;
    l->radius = 0.0f;
    l->worldRadius = 0.0f;
    l->intensity = 1.0f / 0.0f;
    l->colG = 0xF;
    l->colB = 0;
    l->f10 = -0x20;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    char *c = b + 0x478;
    short *sp = (short *)(b + 0x4B4);
    int n = 3;
    do {
        n--;
        *sp = -1;
        sp -= 4;
    } while (n >= 0);
    c[0x21] = -1;
    c[0x20] = -1;
    int off = 0x10;
    int m = 3;
    do {
        short *q = (short *)(c + 8 + off);
        m--;
        *(short *)(c + off) = 0;
        off += 2;
        *q = 0;
    } while (m >= 0);
    c29 = 0x32;
    c28 = 0x32;
    flags64 |= 0x1030040400LL;
    turnSpeed = 1.199999928f;
    radius = 30.0f;
    createdFrame = frameNm;
    *(int *)(b + 0x4C0) = -1;
    f58[0] = 0.3999999762f;
    f58[4] = 0.349999994f;
    speedScale = 2.0f;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f100 = 0;
    f58[3] = 0.3999999762f;
    f58[2] = 0.3999999762f;
    f58[1] = 0.349999994f;
    f3C0 = 1;
    *(int *)(b + 0x3C4) = 0;
    *(int *)(b + 0x3C8) = 0;
    *(int *)(b + 0x3CC) = 0;
    *(int *)(b + 0x3D0) = 0;
    *(int *)(b + 0x3D4) = 0;
    *(int *)(b + 0x3EC) = 0;
    *(int *)(b + 0x434) = 0;
    if (findTagInt("invulnerable", 0)) {
        setParameters(100.0f, 100.0f, 4.0f, 4.199999809f, 3.0f, 1);
        f3D8 = 1;
    } else {
        setParameters(60.0f, 2.399999857f, 4.0f, 4.199999809f, 10.5f, 1);
        f3D8 = 0;
    }
    if (strcmp(levelName + 0x51, "hatecut") == 0)
        f3C0 = 0;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[1].anim, 1);
    setAnimEventFlags(0xA, 0.2999999821f, 1, 0.6999999881f, 1, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, 1.049999952f, 1, 0.7999999523f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(9, 0.9499999881f, 1, 0.7999999523f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(3, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.09999999404f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, 0.09999999404f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 0.09999999404f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 1.0f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.1999999881f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x11, 0.3999999762f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xC, 0.6999999881f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2999999821f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    objectAddToSlowRunList(this);
    finishConstruction();
}

extern char D_0046EBB0[];   // "innoruuk.lmp"
extern char D_0046EC80[];   // "hitreact1.anm"
void coreStartSwitchScene(int scene);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animGlobalSync(AnimationState *a);
class Camera;
extern Camera *gameCam;
void soundStopSound(int id);

static inline AnimationHeader *ires(Innoruuk *c, int i)
{
    return (AnimationHeader *)c->resources[i].anim;
}

// match.py: aligned 421/431 (size equal, 0x6bc). Left: case 8 (the attack pick) schedules its state reads and the
// two 0.1f loads differently. The states are the jump table's: 0 and 5 stand idle, 1 walks to a new spot, 3 moves, 6 and
// 17..21 are the attacks, 8 picks one, 10 is the death. Fields without a name go through offsets.
void Innoruuk::setState(int newState)
{
    char *b = (char *)this;
    int st = newState;
    if (setStateProcessing(&st))
        return;
    switch (st) {
    case 0:
        *(int *)(b + 0x100) = stunStart + eRand() % 120;
        if (f3C0)
            animAddTransitionTo(&animation, ires(this, 14), 0.09999999404f, 3);
        else
            animAddTransitionTo(&animation, ires(this, 15), 0.09999999404f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(200);
        *(int *)(b + 0x100) = stunStart + eRand() % 120 + 300;
        if (f3C0)
            animAddTransitionTo(&animation, ires(this, 20), 0.2999999821f, 0x803);
        else
            animAddTransitionTo(&animation, ires(this, 19), 0.2999999821f, 0x803);
        animGlobalSync(&animation);
        break;
    case 3:
        if (f3C0)
            animAddTransitionTo(&animation, ires(this, 20), 0.09999999404f, 0x803);
        else
            animAddTransitionTo(&animation, ires(this, 19), 0.09999999404f, 0x803);
        break;
    case 5:
        if (f3C0)
            animAddTransitionTo(&animation, ires(this, 14), 0.09999999404f, 3);
        else
            animAddTransitionTo(&animation, ires(this, 15), 0.09999999404f, 3);
        break;
    case 6: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 10), t, t, 0x808);
        break;
    }
    case 21: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 11), t, t, 0x808);
        break;
    }
    case 17: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 9), t, t, 0x4008);
        break;
    }
    case 18: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 17), t, t, 0x808);
        break;
    }
    case 14:
        animAddTransitionTo(&animation, *(AnimationHeader **)((char *)resources + 0x34 + eRand() % 3 * 8), 0.09999999404f, 3);
        *(int *)(b + 0x100) = stunStart + 300;
        break;
    case 15: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 15), t, 3);
        animAddOneShot(&animation, ires(this, 16), t, t, 8);
        break;
    }
    case 16: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 3), t, t, 8);
        break;
    }
    case 19: {
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 14), t, 3);
        animAddOneShot(&animation, ires(this, 12), t, t, 8);
        break;
    }
    case 20: {
        soundPlaySequence(ires(this, 27), this, 1.0f);
        float t = 0.09999999404f;
        animAddTransitionTo(&animation, ires(this, 15), t, 3);
        animAddOneShot(&animation, ires(this, 12), t, t, 8);
        break;
    }
    case 8:
        *(int *)(b + 0x3CC) = 0;
        *(int *)(b + 0x3D0) = 0;
        *(int *)(b + 0x3C8) = 0;
        if (eRand() % 100 < 31 && f3C0) {
            if (state == 0x13) {
                if (eRand() % 100 < 50) {
                    animAddOneShot(&animation, ires(this, 5), 0.09999999404f, 0.09999999404f, 0x10);
                    *(int *)(b + 0x3C4) = 1;
                    break;
                }
            }
            if (state == 0x14) {
                st = state;
            } else if (f3C0 && eRand() % 100 < 20) {
                animAddOneShot(&animation, ires(this, 5), 0.09999999404f, 0.09999999404f, 0x10);
                *(int *)(b + 0x3C4) = 1;
                *(int *)(b + 0x3E4) = stunStart + 0xE10;
            } else {
                animAddOneShot(&animation, ires(this, 13), 0.09999999404f, 0.09999999404f, 0x10);
            }
        } else {
            st = state;
        }
        break;
    case 10: {
        float one = 1.0f;
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_0046EBB0, D_0046EC80), this, one);
        coreStartSwitchScene(10);
        gameCam->Push();
        gameCam->SetMode(2);
        flags64 |= 0x10000000LL;
        *(int *)(b + 0x3E8) = stunStart;
        *(int *)(b + 0x3CC) = 0;
        *(int *)(b + 0x3D0) = 0;
        *(int *)(b + 0x3C8) = 0;
        dropTreasure(pos, heading, 36.0f, one, 10.0f, one, 6.0f, one, 0);
        animAddTransitionTo(&animation, ires(this, 4), 0.2999999821f, 7);
        vfnC0();
        break;
    }
    }
    if (state == 0xF && st != 0xF) {
        soundStopSound(*(int *)(b + 0x4C0));
        *(int *)(b + 0x4C0) = -1;
    }
    state = st;
}
#endif
