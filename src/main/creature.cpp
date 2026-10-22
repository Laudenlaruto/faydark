#include "creature.h"

void Creature::initMiniboss()
{
    miniboss = 1;
}

const char *Creature::getMinibossName()
{
    return D_00460750;
}

void creatureGetParams()
{
}

int Creature::setStateProcessing(int *state)
{
    if (processing) {
        if (*state == 1)
            return 1;
    }
    if (*state == 3 && !bExitStatePersueIdle())
        *state = 5;
    return 0;
}

void Creature::move(Point3 delta)
{
    genericMove(delta, 0);
}

int Creature::turnToFaceEnemy()
{
    if (enemies.first)
        turnToFace(0, enemies.first->object->pos);
    return 0;
}

#ifdef NONMATCHING
// 13/105: layout is right (d, b3, a, e at 0x10..0x40; short col[4] at 0) but register use differs
// (retail keeps `secondary` in s3 and the az cosine in f20, float zero in f21).
void setDirLight(short az, short el, short r, short g, short b, float flicker, bool secondary)
{
    short col[4];
    col[0] = r;
    col[1] = g;
    col[2] = b;
    col[3] = 0;
    float f = 1.0f - flicker * ef1Noise(frameNm * 16 + 0x7EFE41);
    col[0] = (int)(col[0] * f);
    col[2] = (int)(col[2] * f);
    col[1] = (int)(col[1] * f);
    float zero = 0;
    Point3 d;
    Point3 b3;
    Point3 a;
    Point3 e;
    Point3 *pa = &a;
    Point3 *pb = &b3;
    Point3 *pe = &e;
    pa->x = icos(az);
    a.y = isin(az);
    a.z = zero;
    float c = icos(el);
    pb->x = pa->x * c;
    b3.y = a.y * c;
    b3.z = a.z * c;
    pe->x = zero;
    e.y = zero;
    e.z = isin(el);
    d.x = pb->x + pe->x;
    d.y = b3.y;
    d.z = b3.z + e.z;
    if (secondary)
        lightSetSecondaryDirectional(d, col);
    else
        lightSetPrimaryDirectional(d, col);
}
#endif

#ifdef NONMATCHING
// 34/93: same instructions, but retail keeps -maxTurn in a3 and turnVel in a1 (untruncated) and
// evaluates sqrtf(D_0047FB98) after the first cvt.s.w; ours allocates v0/v1/a0 differently.
int Creature::turnToFace(int what, Point3 target)
{
    int maxTurn = (int)(turnSpeed * D_0047FB90);
    float dy = target.y - pos.y;
    float dx = target.x - pos.x;
    int ang = iatan2(dy, dx);
    if (what == 1)
        ang += 0x8000;
    int t = (unsigned short)turnVel;
    short diff = ang - heading;
    t += (int)(diff * D_0047FB94);
    t -= (int)(sqrtf(D_0047FB98) * (short)t);
    turnVel = t;
    if ((short)t > maxTurn)
        turnVel = maxTurn;
    else if ((short)t < -maxTurn)
        turnVel = -maxTurn;
    if ((unsigned char)(slowPct - 1) < 60)
        heading += (int)(turnVel * ((60 - slowPct) * D_0047FB9C));
    else
        heading += turnVel;
}
#endif

void Creature::death()
{
    char *script = findTagString((char *)D_00460798, 0);
    char *drop;
    if (script)
        scriptStart(script);
    drop = findTagString((char *)D_004607A8, 0);
    if (drop)
        item::dropItem(pos, drop);
    if (flags & 2) {
        flags |= 0x4000;
        animSetToEnd((AnimationState *)animation);
        objectAddToDeleteList(this);
    }
}

void Creature::charm(int duration)
{
    if (flags & 0x20) {
        charmTimer = duration;
        listDestroy(&enemies);
        enemies.first = 0;
    }
}

void Creature::stun(int duration)
{
    if (state != 10) {
        this->stunEnd = stunStart + duration;
        vfn21(9);
    }
}

