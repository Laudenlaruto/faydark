// Unit main/Innoruuk.
#include "innoruuk.h"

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