void Creature::confuse(int duration)
{
    confuseTimer = duration;
    listDestroy(&enemies);
    enemies.first = 0;
}

int Creature::enemyInZone(float radius, short zone)
{
    if (enemies.first)
        return objectInZone(enemies.first->object, radius, zone) != 0;
    return 0;
}

int Creature::bFarFromHome()
{
    Point3 *p = &pos;
    Point3 *h = &home;
    float dx = p->x - h->x;
    float dy = p->y - h->y;
    float dz = p->z - h->z;
    if (homeRadius * homeRadius < dx * dx + dy * dy + dz * dz)
        return 1;
    return 0;
}

#ifdef NONMATCHING
// Retail computes `flags & 0x40` before `flags & 0x20` and tests 0x20 first; ours tests in source order
// (or merges both into one andi 0x60). Locals, nesting and ordering all tried.
void sleepMonster(GameObject *o)
{
    Creature *c = (Creature *)o;
    int f = c->flags;
    int sleeping = f & 0x40;
    int charmable = f & 0x20;
    if (charmable) {
        if (!sleeping) {
            if (!c->processing) {
                c->processing = (unsigned char)c->processing | 0x10;
                if (c->state != 10)
                    c->vfn21(0);
                listDestroy(&c->enemies);
            }
        }
    }
}

void wakeMonster(GameObject *o)
{
    Creature *c = (Creature *)o;
    int f = c->flags;
    int sleeping = f & 0x40;
    if ((f & 0x20) && !sleeping)
        c->processing = (unsigned char)c->processing & 0xEF;
}
#endif

void Creature::setAnimEventFlags(int anim, float t0, int f0, float t1, int f1, float t2, int f2, float t3,
                                 int f3)
{
    resources[anim].anim->events[0].time = t0;
    resources[anim].anim->events[0].flags = f0;
    resources[anim].anim->events[1].time = t1;
    resources[anim].anim->events[1].flags = f1;
    resources[anim].anim->events[2].time = t2;
    resources[anim].anim->events[2].flags = f2;
    resources[anim].anim->events[3].time = t3;
    resources[anim].anim->events[3].flags = f3;
}

void Creature::setAnimEventFlagsResMap(resourceMap *map, int anim, float t0, int f0, float t1, int f1,
                                       float t2, int f2, float t3, int f3)
{
    map[anim].anim->events[0].time = t0;
    map[anim].anim->events[0].flags = f0;
    map[anim].anim->events[1].time = t1;
    map[anim].anim->events[1].flags = f1;
    map[anim].anim->events[2].time = t2;
    map[anim].anim->events[2].flags = f2;
    map[anim].anim->events[3].time = t3;
    map[anim].anim->events[3].flags = f3;
}

int Creature::steerAndRouteToEnemy()
{
    if (!enemies.first)
        vfn21(0);
    else
        return steerAndRouteToPosition(enemies.first->object->pos);
}

int Creature::smartWander()
{
    if (steerAndRouteToPosition(wanderTarget))
        vfn21(0);
    if (routeCount >= 4) {
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        return 0;
    }
    return 1;
}

void Creature::msg_moveCollision(GameObject **others)
{
    while (*others)
        others++;
}

void Creature::msg_trigger(int id)
{
    if (hasDialog) {
        if (findTagString((char *)D_00460850, 0)) {
            if (!DLG_SetMutex())
                scriptStart(findTagString((char *)D_00460850, 0));
        }
    }
}

void Creature::setActiveChunks()
{
    if (getModel())
        activeChunks = modelGetActiveChunks(getModel(), chunkSet);
}

void Creature::plotRoute(Point3 target, float closeRadius, float shootRadius, int mode)
{
    if (mode == 1)
        worldPlotRouteCantShoot(world, pos, target, shootRadius, this, (RouteBuffer *)route, 16);
    else if (shootRadius != 0)
        worldPlotRouteCanShoot(world, pos, target, shootRadius, this, (RouteBuffer *)route, 16);
    else
        worldPlotRouteCloseTo(world, pos, target, closeRadius, this, (RouteBuffer *)route, 16);
    routeIndex = 16;
}

Spell *Creature::checkIfSpellIsRunning(const type_info &t)
{
    ListNode *n;
    for (n = spells.first; n; n = n->next) {
        if (n->object && typeid(*(Spell *)n->object) == t)
            return (Spell *)n->object;
    }
    return 0;
}

void Creature::terminateSpell(const type_info &t)
{
    Spell *s = checkIfSpellIsRunning(t);
    if (s)
        s->end(3);
}

#ifdef NONMATCHING
// 1 insn off: retail takes `addiu v0,sp,32` (&t) and stores/copies the temp difference through v0.
int Creature::pointInZone(Point3 p, float minR, float maxR, short dir, short zone)
{
    Point3 d;
    Point3 t;
    Point3 *pp = &pos;
    Point3 *tp = &t;
    t.x = p.x - pp->x;
    t.y = p.y - pp->y;
    t.z = p.z - pp->z;
    d = *tp;
    short ang = 0x4000 - iatan2(d.x, d.y);
    int a = (short)(ang - dir);
    a = a < 0 ? -a : a;
    int result = 0;
    if (a < zone) {
        Point3 *q = &pos;
        float dx = q->x - p.x;
        float dy = q->y - p.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < maxR && minR <= dist) {
            Point3 from = *q;
            from.z += height;
            float hit = worldHitscan(world, from, d, D_0047FBA0, 3);
            result = 1;
            if (!(hit < 0) && !(hit > 1))
                result = 0;
        }
    }
    return result;
}

#endif

#ifdef NONMATCHING
// 7 insns scheduled differently: retail copies `from` into the Point3 temp before loading f12/li a3.
int Creature::objectInZone(GameObject *o, float r, short zone)
{
    int result = 0;
    if (o) {
        Point3 d;
        d.x = o->pos.x - pos.x;
        d.y = o->pos.y - pos.y;
        d.z = (o->pos.z + o->height * 0.5f) - (pos.z + height * 0.5f);
        short ang = 0x4000 - iatan2(d.x, d.y);
        int a = (short)(ang - heading);
        a = a < 0 ? -a : a;
        if (a < zone) {
            Point3 *p = &pos;
            Point3 *q = &o->pos;
            float dx = p->x - q->x;
            float dy = p->y - q->y;
            if (dx * dx + dy * dy - o->radius < r * r) {
                Point3 from;
                from = *p;
                from.z = from.z + height;
                float hit = worldHitscan(world, from, d, D_0047FBA4, 3);
                if (hit < 0 || hit > 1)
                    result = 1;
            }
        }
    }
    return result;
}

#endif

int isBoss(GameObject *o)
{
    if (!(o->flags & 0x20))
        return 0;
    if ((int)(((Creature *)o)->flags64 & 1))
        return 1;
    if (typeid(*o) == typeid(AntQueen))
        return 1;
    if (typeid(*o) == typeid(Arenabeast))
        return 1;
    if (typeid(*o) == typeid(CloudGiant) && ((CloudGiant *)o)->phase == 1)
        return 1;
    if (typeid(*o) == typeid(Innoruuk))
        return 1;
    if (typeid(*o) == typeid(Minion))
        return 1;
    if (typeid(*o) == typeid(MummyKing))
        return 1;
    if (typeid(*o) == typeid(SpiderQueen))
        return 1;
    if (typeid(*o) == typeid(UndeadKnight))
        return 1;
    return (typeid(*o) == typeid(VampireLord)) != 0;
}

#ifdef NONMATCHING
// 0/44: structure is right but retail copies `this` to a2 and keeps the flags in a0; block layout also
// differs (retail shares one `return 0` and puts the not-charmed case after it).
int Creature::isEnemy(GameObject *o)
{
    int f;
    int check;
    if (!o)
        return 0;
    if (o == this)
        return 0;
    f = o->flags;
    if (!(f & 0x60))
        return 0;
    if (f & 8)
        return 0;
    if (charmTimer) {
        if (f & 0x40)
            return 0;
        if (((Creature *)o)->charmTimer)
            return 0;
        check = f & 0x20;
    } else {
        if (f & 0x40) {
            check = f & 0x40;
        } else {
            if (!((Creature *)o)->charmTimer)
                return 0;
            check = f & 0x20;
        }
    }
    if (check) {
        long long g = ((Creature *)o)->flags64;
        if (g & 0x4000000)
            return 0;
        if (g & 0x800)
            return 0;
    }
    return (f & 0x40) ? 2 : 1;
}
#endif

#ifdef NONMATCHING
// 8/57: ours if-converts the 0xABE0 range into a movz and merges the two findTagString paths; retail branches.
int Creature::objectActivationCheck(int range)
{
    int old = active;
    char *script;
    wasActive = old;
    int r;
    if (flags64 & 0x10000000)
        r = 0xABE0;
    else
        r = range;
    wasActive = old;
    active = objectActiveProcessing(this, old, r) != 0;
    if (flags & 0xC00000) {
        if (old != active) {
            if (active)
                script = findTagString((char *)D_004607D0, 0);
            else
                script = findTagString((char *)D_004607B8, 0);
            if (script)
                scriptStart(script);
        }
    }
    if (!active)
        animResetFramestates((AnimationState *)animation);
    return active;
}
#endif

void Creature::addSpell(Spell *spell)
{
    if (spell)
        listOnewayLink(&spells, (ListHead *)((char *)spell + 4), spell);
}

void creature::sleepMonsters()
{
    objectIterateRunLists(sleepMonster);
}

void creature::wakeMonsters()
{
    objectIterateRunLists(wakeMonster);
}

void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);

#ifdef NONMATCHING
// 44/60: prologue, call and loop match; only the schedule of the six box-corner float stores differs
// (retail: lo.x, lo.y early, lo.z after the hi loads, hi.z in the jal delay slot).
int creature::numInRegion(Point3 p, float r)
{
    GameObject *list[128];
    int n = 0;
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    lo.z = p.z - r;
    lo.y = p.y - r;
    plo->x = p.x - r;
    hi.z = p.z + r;
    hi.y = p.y + r;
    phi->x = p.x + r;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++) {
        if ((list[i]->flags & 0x68) == 0x20)
            n++;
    }
    return n;
}
#endif

Point3 Creature::getCurrentRoutePoint()
{
    Point3 p;
    p.x = -1.0f;
    p.y = -1.0f;
    p.z = -1.0f;
    if (routeIndex < 16) {
        p.x = route[routeIndex].x;
        p.y = route[routeIndex].y;
    }
    return p;
}

void Creature::resetRouting()
{
    routeCount = 0;
    routeIndex = 0;
    route[0].y = -1;
    routeTargetY = -1.0f;
    routeTargetX = -1.0f;
    route[0].x = -1;
}

void Creature::msg_route(int restart)
{
    routeIndex = 0;
    if (restart) {
        routeCount = 0;
    } else {
        route[0].x = -1;
        route[0].y = -1;
        routeCount = routeCount + 1;
    }
}

void Creature::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
}

void Creature::msg_collisionWorld(Point3 where)
{
}

void Creature::msg_collision(GameObject *other)
{
}

int Creature::bExitStatePersueIdle()
{
    return stateTimer == 0;
}

struct PlayerSlot {
    char pad00[0x5570];
    GameObject *object;         // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];
extern int nmPlayers;

char getClosestLivingPlayer(Point3 p, float best)
{
    int found = -1;
    for (int i = 0; i < nmPlayers; i++) {
        GameObject *o = player[i].object;
        if (o && !(o->flags & 8)) {
            Point3 *q = &o->pos;
            float dx = p.x - q->x;
            float dy = p.y - q->y;
            float dz = p.z - q->z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d < best) {
                best = d;
                found = i;
            }
        }
    }
    return found;
}

void Creature::runStandardGlow()
{
    int r = 0, g = 0, b = 0, a = 0;
    switch (glowType) {
    case 1: r = 30; g = 30; b = 30; a = 50; break;
    case 2: r = 30; g = 15; b = 15; a = 50; break;
    case 3: r = 15; g = 15; b = 30; a = 50; break;
    case 4: r = 10; g = 20; b = 10; a = 50; break;
    case 7: r = 20; g = 20; b = 15; a = 50; break;
    case 5: r = 20; g = 20; b = 10; a = 50; break;
    case 6:
    case 8: r = 20; g = 0; b = 30; a = 50; break;
    }
    if (!(glowR < r)) r = glowR;
    if (!(glowG < g)) g = glowG;
    if (!(glowB < b)) b = glowB;
    if (!(glowA < a)) a = glowA;
    glowR = r;
    glowG = g;
    glowB = b;
    glowA = a;
}

#ifdef NONMATCHING
// 4/105: retail keeps dt in f1 and computes the 60-slowPct factor before the call; it also converts
// turnRate with cvt.w.s where ee-gcc emits trunc.w.s for (short)float.
extern float D_0047FC64;
extern float D_0047FC68;
int animAdvanceAnimationTime(AnimationState *a, float dt, Point3 *pos, Point2 *vel, short *turn);

int Creature::creatureAdvanceAnimation(float dt)
{
    Point2 *v = &vel;
    int result = 0;
    if (active) {
        Point3 *p = (flags64 & 0x2000000) ? 0 : &pos;
        if ((unsigned char)(slowPct - 1) < 60)
            dt = dt * (float)(60 - slowPct) * D_0047FC64;
        result = animAdvanceAnimationTime((AnimationState *)animation, dt, p, v, &turnRate);
    }
    v->x *= speedScale;
    v->y *= speedScale;
    float c = icos(heading - 0x4000);
    float s = isin(heading - 0x4000);
    float x = v->x;
    float y = vel.y;
    v->x = -x * c + y * s;
    vel.y = -x * s - y * c;
    if ((unsigned char)(slowPct - 1) < 60) {
        float k = (float)(60 - slowPct) * D_0047FC68;
        v->y *= k;
        v->x *= k;
        turnRate = (short)(turnRate * ((float)(60 - slowPct) * D_0047FC68));
    }
    return result;
}
#endif

GameObject *Creature::ISeeDeadPeople(float r)
{
    Point3 lo, hi;
    GameObject *list[256];
    Point3 *phi = &hi;
    lo.x = pos.x - r;
    lo.y = pos.y - r;
    lo.z = pos.z - r;
    phi->x = pos.x + r;
    hi.y = pos.y + r;
    hi.z = pos.z + r;
    objectFindInBox(lo, hi, list, 256);
    for (int i = 0; list[i]; i++) {
        GameObject *o = list[i];
        if ((o->flags & 0x2A) == 0x28 && (*(unsigned short *)((char *)o + 0x126) & 0x80) &&
            typeid(*o) == typeid(*this))
            return list[i];
    }
    return 0;
}

#ifdef NONMATCHING
// 80/93: retail loads this->pos (z, x, y) before the player's and schedules `mtc1 zero` one slot earlier.
extern const char D_00483810[];  // "shop"
extern int activePlayer;
int gameSomeoneInShop();
int netPlayerIsLocal(int player);
void shopStart(int player, int a, int b);

void Creature::msg_poke(int who)
{
    if (!hasDialog)
        return;
    if (!player[who].object)
        return;
    if (findTagInt((char *)D_00483810, 0) && gameSomeoneInShop()) {
        if (netPlayerIsLocal(who))
            shopStart(who, 0, 1);
        return;
    }
    Point3 d;
    Point3 face;
    Point3 *pf = &face;
    Point3 &pp = player[who].object->pos;
    Point3 *me = &pos;
    d.z = pp.z - me->z;
    d.x = pp.x - me->x;
    d.y = pp.y - me->y;
    float c = icos(heading);
    float s = isin(heading);
    pf->x = c;
    face.y = s;
    float zero = 0;
    face.z = zero;
    if (zero < d.x * pf->x + d.y * face.y) {
        if (!DLG_SetMutex()) {
            activePlayer = who;
            scriptStart(findTagString((char *)D_00460850, 0));
        }
    }
}
#endif
