#include "creature.h"
#include "monsters.h"

// One slot of the global player[] array (see net.h). Declared first: msg_poke and msg_getPokeName compile the
// retail way only for some positions of the name `player` in the compiler's memory (tools/fragile.py).
struct PlayerSlot {
    char pad00[0x5570];
    GameObject *object;         // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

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
        turnToFace(0, ((GameObject *)enemies.first->object)->pos);
    return 0;
}

#ifdef NONMATCHING
// 69/105 aligned, same size: layout is right (d, b3, a, e at 0x10..0x40; short col[4] at 0). Keeping the az
// cosine in a local until after isin(az), and taking &b3/&e only where they are first used, fixed the register
// pressure (retail keeps `secondary` in s3, zero in f21). What is left is the instruction order of the col[]
// scaling (retail loads col[1] first) and of the three b3 stores.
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
    float ax = icos(az);
    float ay = isin(az);
    pa->x = ax;
    a.y = ay;
    a.z = zero;
    float c = icos(el);
    Point3 *pb = &b3;
    pb->x = pa->x * c;
    b3.y = a.y * c;
    b3.z = a.z * c;
    float s = isin(el);
    Point3 *pe = &e;
    pe->x = zero;
    e.y = zero;
    e.z = s;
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
// 35/93 (aligned 42), same size: `D_0047FB90 * turnSpeed` and keeping `h = heading` in a register fixed $f0 and a2.
// Retail keeps -maxTurn in a3 and turnVel in a1 (untruncated) and loads turnVel after the first cvt.s.w;
// ours loads it early and allocates v0/v1/a0 differently (a swapped addend order made it worse).
int Creature::turnToFace(int what, Point3 target)
{
    int maxTurn = (int)(D_0047FB90 * turnSpeed);
    int ang = iatan2(target.y - pos.y, target.x - pos.x);
    if (what == 1)
        ang += 0x8000;
    int h = (unsigned short)heading;
    short diff = ang - h;
    int t = (unsigned short)turnVel + (int)(diff * D_0047FB94);
    t -= (int)(sqrtf(D_0047FB98) * (short)t);
    turnVel = t;
    if ((short)t > maxTurn)
        turnVel = maxTurn;
    else if ((short)t < -maxTurn)
        turnVel = -maxTurn;
    if ((unsigned char)(slowPct - 1) < 60)
        heading = h + (int)(turnVel * ((60 - slowPct) * D_0047FB9C));
    else
        heading = h + (unsigned short)turnVel;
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
        animSetToEnd(&animation);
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
        setState(9);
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
        return objectInZone(firstEnemy(), radius, zone) != 0;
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

void sleepMonster(GameObject *o)
{
    Creature *c = (Creature *)o;
    int f = c->flags;
    if (f & 0x20) {
        if (!(f & 0x40)) {
            if (!c->processing) {
                c->processing = (unsigned char)c->processing | 0x10;
                if (c->state != 10)
                    c->setState(0);
                listDestroy(&c->enemies);
            }
        }
    }
}

void wakeMonster(GameObject *o)
{
    Creature *c = (Creature *)o;
    int f = c->flags;
    if (f & 0x20) {
        if (!(f & 0x40))
            c->processing = (unsigned char)c->processing & 0xEF;
    }
}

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
        setState(0);
    else
        return steerAndRouteToPosition(firstEnemy()->pos);
}

int Creature::smartWander()
{
    if (steerAndRouteToPosition(wanderTarget))
        setState(0);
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
    delete checkIfSpellIsRunning(t);
}

int Creature::pointInZone(Point3 p, float minR, float maxR, short dir, short zone)
{
    Point3 d;
    Point3 t;
    Point3 *pp = &pos;
    Point3 *tp = &t;
    float tx = p.x - pp->x;
    float ty = p.y - pp->y;
    float tz = p.z - pp->z;
    tp->x = tx;
    t.y = ty;
    t.z = tz;
    d = *tp;
    short ang = 0x4000 - iatan2(d.x, d.y);
    int a = (short)(ang - dir);
    a = a < 0 ? -a : a;
    if (a < zone) {
        Point3 *q = &pos;
        float dx = q->x - p.x;
        float dy = q->y - p.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (dist < maxR && minR <= dist) {
            Point3 from = *q;
            from.z += height;
            float hit = worldHitscan(world, from, d, D_0047FBA0, 3);
            if (hit < 0 || hit > 1)
                return 1;
        }
    }
    return 0;
}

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
                Point3 from = *p;
                from.z += height;
                float hit = worldHitscan(world, from, d, D_0047FBA4, 3);
                if (hit < 0 || hit > 1)
                    result = 1;
            }
        }
    }
    return result;
}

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

int Creature::objectActivationCheck(int range)
{
    int old = active;
    char *script;
    wasActive = old;
    if (flags64 & 0x10000000)
        active = objectActiveProcessing(this, old, 0xABE0) != 0;
    else
        active = objectActiveProcessing(this, old, range) != 0;
    if (flags & 0xC00000) {
        if (old != active) {
            if (!active) {
                script = findTagString((char *)D_004607B8, 0);
                if (script)
                    scriptStart(script);
            } else {
                script = findTagString((char *)D_004607D0, 0);
                if (script)
                    scriptStart(script);
            }
        }
    }
    if (!active)
        animResetFramestates(&animation);
    return active;
}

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

int creature::numInRegion(Point3 p, float r)
{
    GameObject *list[128];
    int n = 0;
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float lx = p.x - r;
    float ly = p.y - r;
    float lz = p.z - r;
    plo->x = lx;
    plo->y = ly;
    float hx = p.x + r;
    float hy = p.y + r;
    float hz = p.z + r;
    lo.z = lz;
    phi->x = hx;
    phi->y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++) {
        if ((list[i]->flags & 0x68) == 0x20)
            n++;
    }
    return n;
}

#ifdef NONMATCHING
// 271/340 aligned, same size: only the float register numbering differs (rasolve: partial, 325/340 with
// `right` and `left` allocated first; retail has front=$f23, left=$f21, right=$f20, nearest=$f22).
// Probes ahead and to both sides of the creature; when something is in the way it picks a side to slide
// round (remembered in steerSide) and returns the velocity that does it, zero otherwise. `ignore` is
// an object whose blocking does not count (the one being chased).
Point3 wallAndObjectSteering(Creature *c, float reach, float side, GameObject *ignore)
{
    Point3 steer;
    steer.x = 0.0f;
    steer.y = 0.0f;
    steer.z = 0.0f;
    GameObject *hits[5];
    hits[0] = 0;
    hits[1] = 0;
    hits[2] = 0;
    hits[3] = 0;
    hits[4] = 0;
    Point3 dir, from;
    dir.x = icos(c->heading) * reach;
    dir.y = isin(c->heading) * reach;
    dir.z = c->radius;
    from = c->pos;
    from.z += 13.0f;
    float front = worldHitscanWithObjects(world, from, dir, 1.0f, c, &hits[0], 3, 1);
    if (front < 0.0f)
        front = 1.0f;
    from.x = c->pos.x + icos(c->heading + 0x4000) * c->radius;
    from.y = c->pos.y + isin(c->heading + 0x4000) * c->radius;
    from.z = c->pos.z + 13.0f;
    float left = worldHitscanWithObjects(world, from, dir, 1.0f, c, &hits[1], 3, 1);
    if (left < 0.0f)
        left = 1.0f;
    from.x = c->pos.x + icos(c->heading - 0x4000) * c->radius;
    from.y = c->pos.y + isin(c->heading - 0x4000) * c->radius;
    from.z = c->pos.z + 13.0f;
    float right = worldHitscanWithObjects(world, from, dir, 1.0f, c, &hits[2], 3, 1);
    if (right < 0.0f)
        right = 1.0f;
    if (front < 1.0f || left < 1.0f || right < 1.0f) {
        int s = c->steerSide;
        if (s == 0) {
            from = c->pos;
            float nearest = front < left ? front : left;
            nearest = nearest < right ? nearest : right;
            from.z += 13.0f;
            dir.x = icos(c->heading + 0x4000) * (c->radius + 5.0f);
            dir.y = isin(c->heading + 0x4000) * (c->radius + 5.0f);
            dir.z = c->radius;
            float sideL = worldHitscanWithObjects(world, from, dir, 1.0f, c, &hits[3], 3, 1);
            if (sideL < 0.0f)
                sideL = 1.0f;
            dir.x = icos(c->heading - 0x4000) * (c->radius + 5.0f);
            dir.y = isin(c->heading - 0x4000) * (c->radius + 5.0f);
            dir.z = c->radius;
            float sideR = worldHitscanWithObjects(world, from, dir, 1.0f, c, &hits[4], 3, 1);
            if (sideR < 0.0f)
                sideR = 1.0f;
            if (ignore && ((hits[0] == ignore && front == nearest) || (hits[1] == ignore && left == nearest) ||
                           (hits[2] == ignore && right == nearest))) {
                s = c->steerSide;
            } else if (hits[3] == ignore && sideL < nearest) {
                s = 2;
                c->steerSide = s;
            } else if (hits[4] == ignore && sideR < nearest) {
                s = 1;
                c->steerSide = s;
            } else if ((front < 1.0f || right < 1.0f || left < 1.0f) && sideR < 1.0f) {
                s = 2;
                c->steerSide = s;
            } else if ((front < 1.0f || right < 1.0f || left < 1.0f) && sideL < 1.0f) {
                s = 1;
                c->steerSide = s;
            } else {
                s = right < 1.0f ? 2 : 1;
                c->steerSide = s;
            }
        }
        if (s == 1) {
            steer.x = icos(c->heading - 0x2EE0) * c->radius * 2.0f;
            steer.y = isin(c->heading - 0x2EE0) * c->radius * 2.0f;
        } else if (s == 2) {
            steer.x = icos(c->heading + 0x2EE0) * c->radius * 2.0f;
            steer.y = isin(c->heading + 0x2EE0) * c->radius * 2.0f;
        }
    } else {
        c->steerSide = 0;
    }
    return steer;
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
    routeTarget.y = -1.0f;
    routeTarget.x = -1.0f;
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
    if (!(glow.r < r)) r = glow.r;
    if (!(glow.g < g)) g = glow.g;
    if (!(glow.b < b)) b = glow.b;
    if (!(glow.a < a)) a = glow.a;
    glow.r = r;
    glow.g = g;
    glow.b = b;
    glow.a = a;
}

#ifdef NONMATCHING
// 620/680 aligned, 0xaa0 vs 0xa9c bytes. Open: the delay slot of the 0x2000000 test (retail leaves a nop, which
// shifts the next ~100 instructions by one), the six D_0047FB78.. scale loads that GCC hoists out of the 14-pass loop
// here but retail loads inside it, the register of height*0.5 (f0 in retail) and the loop counter/flag registers
// of the light-tag loop. The two glow tests read 64-bit words and mask (`& 0xFFFFFFFFLL` gives retail's lwu, a cast
// or bit-field gives lw).
// The 14-pass loop (the body does not depend on k) is guessed. Writing `&animation` at each use
// instead of a local pointer fixed the callee-saved numbering (568 -> 597); five separate ints for the sscanf
// results (an `int v[5]` is padded) closed a 12-byte hole in the frame (-> 607).
_drawRecord *Creature::draw(_modelHeader *model, _texture *texture, _modelHeader *extra)
{
    static short flashColor[4] = {-1, 0xFF, 0, 0xFF};      // flashColor.1092
    static char *lname[2] = {(char *)D_004837C8, (char *)D_004837D0}; // lname.1093
    Matrix34 mat;
    Point3 at = pos;
    at.z = f3C;
    int idx = 0;
    if (fE4 != 0.0f) {
        at.x += icos(heading) * fE4;
        at.y += isin(heading) * fE4;
    }
    matMakeTransYawScale(&mat, at, heading + 0x4000, speedScale);
    Point3 drawAt;
    float halfHeight = height * 0.5f;
    drawAt.x = at.x;
    drawAt.y = at.y;
    drawAt.z = at.z + halfHeight;
    if (flags & 0x100)
        lightSetAmbientColor(flashColor);
    if (flags & 0x2000000)
        lightSetColorScale(D_0047FB6C, D_0047FB6C, D_0047FB6C);
    runStandardGlow();
    Point3 sp;
    float sf;
    if ((*(long long *)((char *)this + 0x88) & -0x100000000LL) || (*(long long *)&glow.b & 0xFFFFFFFFLL)) {
        int n = modelGetNmShadowPoints(model);
        for (int i = 0; i < n; i++) {
            modelGetShadowPos(model, &animation, pos, heading, i, &sp, &sf, 0, speedScale);
            P_FaceSprite(sp, D_0047FB70, sf + isin(frameNm << 10) * 250.0f, glow.r, glow.g, glow.b, glow.a,
                         haloTexture2, (short)(frameNm << 6), 3);
        }
    }
    if ((*(long long *)((char *)this + 0x90) & -0x100000000LL) || (*(long long *)&glow.b2 & 0xFFFFFFFFLL))
        lightSetAmbientOffset(&glow.r2);
    if (fx.flashRed > 0.0f) {
        float f = fx.flashRed;
        if (f > 1.0f)
            f = 1.0f;
        int v = (int)(f * 100.0f);
        short fl[4] = {-v, -v, v, v >> 1};
        lightSetAmbientOffset(fl);
    }
    if (fx.flashBlue > 0.0f) {
        float f = fx.flashBlue;
        if (f > 1.0f)
            f = 1.0f;
        int v = (int)(f * 100.0f);
        short fl[4] = {-v, v >> 1, -v, v >> 1};
        lightSetAmbientOffset(fl);
    }
    if (fx.flashGlow > 0.0f) {
        float f = fx.flashGlow;
        if (f > 1.0f)
            f = 1.0f;
        int n = (int)(f * 3.0f);
        for (int i = n; i > 0; i--) {
            Point3 p = pos;
            p.z += height;
            P_FaceSprite(p, 10.0f, isin(frameNm << 10) * 250.0f + D_0047FB74, 0, 0xC8, 0, 0x46,
                         haloTexture1, 0, 0);
        }
    }
    short c0[4] = {0, 0, 0x80, 0x40};
    short c1[4] = {0};
    float scale = 1.0f;
    int offset = 0;
    for (int k = 13; k >= 0; k--) {
        if (timers[7]) {
            c0[0] = 0; c0[1] = 0x80; c0[2] = 0; c0[3] = 0x40;
            c1[0] = 0x35; c1[1] = 0x9A; c1[2] = 0x35; c1[3] = 0x16;
            offset = -0x898;
            idx = 7;
        } else {
            if (timers[1]) {
                c0[0] = 0; c0[1] = 0; c0[2] = 0x80; c0[3] = 0x40;
                c1[0] = 0x56; c1[1] = 0x7E; c1[2] = 0xFA; c1[3] = 0x23;
                idx = 1;
            }
            if (timers[2]) {
                c0[0] = 0x80; c0[1] = 0; c0[2] = 0x80; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x7E; c1[2] = 0x56; c1[3] = 0x23;
                idx = 2;
            }
            if (timers[5]) {
                c0[0] = 0; c0[1] = 0; c0[2] = 0x4F; c0[3] = 0x28;
                c1[0] = 0x35; c1[1] = 0x4E; c1[2] = 0x9A; c1[3] = 0x16;
                idx = 5;
            }
            if (timers[6]) {
                scale = D_0047FB78;
                c0[0] = 0x7D; c0[1] = 0x64; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0xBB; c1[1] = 0x96; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 6;
            }
            if (timers[8]) {
                scale = D_0047FB7C;
                c0[0] = 0x7D; c0[1] = 0x32; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x4B; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 8;
            }
            if (timers[9]) {
                scale = D_0047FB80;
                c0[0] = 0x32; c0[1] = 0x7D; c0[2] = 0x32; c0[3] = 0x40;
                c1[0] = 0x4B; c1[1] = 0xFA; c1[2] = 0x4B; c1[3] = 0x16;
                idx = 9;
            }
            if (timers[10]) {
                scale = D_0047FB84;
                c0[0] = 0x32; c0[1] = 0x32; c0[2] = 0x7D; c0[3] = 0x40;
                c1[0] = 0x4B; c1[1] = 0x4B; c1[2] = 0xFA; c1[3] = 0x16;
                idx = 10;
            }
            if (timers[11]) {
                scale = D_0047FB88;
                c0[0] = 0x7D; c0[1] = 0x32; c0[2] = 0x7D; c0[3] = 0x40;
                c1[0] = 0xFA; c1[1] = 0x4B; c1[2] = 0xFA; c1[3] = 0x16;
                idx = 11;
            }
            if (timers[13]) {
                scale = D_0047FB8C;
                c0[0] = 0x53; c0[1] = 0x21; c0[2] = 0x53; c0[3] = 0x30;
                c1[0] = 0xBB; c1[1] = 0x38; c1[2] = 0xBB; c1[3] = 0x16;
                idx = 13;
            }
        }
    }
    if (idx) {
        int lim = (int)(scale * 60.0f);
        if (lim >= frameNm - f0FC) {
            fxRunCreatureGlow(this, model, &animation, pos, heading, &fx, 0.0f, 1.0f, 0.0f,
                              c0, c1, 0, scale, offset);
        } else if (lim >= timers[idx]) {
            fxRunCreatureGlow(this, model, &animation, pos, heading, &fx, 0.0f, 1.0f, 0.0f,
                              c0, c1, 2, scale, offset);
        } else {
            fxRunCreatureGlow(this, model, &animation, pos, heading, &fx, 0.0f, 1.0f, 0.0f,
                              c0, c1, 1, scale, offset);
        }
    }
    for (int i = 0; i < 16; i++) {
        if (timers[i]) {
            if (!gameIsPaused() && i != 12)
                timers[i]--;
            short a[4];
            for (int j = 0; j < 4; j++)
                a[j] = (int)ambientOffset[j];
            lightSetAmbientOffset(a);
            break;
        }
    }
    for (ListSafeIterator it(&spells, 0); it.back; it.next())
        ((Spell *)it.back->object)->draw();
    _drawRecord *rec = 0;
    if (!(flags64 & 0x200000)) {
        if (extra)
            rec = modelDrawShadow(extra, 1, &mat, &animation, 0);
        else
            rec = modelDrawShadow(model, 1, &mat, &animation, 0);
    }
    if (flags64 & 0x40000000) {
        int secondary = 1;
        int i = 1;
        for (; i >= 0; i--) {
            char *tag = findTagString(lname[1 - i], 0);
            if (tag) {
                int az = 0, el = 0, r = 0, g = 0, b = 0;
                sf = 0.0f;
                sscanf(tag, (char *)D_00460780, &az, &el, &r, &g, &b, &sf);
                setDirLight(startHeading + (az << 8), el << 8, r, g, b, sf, secondary);
            }
            secondary = 0;
        }
    }
    rec = modelDraw(model, texture, 1, drawAt, &mat, &animation, activeChunks, rec, 0);
    lightResetOptionalParams();
    flags &= ~0x100;
    return rec;
}
#endif

#ifdef NONMATCHING
// 81/107 aligned (was 69/105 with one call): the two calls to animAdvanceAnimationTime give retail's two argument
// set-ups; retail then merges only the `jal` tail (ours does not merge) and computes `p` with a movz before the
// branch (ours movn + move). The (short)float conversion is cvt.w.s in retail, trunc.w.s here (rewritten by eecc).
extern float D_0047FC64;
extern float D_0047FC68;
int animAdvanceAnimationTime(AnimationState *a, float dt, Point3 *pos, Point2 *vel, short *turn);

int Creature::creatureAdvanceAnimation(float dt)
{
    Point2 *v = &vel;
    int result = 0;
    if (active) {
        Point3 *p = (flags64 & 0x2000000) ? 0 : &pos;
        if ((unsigned char)(slowPct - 1) < 60) {
            dt = dt * (float)(60 - slowPct) * D_0047FC64;
            result = animAdvanceAnimationTime(&animation, dt, p, v, &turnRate);
        } else
            result = animAdvanceAnimationTime(&animation, dt, p, v, &turnRate);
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
    float dx = pp.x - me->x;
    float dy = pp.y - me->y;
    float dz = pp.z - me->z;
    d.z = dz;
    d.x = dx;
    d.y = dy;
    float c = icos(heading);
    float s = isin(heading);
    float zero = 0;
    pf->x = c;
    face.y = s;
    face.z = zero;
    if (zero < d.x * pf->x + d.y * face.y) {
        if (!DLG_SetMutex()) {
            activePlayer = who;
            scriptStart(findTagString((char *)D_00460850, 0));
        }
    }
}

extern const char D_00460860[];  // "talkCone"
extern const char D_00460870[];  // "UpToShop"
extern const char D_00460880[];  // "CannotTalk"
extern const char D_00483818[];  // "TalkTo"
extern const char D_00483820[];  // " "

// The text shown when poking an NPC: "TalkTo <name>", or "CannotTalk" while a living enemy is near.
int Creature::msg_getPokeName(unsigned short *buf, int who)
{
    if (!hasDialog)
        return 0;
    if (!player[who].object)
        return 0;
    if (flags64 & 0xC00000)
        return 0;
    if (flags & 8) {
        if (typeid(*this) == typeid(MummyKing))
            return 0;
    }
    Point3 d;
    Point3 *me = &pos;
    Point3 *pp = &player[who].object->pos;
    float dx = pp->x - me->x;
    float dy = pp->y - me->y;
    float dz = pp->z - me->z;
    float inv = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
    d.x = dx * inv;
    d.y = dy * inv;
    d.z = dz * inv;
    float cone = 0.5f;
    if (findTagString((char *)D_00460860, 0))
        cone = findTagFloat((char *)D_00460860, 0);
    if (findTagInt((char *)D_00483810, 0) && gameSomeoneInShop()) {
        usprintf(buf, textGetString((char *)D_00460870), 0, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    Point3 face;
    Point3 *pf = &face;
    float c = icos(heading);
    float s = isin(heading);
    pf->x = c;
    face.y = s;
    face.z = 0;
    int facing = cone < d.x * pf->x + d.y * face.y;
    if (facing) {
        int found = 0;
        Point3 lo, hi;
        Point3 *plo = &lo;
        Point3 *phi = &hi;
        plo->x = pos.x - 180.0f;
        lo.y = pos.y - 180.0f;
        lo.z = pos.z;
        phi->x = pos.x + 180.0f;
        hi.y = pos.y + 180.0f;
        hi.z = pos.z + 180.0f;
        GameObject *list[64];
        objectFindInBox(lo, hi, list, 64);
        for (int i = 0; list[i]; i++) {
            Creature *o = (Creature *)list[i];
            int f = o->flags;
            if (f & 8)
                continue;
            if (f & 0x40)
                continue;
            if (f & 0x1000000)
                continue;
            if (!(f & 0x20))
                continue;
            if (o->charmTimer == 0 && !(o->flags64 & 0x4000000)) {
                found = 1;
                break;
            }
        }
        if (found) {
            ustrcpy(buf, textGetString((char *)D_00460880));
            return 0;
        }
        unsigned short text[200];
        usprintf(text, textGetString((char *)D_00483818), 0, 0, 0, 0, 0, 0, 0, 0);
        ustrcpy(buf, text);
        ustrcat(buf, (char *)D_00483820);
        ustrcat(buf, textGetString((char *)hasDialog));
        return 1;
    }
    *buf = 0;
    return 0;
}

float Creature::pathIsClear(Point3 from, short ang, float dist)
{
    float best = 1.0f;
    Point3 dir;
    dir.x = icos(ang) * dist;
    dir.y = isin(ang) * dist;
    dir.z = 0;
    Point3 p = from;
    p.z += 13.0f;
    float hit = worldHitscanWithObjects(world, p, dir, dist, this, 0, 3, 0);
    if (hit < 0 || hit > 1.0f) {
    } else
        best = hit;
    return best;
}

// pathIsClear, as expanded inside findClearPath.
static inline float probePath(Creature *c, Point3 from, short ang, float dist)
{
    float best = 1.0f;
    Point3 dir;
    dir.x = icos(ang) * dist;
    dir.y = isin(ang) * dist;
    dir.z = 0;
    Point3 p = from;
    p.z += 13.0f;
    float hit = worldHitscanWithObjects(world, p, dir, dist, c, 0, 3, 0);
    if (hit < 0 || hit > 1.0f) {
    } else
        best = hit;
    return best;
}

// The probes are pathIsClear expanded inline (by-value Point3 copy + local copy give retail's three stack frames
// each); the third probe's value goes through `r` as in pathIsClearForRadius.
// The ang that leaves the longest clear run: tries up to 32 headings in steps of 0x800 (direction chosen by `dir`),
// sweeping from the point and from points a body radius to either side.
short Creature::findClearPath(Point3 from, short ang, char dir, float scale)
{
    short bestAng = ang;
    float bestHit = 0.0f;
    Point3 *ps = &from;
    Point3 left = *ps;
    Point3 right = *ps;
    int step = 0x800;
    if (!dir)
        step = -0x800;
    for (int tries = 0; tries < 32; tries++) {
        left.x = ps->x + icos(ang - 0x4000) * radius;
        left.y = ps->y + isin(ang - 0x4000) * radius;
        right.x = ps->x + icos(ang + 0x4000) * radius;
        right.y = ps->y + isin(ang + 0x4000) * radius;
        float a = probePath(this, *ps, ang, scale * radius);
        float m = a;
        if (bestHit < m) {
            float r = probePath(this, left, ang, scale * radius);
            if (r < a)
                m = r;
            if (bestHit < m) {
                float r3 = probePath(this, right, ang, scale * radius);
                r = r3;
                if (r < m)
                    m = r;
                if (bestHit < m) {
                    bestHit = m;
                    bestAng = ang;
                }
            }
        }
        if (bestHit == 1.0f)
            break;
        ang = ang + step;
    }
    return bestAng;
}

int Creature::enemyInZone2(float minR, float maxR, short dir, short zone, float lead, int los)
{
    if (enemies.first) {
        Point3 t = firstEnemy()->pos;
        if (lead != 0) {
            Creature *e = (Creature *)enemies.first->object;
            if (e->flags & 0x20) {
                t.x += e->vel2.x * lead;
                t.y += e->vel2.y * lead;
            }
        }
        Point3 *p = &pos;
        Point3 d;
        Point3 *pd = &d;
        float ex = t.x - p->x;
        float ey = t.y - p->y;
        float ez = t.z - p->z;
        pd->x = ex;
        d.y = ey;
        d.z = ez;
        int a = (short)(iatan2(d.y, d.x) - dir);
        a = a < 0 ? -a : a;
        if (a < zone) {
            float dx = p->x - t.x;
            float dy = p->y - t.y;
            float dist = sqrtf(dx * dx + dy * dy);
            float er = firstEnemy()->radius;
            if (dist < maxR + er && minR - er <= dist) {
                Point3 from = *p;
                from.z += height * 0.5f;
                float hit;
                if (los)
                    hit = worldHitscan(world, from, d, D_0047FBA8, 0);
                else
                    hit = worldHitscan(world, from, d, D_0047FBAC, 3);
                if (hit < 0)
                    return 1;
                return hit > 1.0f;
            }
        }
    }
    return 0;
}

#ifdef NONMATCHING
// 98/131: registers and layout match; only the final `hitObj == o ? 0 : 1` tests differ: ours become
// xor/sltu (and the two copies get merged), retail keeps branches (beql in the !strict path, bne in the
// strict one).
int Creature::objectIsCrowded(GameObject *o, float zoneRadius, float step, int strict)
{
    if (o) {
        if (!((frameNm ^ frameSlot) & 7)) {
            int n = creature::numInRegion(o->pos, o->radius * 1.75f);
            if (!objectInZone(o, zoneRadius, 0x4000))
                return 0;
            short ang = 0x4000 - iatan2(o->pos.x - pos.x, o->pos.y - pos.y);
            Point3 dir;
            dir.x = icos(ang) * step;
            dir.y = isin(ang) * step;
            dir.z = 0;
            Point3 from = pos;
            GameObject *hitObj = 0;
            from.z += 13.0f;
            float hit = worldHitscanWithObjects(world, from, dir, 1.0f, this, &hitObj, 3, 0);
            if (!strict) {
                if (n >= 4) {
                    if (0 < hit && hit < 1.0f) {
                        if (hitObj == o)
                            return 0;
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
            if (n >= 3 && 0 < hit) {
                if (hit < 1.0f) {
                    int r = 1;
                    if (hitObj == o)
                        r = 0;
                    return r;
                }
                return 0;
            }
            return 0;
        }
    }
    return strict;
}
#endif

// The box is filled like numInRegion's: x and y through pointers, z last.
void sendAlertMessage(int kind, float radius, Point3 where, GameObject *who)
{
    GameObject *list[128];
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float lx = where.x - radius;
    float ly = where.y - radius;
    float lz = where.z - radius;
    plo->x = lx;
    plo->y = ly;
    float hx = where.x + radius;
    float hy = where.y + radius;
    float hz = where.z + radius;
    lo.z = lz;
    phi->x = hx;
    phi->y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++)
        list[i]->msg_alert(kind, radius, where, who);
}

#ifdef NONMATCHING
// 52/54 aligned, same size: only retail's first branch has an unfilled delay slot (nop) where ours fills it with the
// increment, and the nop before the found block moves with it.
int Creature::getNextRoutePoint(Point3 *out, Point3 target, float closeRadius, float shootRadius, int mode)
{
    if (!out)
        return 0;
    int found = 0;
    out->x = -1.0f;
    out->y = -1.0f;
    int idx = routeIndex;
    if (idx < 16) {
        if (route[idx].x == -1) {
            plotRoute(target, closeRadius, shootRadius, mode);
        } else {
            int next = idx + 1;
            routeIndex = next;
            if (routeIndex == 16) {
                plotRoute(target, closeRadius, shootRadius, mode);
            } else if (route[next].x == -1) {
                plotRoute(target, closeRadius, shootRadius, mode);
            } else {
                found = 1;
                out->x = route[next].x;
                out->y = route[next].y;
            }
        }
    }
    return found;
}
#endif

void Creature::runSpells(Point3 p)
{
    for (ListSafeIterator it(&spells, 0); it.back; it.next()) {
        Spell *s = (Spell *)it.back->object;
        s->run(p, heading);
    }
}

void Creature::msg_hurt(float damage, GameObject *from, int kind)
{
    if (processing == 0) {
        lastHurtFrame = frameNm;
        hurtFlags |= kind;
        if (from) {
            if (hitPoints > 0.0f) {
                hurtDir = 0x4000 - iatan2(pos.x - from->pos.x, pos.y - from->pos.y);
                listDestroy(&hurtBy);
                GameObject *o = from;
                if (o->flags & 0x80) {
                    ListNode *n = ((LinkedObject *)o)->link;
                    if (n)
                        o = (GameObject *)n->object;
                }
                if (o)
                    listOnewayLink(&hurtBy, &o->list00, o);
            }
        }
        hitPoints = hitPoints - damage;
        damageTaken = damageTaken + damage;
    }
}

extern const char D_00460710[];  // "initScript"
extern const char D_004837A8[];  // "wait"
extern const char D_004837B0[];  // "hide"
extern const char D_00460720[];  // "ShowName"
extern const char D_00460730[];  // "HomeRange"
extern const char D_004837C0[];  // "Scale"
extern const char D_00460740[];  // "MiniBoss"
extern const char D_004837D8[];  // "ambient"
extern const char D_004837B8[];  // "Dead"
extern const float D_0047FB54;
extern unsigned char gameCreatureThinkSpinner;
extern signed char cutMode;
void objectRemoveFromGrid(GameObject *o);

// The order of the last stores matters (heading, spells, flags, then damageTaken, speedScale, fE4): it decides which
// float register holds the zero and where the stores of the three floats land (found with a PERM_LINESWAP hint).
Creature::Creature(Point3 p, short h, resourceMap *res, float hp, char **tags) : GameObject(p, res, tags)
{
    float zero = 0.0f;
    Point3 *ps = &steer;
    ps->x = zero;
    ps->y = zero;
    ps->z = zero;
    enemies.first = 0;
    hurtBy.first = 0;
    home = p;
    heading = h;
    spells.first = 0;
    flags |= 0x20;
    damageTaken = zero;
    speedScale = 1.0f;
    fE4 = zero;
    hitPoints = hp;
    maxHitPoints = hp;
    activeChunks = -1;
    route[0].x = -1;
    route[0].y = -1;
    routeIndex = 0;
    routeRetryFrame = 0;
    turnVel = 0;
    hurtFlags = 0;
    processing = 0;
    f100 = 0;
    routeCount = 0;
    charmTimer = 0;
    confuseTimer = 0;
    stunStart = 0;
    lastHurtFrame = 0;
    slowPct = 0;
    miniboss = 0;
    f55 = -1;
    glowType = 0;
    f3C = pos.z;
    homeRadius = 1000.0f;
    fD0 = 0;
    fD8 = 0;
    fD4 = 0;
    frameSlot = gameCreatureThinkSpinner++;
    if (!cutMode) {
        char *script = findTagString((char *)D_00460710, 0);
        if (script)
            scriptStart(script);
    }
    if (findTagInt((char *)D_004837A8, 0))
        processing = findTagInt((char *)D_004837A8, 0);
    if (findTagInt((char *)D_004837B0, 0)) {
        processing = 3;
        objectRemoveFromGrid(this);
    }
    if (findTagString((char *)D_00460720, 0)) {
        hasDialog = (int)findTagString((char *)D_00460720, 0);
        flags |= 0x100000;
    }
    if (findTagInt((char *)D_004837B8, 0))
        damageTaken = 1000.0f;
    if (findTagInt((char *)D_00460730, 0))
        homeRadius = findTagInt((char *)D_00460730, 0);
    if (findTagInt((char *)D_004837C0, 0))
        speedScale = findTagInt((char *)D_004837C0, 0) * D_0047FB54;
    if (findTagInt((char *)D_00460740, 0))
        flags64 |= 1;
    if (findTagString((char *)D_004837C8, 0) || findTagString((char *)D_004837D0, 0) ||
        findTagString((char *)D_004837D8, 0))
        flags64 |= 0x40000000;
    startHeading = heading;
}

void Creature::finishConstruction()
{
    if (flags64 & 1)
        vfn17();
    if (getModel()) {
        int minX, minY, minZ, maxX, maxY, maxZ;
        modelGetBoundingBox(getModel(), -1, &minX, &minY, &minZ, &maxX, &maxY, &maxZ);
        height = maxZ - minZ;
        if (height < 60.0f)
            height = 60.0f;
        c29 = (int)height + 1;
    }
    if (findTagString((char *)D_004837E0, 0)) {
        flags64 |= 0x100000000LL;
        setState(10);
        animSetToEndFullyBlended(&animation);
    }
}

// Spells still attached are deleted; the members (spells, fx, hurtBy, enemies, animation) then
// destroy themselves.
Creature::~Creature()
{
    ListSafeIterator it(&spells, 0);
    while (it.back) {
        delete (Spell *)it.back->object;
        it.next();
    }
}

extern const float D_0047FC6C;

#ifdef NONMATCHING
#include "gameobject.h"     // LightEffect
// 139/221 aligned, 0x37c vs 0x374. The spark loop agrees apart from registers once x of `to` and `dir` go
// through pointers (as in numInRegion). Retail spills the loop counter (sp+0xA0) and holds &this->pos in s6
// (ours the other way round), and keeps `off` ({0,0,44}) in memory for the at.x/at.z adds (ours folds it).
// The ground slam of a big creature: sparks fly from points on the attacker's model towards points on
// the victim's, then the attacker flashes.
void Creature::creatureSlamEffect(Creature *other, int anim)
{
    if (!other)
        return;
    int nSrc = modelGetNmShadowPoints((_modelHeader *)resources[anim].anim);
    int nDst = modelGetNmShadowPoints(other->getModel());
    int i = 99;
    do {
        Point3 dir, from, to;
        float f0, f1;
        i--;
        modelGetShadowPos((_modelHeader *)resources[anim].anim, &animation, pos, heading,
                          (int)eRand() % nSrc, &from, &f0, 0, 1.0f);
        modelGetShadowPos(other->getModel(), &other->animation, other->pos, other->heading,
                          (int)eRand() % nDst, &to, &f1, 0, 1.0f);
        Point3 *pto = &to, *pdir = &dir;
        pdir->x = pto->x - from.x;
        dir.y = to.y - from.y;
        dir.z = to.z - from.z;
        float inv = 1.0f / sqrtf(pdir->x * pdir->x + dir.y * dir.y + dir.z * dir.z);
        pdir->x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        pdir->x *= 30.0f;
        dir.y *= 30.0f;
        dir.z *= 30.0f;
        P_AddParticle(&slamParticle, pto, pdir, 0.0f);
    } while (i >= 0);
    glow.a = 0x40;
    glow.r = 0x8E;
    glow.g = 0x3A;
    glow.b = 0x52;
    glow.g2 = 0x3A;
    glow.b2 = 0x52;
    void *mem = blockAlloc(sizeof(LightEffect));
    if (mem) {
        Point3 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 44.0f;
        Point3 at = pos;
        at.x += off.x;
        at.z += off.z;
        new (mem) LightEffect(at, 255.0f, 103.0f, 115.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120.0f, 60.0f, 0.5f,
                              D_0047FC6C);
    }
}
#endif

extern const float D_0047FB58, D_0047FB5C, D_0047FB60, D_0047FB64, D_0047FB68;
extern const char D_004837B8[];  // "Dead"
extern const float D_0047FC70, D_0047FC74, D_0047FC78;  // boss HP scale: easy, hard, two players

#ifdef NONMATCHING
// 26/33 aligned, 0x84 vs 0x78: retail duplicates the nmPlayers load into each switch arm
// (switch with 1.0f preloaded, if-chain and default: variants all tried).
// FAKEMATCH: matches exactly when D_0047FC70/74/78 are declared `volatile float` (as the upstream C does); the farm's
// do { } while (scale = 0) is a trick too.
float creatureBossHPScale()
{
    float scale = 1.0f;
    switch (gameDifficulty) {
    case 0:
        scale = D_0047FC70;
        break;
    case 2:
        scale = D_0047FC74;
        break;
    case 3:
        scale = 5.0f;
        break;
    }
    if (nmPlayers == 2)
        scale *= D_0047FC78;
    return scale;
}
#endif

void Creature::setParameters(float hpScale, float p1, float p2, float p3, float p4, int rollHp)
{
    if (flags64 & 1) {
        hpScale *= 15.0f;
        p2 *= D_0047FB58;
        p3 *= 3.0f;
        p4 *= 7.0f;
    }
    if (nmPlayers >= 2) {
        if (netNetworkMode) {
            for (int i = 0; i < nmPlayers; i++)
                netPlayerIsConnected(i);
        }
        float others = nmPlayers - 1;
        p4 *= others + 1.0f;
        hpScale *= others * D_0047FB5C + 1.0f;
    }
    if (rollHp) {
        hitPoints = (float)((int)(eRand() % 6) + 18) * powf(hpScale * worldDifficulty, D_0047FB60);
        if (gameDifficulty == 2)
            hitPoints = hitPoints * 1.5f;
        else if (gameDifficulty == 3)
            hitPoints = hitPoints + hitPoints;
        maxHitPoints = hitPoints;
    }
    statE = (int)(p1 * 12.0f * worldDifficulty);
    statA = (int)(p2 * powf(worldDifficulty, D_0047FB64));
    statB = (int)(2.0f * p2 * powf(worldDifficulty, D_0047FB64));
    if (statB < statA + 1)
        statB = (unsigned short)statA + 1;
    statC = (int)(worldDifficulty * 12.0f * p3);
    statD = powf(p4 * worldDifficulty, D_0047FB68) * 8.0f;
    if (findTagInt((char *)D_004837B8, 0))
        hitPoints = 0.0f;
}

// What a boss leaves behind: the regular drop, two guaranteed ones, and one per player.
// (a macro: retail passes the one copy of `pos` to every call, an inline function would copy it again)
#define bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, gold1, quality1, gold2, quality2, quality3)       \
    {                                                                                                            \
        item::dropTreasure(pos, angle, p0, p1, p2, p3, p4, p5, kind, 0);                                         \
        item::dropTreasure(pos, angle, p0, p1, gold1, 1.0f, quality1, 1.0f, 0, 0);                               \
        item::dropTreasure(pos, angle, p0, p1, gold2, 1.0f, quality2, 1.0f, 0, 0);                               \
        for (int i = 0; i < nmPlayers; i++)                                                                      \
            item::dropTreasure(pos, angle, p0, p1, 0.0f, 0.0f, quality3, 1.0f, 0, 1);                            \
    }

// Bosses leave a bigger pile (retail has a separate copy of it in every typeid arm); everything else drops
// what the caller asked for, scaled up for minibosses (flags64 bit 0) and glowing ones.
void Creature::dropTreasure(Point3 pos, int angle, float p0, float p1, float p2, float p3, float p4, float p5,
                            char *kind)
{
    if (flags64 & 0x100000000LL)
        return;
    if (typeid(*this) == typeid(SuperOrc))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(SpiderQueen))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(AntQueen))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(UndeadKnight))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(VampireLord))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(Arenabeast))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(SeaMonster) && (int)(flags64 & 1))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(CloudGiant) && ((CloudGiant *)this)->phase)
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(Minion))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(MummyKing))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 4.0f, 6.0f, 5.0f, 7.0f, 8.0f)
    else if (typeid(*this) == typeid(Innoruuk))
        bossTreasure(pos, angle, kind, p0, p1, p2, p3, p4, p5, 15.0f, 7.0f, 20.0f, 8.0f, 9.0f)
    else {
        if ((int)(flags64 & 1)) {
            p2 *= 5.0f;
            p4 *= 7.0f;
        }
        if (glowType) {
            p2 *= 3.0f;
            p4 *= 3.0f;
        }
        item::dropTreasure(pos, angle, p0, p1, p2, p3, p4, p5, kind, 0);
    }
}
#undef bossTreasure

extern const float D_0047FBC0, D_0047FBC4;

#ifdef NONMATCHING
// 104/117 identical, same size: retail leaves a nop in the beqz delay slot after the flags64 test where we
// hoist the lwc1 of D_0047FBC4 (||, nested else-if, non-const float, > vs < all tried)
Point3 Creature::getSmartRandomDestination(int range)
{
    float reach = range;
    if (homeRadius < reach)
        reach = (int)homeRadius;
    int span = (int)(reach * D_0047FBC0);
    Point3 *me = &pos;
    Point3 *center = &home;
    float dx = me->x - center->x;
    float dy = me->y - center->y;
    float dz = me->z - center->z;
    float distSq = dx * dx + dy * dy + dz * dz;
    Point3 dest;
    if ((float)(span * span) <= distSq) {
        dest = *center;
    } else if ((flags64 & 0x400000) && distSq > D_0047FBC4) {
        dest = *center;
    } else {
        for (int tries = 0; tries < 10; tries++) {
            dest.x = home.x + (float)((int)(eRand() & (span * 2)) - span);
            dest.y = home.y + (float)((int)(eRand() & (span * 2)) - span);
            dest.z = home.z;
            float h = worldFindStandHeight(world, dest, radius);
            if (pos.z - 12.0f < h && h < pos.z + 12.0f)
                break;
        }
    }
    return dest;
}
#endif

short Creature::creatureFindLeadYaw(GameObject *target, float speed)
{
    if (!target)
        return 0;
    Point3 lead = target->pos;
    if (target->flags & 0x40) {
        Point3 *tp = &target->pos;
        Point3 *mp = &pos;
        float dx = tp->x - mp->x;
        float dy = tp->y - mp->y;
        float scale = sqrtf(dx * dx + dy * dy) / speed;
        lead.x += ((Creature *)target)->vel2.x * scale;
        lead.y += ((Creature *)target)->vel2.y * scale;
    }
    short yaw = 0x4000 - iatan2(lead.x - pos.x, lead.y - pos.y);
    return yaw + (int)(eRand() % 1800) - 900;
}

int Creature::findEnemyLeadPosition(float speed, Point3 *out)
{
    if (!enemies.first)
        return 0;
    Creature *enemy = (Creature *)firstEnemy();
    Point3 *mp = &pos;
    Point3 lead = enemy->pos;
    float dx = lead.x - mp->x;
    float dy = lead.y - mp->y;
    float scale = sqrtf(dx * dx + dy * dy) / speed;
    lead.x += enemy->vel2.x * scale;
    lead.y += enemy->vel2.y * scale;
    lead.z += enemy->height * 0.5f;
    if (out)
        *out = lead;
    return 1;
}

int Creature::produceMeleeDamage(float reach, int minDamage, int maxDamage, int kind, int flagsArg,
                                 item::description *weapon)
{
    int result = 0;
    if (enemies.first) {
        GameObject *enemy = firstEnemy();
        Point3 tip;
        tip.x = pos.x + icos(heading) * reach;
        tip.y = pos.y + isin(heading) * reach;
        tip.z = pos.z;
        Point3 *ep = &firstEnemy()->pos;
        float dx = ep->x - tip.x;
        float dy = ep->y - tip.y;
        float dz = ep->z - tip.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) < 60.0f && !(firstEnemy()->flags & 8))
            result = gameAttackResolver(enemy, this, (float)minDamage, (float)maxDamage, kind, 0, 0, flagsArg,
                                        weapon, false);
    }
    return result;
}

void Creature::produceGeneralDamage(float minR, float maxR, short dir, short zone, int minDamage, int maxDamage,
                                    int kind, int flagsArg, item::description *weapon)
{
    GameObject *target;
    if (enemies.first && pointInZone(firstEnemy()->pos, minR, maxR, dir, zone))
        target = firstEnemy();
    else
        target = alternateEnemyInZone(minR, maxR, dir, zone);
    if (target)
        gameAttackResolver(target, this, (float)minDamage, (float)maxDamage, kind, 0, 0, flagsArg, weapon, false);
}

extern const double D_004607E8;
extern const float D_0047FBB0, D_0047FBB4;

#ifdef NONMATCHING
// 205/315 aligned, 0x4e8 vs 0x4cc: structure agrees (charmed box search / player scan); float registers
// (minR f23, maxR f21 in retail) and `this` (s1 in retail) are allocated differently, rasolve finds no exact order.
GameObject *Creature::alternateEnemyInZone(float minR, float maxR, short dir, short zone)
{
    GameObject *best = 0;
    if (charmTimer) {
        GameObject *list[128];
        float bestDist = maxR * maxR;
        int bestScore = 0;
        float half = maxR * D_004607E8;
        Point3 lo, hi;
        Point3 *plo = &lo, *phi = &hi;
        float hx = pos.x + half;
        float hy = pos.y + half;
        float hz = pos.z + half;
        float lx = pos.x - half;
        float ly = pos.y - half;
        float lz = pos.z - half;
        plo->x = lx;
        lo.y = ly;
        lo.z = lz;
        phi->x = hx;
        hi.y = hy;
        hi.z = hz;
        objectFindInBox(lo, hi, list, 128);
        for (int i = 0; list[i]; i++) {
            int score = isEnemy(list[i]);
            if (!score)
                continue;
            Point3 *me = &pos;
            Point3 *op = &list[i]->pos;
            float dx = me->x - op->x;
            float dy = me->y - op->y;
            float dz = me->z - op->z;
            float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < minR * minR)
                continue;
            Point3 d;
            d.x = op->x - me->x;
            d.y = op->y - me->y;
            d.z = (op->z + list[i]->height * 0.5f) - (me->z + height * 0.5f);
            short ang = 0x4000 - iatan2(d.x, d.y);
            int a = (short)(ang - dir);
            a = a < 0 ? -a : a;
            if (zone < a)
                continue;
            Point3 from = *me;
            from.z += height * 0.5f;
            float hit = worldHitscan(world, from, d, D_0047FBB0, 3);
            if (hit >= 0 && hit <= 1.0f)
                continue;
            if (d2 < bestDist)
                score++;
            if (hurtBy.first && list[i] == (GameObject *)hurtBy.first->object)
                score++;
            if (enemies.first && list[i] == (GameObject *)enemies.first->object)
                score++;
            if (score > bestScore || (score == bestScore && d2 < bestDist)) {
                best = list[i];
                bestDist = d2;
                bestScore = score;
            }
        }
        return best;
    }
    float bestDist = maxR;
    for (int i = 0; i < nmPlayers; i++) {
        if (!player[i].object || (player[i].object->flags & 8))
            continue;
        Point3 d;
        d.x = player[i].object->pos.x - pos.x;
        d.y = player[i].object->pos.y - pos.y;
        d.z = (player[i].object->pos.z + player[i].object->height * 0.5f) - (pos.z + height * 0.5f);
        short ang = 0x4000 - iatan2(d.x, d.y);
        int a = (short)(ang - dir);
        a = a < 0 ? -a : a;
        if (a < zone) {
            Point3 *me = &pos;
            Point3 *op = &player[i].object->pos;
            float dx = me->x - op->x;
            float dy = me->y - op->y;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist < bestDist && dist < maxR + player[i].object->radius && minR - player[i].object->radius <= dist) {
                Point3 from = *me;
                from.z += height * 0.5f;
                float hit = worldHitscan(world, from, d, D_0047FBB4, 3);
                if (hit < 0 || hit > 1.0f) {
                    bestDist = dist;
                    best = player[i].object;
                }
            }
        }
    }
    return best;
}
#endif

#ifdef NONMATCHING
// 178/188 identical, same size: retail keeps start.y in $f2 and start.z in $f1 (ours the other way round) in the
// hitscan setup; rasolve: partial (183/188), permuter 2 min: no exact result.
void RandomTeleportSpell(GameObject *obj, Point3 *lookAt, float dist)
{
    int step = 0x800;
    if (syncRand() & 1)
        step = -0x800;
    Point3 start = obj->pos;
    start.z += 12.0f;
    short bestAng = obj->heading;
    short ang = bestAng;
    float bestHit = 0.0f;
    float zero = bestHit;
    Point3 dest;
    Point3 delta;
    Point3 *pdelta = &delta;
    Point3 *pdest = &dest;
    for (int tries = 0; tries < 32; tries++) {
        dest.x = start.x + icos(ang) * dist;
        dest.y = start.y + isin(ang) * dist;
        delta.y = dest.y - start.y;
        dest.z = start.z;
        pdelta->x = pdest->x - start.x;
        delta.z = zero;
        float hit = worldHitscan(world, start, delta, 1200.0f, 0);
        if (hit < zero || hit > 1.0f)
            hit = 1.0f;
        if (hit > bestHit) {
            dest.x = start.x + icos(ang) * dist * hit;
            dest.y = start.y + isin(ang) * dist * hit;
            dest.z = start.z;
            float h = worldFindHeight(world, dest, obj->radius);
            if (obj->pos.z - 12.0f < h && h < obj->pos.z + 12.0f) {
                bestHit = hit;
                bestAng = ang;
            }
        }
        if (bestHit == 1.0f)
            break;
        ang = ang + step;
    }
    dest.x = obj->pos.x + icos(bestAng) * dist * bestHit;
    dest.y = obj->pos.y + isin(bestAng) * dist * bestHit;
    dest.z = obj->pos.z;
    obj->pos = dest;
    objectUpdateInGrid(obj);
    if (lookAt)
        obj->heading = iatan2(lookAt->y - obj->pos.y, lookAt->x - obj->pos.x);
}
#endif

extern const float D_0047FC60;

#ifdef NONMATCHING
// 207/231 aligned, 0x394 vs 0x39c: structure matches (knockback move, dust particle loop); registers of the
// particle loop differ (retail: s0 = &dir, s4 = &p, s1 = 12, s2 = counter, s5 = hi(fxDust)); rasolve: partial.
void Creature::slideBack(float dt)
{
    float zero = 0.0f;
    if (zero < dt) {
        if (slideSpeed == zero)
            return;
        if (flags & 2)
            return;
        float px = icos(hurtDir) * slideSpeed;
        float py = isin(hurtDir) * slideSpeed;
        Point3 push;
        push.z = zero;
        px = px * dt;
        py = py * dt;
        push.x = px;
        push.y = py;
        Point2 saved = vel;
        Point2 noneBuf;
        Point2 *none = &noneBuf;
        none->x = zero;
        noneBuf.y = zero;
        vel = *none;
        short savedTurn = turnRate;
        turnRate = 0;
        int hit = move2(push);
        vel = saved;
        turnRate = savedTurn;
        if (zero < slideSpeed)
            slideSpeed = slideSpeed - 2.0f;
        if (slideSpeed < zero)
            slideSpeed = zero;
        if (quiet)
            return;
        if (hit & 3)
            return;
        for (int n = 1; n >= 0; n--) {
            Point3 at;
            at.x = pos.x - radius * 0.5f + (float)((int)eRand() % (int)radius);
            at.y = pos.y - radius * 0.5f + (float)((int)eRand() % (int)radius);
            at.z = pos.z + (float)(int)(eRand() % 10);
            Point3 dirBuf;
            Point3 *dir = &dirBuf;
            do {
                dir->x = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                dir->y = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
                dir->z = (float)(int)eRand() * (1.0f / 65536.0f) * 2.0f - 1.0f;
            } while (dir->x * dir->x + dir->y * dir->y + dir->z * dir->z > 1.0f);
            dir->x = dir->x * D_0047FC60;
            dir->y = dir->y * D_0047FC60;
            dir->z = dir->z * D_0047FC60;
            Point3 p;
            p.x = (float)((int)(eRand() % 12) - 6) + at.x;
            p.y = (float)((int)(eRand() % 12) - 6) + at.y;
            p.z = (float)((int)(eRand() % 12) - 6) + at.z;
            if (levelFlags & 0x100)
                addEffect(0x11, p);
            else
                P_AddParticle(&fxDust, &p, dir, 0.0f);
        }
    }
}
#endif

// Three sweeps of `radius` along `ang`: from the point itself and from the points a `lateral` distance to
// either side; the result is the shortest fraction (0..1) any of them gets. The probes are pathIsClear expanded
// inline (probePath); `from` is used through `&from` so no extra copy of it is made, and the last probe
// reuses `r` (found by the permuter farm).
float Creature::pathIsClearForRadius(Point3 from, float lateral, short ang, float radius)
{
    Point3 *pf = &from;
    Point3 left = *pf;
    Point3 right = *pf;
    left.x = pf->x + icos(ang - 0x4000) * lateral;
    left.y = pf->y + isin(ang - 0x4000) * lateral;
    right.x = pf->x + icos(ang + 0x4000) * lateral;
    right.y = pf->y + isin(ang + 0x4000) * lateral;
    float a = probePath(this, *pf, ang, radius);
    float result = a;
    float r = probePath(this, left, ang, radius);
    if (r < a)
        result = r;
    float r3 = probePath(this, right, ang, radius);
    r = r3;
    if (r < result)
        result = r;
    return result;
}

extern const char D_00460830[];  // "foly_wtrsplash_sml%d.anm"
extern const char D_00483800[];  // "fx.lmp"
extern const float D_0047FC24, D_0047FC28, D_0047FC2C, D_0047FC30, D_0047FC34, D_0047FC38, D_0047FC3C, D_0047FC40,
    D_0047FC44;

#ifdef NONMATCHING
// 301/418 aligned, 0x67c vs 0x698, same frame size but retail's locals end 16 bytes lower (s0 saved at sp+496,
// ours 512). The zero vectors are built through a pointer for x like retail (`Point3`/`Point2` aggregate
// initialisers become memset here). The object-overlap loop (flag tests, push) is the least certain part;
// retail's near[] is 16 entries (objectFindInBox max 16) and touched[] 96 bytes.
// Moves the creature by `delta` (plus its velocity): water splashes, collision with the world and with other
// objects (pushing apart, standing on top), gravity. Returns bit 1 when the world was hit, 2 when objects were,
// 4 when it landed.
int Creature::move2(Point3 delta)
{
    if (processing & 8)
        return 0;
    delta.x += vel.x * 60.0f;
    delta.y += vel.y * 60.0f;
    heading += turnRate;
    if (stateTimer) {
        float z = 0.0f;
        Point3 stopBuf;
        Point3 *stop = &stopBuf;
        stop->x = z;
        stopBuf.y = z;
        stopBuf.z = z;
        delta = *stop;
    }
    float zero = 0.0f;
    Point2 noneBuf;
    Point2 *none = &noneBuf;
    none->x = zero;
    noneBuf.y = zero;
    vel2.x = delta.x;
    vel2.y = delta.y;
    vel = *none;
    turnRate = 0;
    if (flags64 & 0x100000) {
        quiet = 0;
    } else if (quiet) {
        int wet = 1;
        if (moveSpeed < D_0047FC24) {
            if (!(frameNm & 0xF))
                wet = worldPerturbWater(world, pos, 300.0f, 12.0f);
        } else
            wet = worldPerturbWater(world, pos, 300.0f, 12.0f);
        if (!wet)
            quiet = 0;
    } else if (!((frameNm ^ frameSlot) & 7)) {
        if (worldCheckForWater(world, pos, 12.0f, 0)) {
            char name[80];
            quiet = 1;
            eRand();
            sprintf(name, D_00460830, 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00483800, name), this, D_0047FC28);
            worldPerturbWater(world, pos, D_0047FC2C, 24.0f);
        }
    }
    int result = 0;
    delta.x *= D_0047FC30;
    delta.y *= D_0047FC30;
    delta.z *= D_0047FC30;
    float eps = D_0047FC34;
    float top = D_0047FC38;
    Point3 hit;
    if (delta.x * delta.x + delta.y * delta.y > eps) {
        result = objectMoveWithWorldCollision(&pos, delta, radius, 3, &hit) != 0;
        objectUpdateInGrid(this);
    }
    Point3 lo, hi;
    GameObject *near[16];
    lo.x = pos.x - radius;
    lo.y = pos.y - radius;
    lo.z = pos.z - 1000.0f;
    hi.x = pos.x + radius;
    hi.y = pos.y + radius;
    hi.z = pos.z + 1000.0f;
    objectFindInBox(lo, hi, near, 16);
    GameObject *touched[24];
    int n = 0;
    float headZ = pos.z + height;
    for (int i = 0; near[i]; i++) {
        GameObject *o = near[i];
        if (o->flags & 1)
            continue;
        if (o == this)
            continue;
        float dx = pos.x - o->pos.x;
        float dy = pos.y - o->pos.y;
        float dist = sqrtf(dx * dx + dy * dy);
        if (!(dist + eps < radius + o->radius))
            continue;
        bool pushed = false;
        if ((o->flags | flags) & 0x10) {
            float oz = o->pos.z;
            if (headZ < oz + 3.0f)
                continue;
            float oTop = oz + o->height;
            if (oTop < pos.z)
                continue;
            if (oTop - pos.z < 5.0f) {
                if (!(o->flags & 0x200) && !(flags & 0x400)) {
                    if (top < oTop)
                        top = oTop;
                    continue;
                }
                pushed = true;
            }
        }
        if (!pushed && !(o->flags & 0x200) && !(flags & 0x401) && fabsf(dist) > eps) {
            Point3 push;
            float scale = (radius + o->radius - dist) / dist;
            push.x = dx * scale;
            push.y = dy * scale;
            push.z = 0.0f;
            objectMoveWithWorldCollision(&pos, push, radius, 3, 0);
            objectUpdateInGrid(this);
        }
        result |= 2;
        o->msg_collision(this);
        touched[n++] = o;
    }
    touched[n] = 0;
    float ground = worldFindStandHeight(world, pos, radius);
    if (ground < top)
        ground = top;
    float vz = f30 - D_0047FC3C;
    pos.z += vz * D_0047FC40;
    f30 = vz;
    if (pos.z - D_0047FC44 <= ground) {
        pos.z = ground;
        if (vz < 0.0f) {
            f30 = 0.0f;
            result |= 4;
        }
    }
    if (result & 1)
        msg_collisionWorld(hit);
    if (result & 2)
        msg_moveCollision(touched);
    return result;
}
#endif

extern const float D_0047FC48, D_0047FC4C;

#ifdef NONMATCHING
// 342/389 aligned, 0x618 vs 0x624, frame 0x100 vs 0x110: same opening problem as steerToPosition (retail
// presets $v0 = 1 for the shared `return 1` exit before the distance maths and computes d through a hoisted
// pointer); the rest of the control flow agrees.
// Walk towards `target`, steering round walls and, when the straight line is blocked, following route
// points; also notices when the creature is stuck and moves it to an empty spot. Returns 1 when already
// there.
int Creature::steerAndRouteToPosition(Point3 target)
{
    Point3 dest = target;
    Point3 d;
    Point3 *pd = &d;
    Point3 *me = &pos;
    pd->x = target.x - me->x;
    d.y = target.y - me->y;
    d.z = target.z - me->z;
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < radius)
        return 1;
    if (!((frameNm ^ frameSlot) & 7) && dist < radius + radius) {
        int a = iatan2(d.y, d.x) - heading;
        a = a < 0 ? -a : a;
        if (a >= 0x4001)
            return 1;
    }
    Point3 from;
    from.x = pos.x;
    from.y = pos.y;
    from.z = pos.z + 13.0f;
    float clear = worldHitscan(world, from, d, D_0047FC48, 3);
    if (!processing && !((frameNm ^ frameSlot) & 7)) {
        float reach = radius + 10.0f;
        steer = wallAndObjectSteering(this, dist > reach ? reach : dist, radius + radius, 0);
    }
    if (steer.x != 0.0f && steer.y != 0.0f) {
        dest = steer;
        dest.x = dest.x + pos.x;
        dest.y = dest.y + pos.y;
        dest.z = dest.z + pos.z;
    } else {
        if (stunStart > stuckCheckFrame) {
            clear = 0.5f;
            if (!routeSideFlag)
                clear = 1.5f;
        }
        if (0.0f <= clear && clear <= 1.0f) {
            dest = getCurrentRoutePoint();
            for (int tries = 0; tries < 16; tries++) {
                if (dest.x == -1.0f || dist2D(&dest, &pos) < radius || routeRetryFrame < frameNm) {
                    routeRetryFrame = frameNm + 180;
                    getNextRoutePoint(&dest, target, radius, 0.0f, 0);
                    if (dest.x == -1.0f)
                        break;
                } else
                    break;
            }
            if (dest.x == -1.0f)
                dest = target;
        }
    }
    int turn = (short)turnToFace(0, dest);
    turn = turn < 0 ? -turn : turn;
    float speed = moveSpeed;
    if (turn >= 0x3E81) {
        Point2 *pv = &vel;
        speed = speed * 0.5f;
        pv->x = pv->x * 0.5f;
        pv->y = pv->y * 0.5f;
    }
    if ((unsigned char)slowPct - 1 < 0x3C)
        speed = speed * ((float)(0x3C - slowPct) * D_0047FC4C);
    Point3 mv;
    float vx = icos(heading) * speed;
    float vy = isin(heading) * speed;
    mv.x = vx;
    mv.y = vy;
    mv.z = 0;
    move2(mv);
    Point3 *last = &lastPos;
    if (cutMode || distSq(&pos, last) > 5.0f) {
        lastPos = pos;
        lastMoveFrame = stunStart;
    } else if (stuckCheckFrame < stunStart && lastMoveFrame < stunStart - 300) {
        stuckCheckFrame = stunStart + 240;
        if (0.0f <= clear && clear <= 1.0f)
            routeSideFlag = 0;
        else
            routeSideFlag = 1;
    } else if (stuckCheckFrame == stunStart && lastMoveFrame < stunStart - 300) {
        char found = 0;
        Point3 spot = objectFindEmptySpot(pos, (int)radius, 0x48, &found);
        if (found) {
            pos = spot;
            objectUpdateInGrid(this);
        }
    }
    return 0;
}
#endif

extern const float D_0047FC50;

#ifdef NONMATCHING
// 157/184 aligned (112 identical), 0x2e4 vs 0x2e8: control flow and fields agree; from here on only retail presets
// $v0 = 1 before the distance maths (shared exit for the three `return 1`s) and takes `d` through a hoisted
// pointer. The permuter farm's isin-first idea became vx/vy locals (flee2 has the same ending); `vel` through a
// Point2 pointer and `dist > reach ? reach : dist` fixed the min.s operand order.
int Creature::steerToPosition(Point3 target)
{
    Point3 dest = target;
    Point3 d;
    Point3 *pd = &d;
    Point3 *me = &pos;
    pd->x = target.x - me->x;
    d.y = target.y - me->y;
    d.z = target.z - me->z;
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < radius)
        return 1;
    if (!((frameNm ^ frameSlot) & 7) && dist < radius + radius) {
        int a = iatan2(d.y, d.x) - heading;
        a = a < 0 ? -a : a;
        if (a >= 0x4001)
            return 1;
    }
    if (!processing && !((frameNm ^ frameSlot) & 0x1F)) {
        float reach = radius + 10.0f;
        steer = wallAndObjectSteering(this, dist > reach ? reach : dist, radius + radius, 0);
    }
    if (steer.x != 0.0f && steer.y != 0.0f) {
        dest = steer;
        dest.x = dest.x + pos.x;
        dest.y = dest.y + pos.y;
        dest.z = dest.z + pos.z;
    }
    int turn = (short)turnToFace(0, dest);
    turn = turn < 0 ? -turn : turn;
    float speed = moveSpeed;
    if (turn >= 0x3E81) {
        Point2 *pv = &vel;
        speed = speed * 0.5f;
        pv->x = pv->x * 0.5f;
        pv->y = pv->y * 0.5f;
    }
    if ((unsigned char)slowPct - 1 < 0x3C)
        speed = speed * ((float)(0x3C - slowPct) * D_0047FC50);
    Point3 mv;
    float vx = icos(heading) * speed;
    float vy = isin(heading) * speed;
    mv.x = vx;
    mv.y = vy;
    mv.z = 0;
    move2(mv);
    return 0;
}
#endif

extern const float D_0047FC5C;

#ifdef NONMATCHING
// 95/254 identical, 0x450 vs 0x408 (aligned 164/270): the picks, home check, steering and speed code agree; retail
// keeps `from` in s6 with &pos hoisted into s0 and the stack temp for from->pos in s4 (we hoist from+16 instead),
// loads the -1 constant after goal->x, and loads radius after the first subtraction of dist2D.
// Run away from `from`: keep a random destination near home (re-picked when reached), steer around walls, or
// follow the route points leading away from the threat.
void Creature::flee2(GameObject *from)
{
    if (!from)
        return;
    Point3 *goal = &routeTarget;
    if ((goal->x == -1.0f && goal->y == -1.0f) || dist2D(goal, &pos) < radius) {
        *goal = getSmartRandomDestination(300);
    } else {
        Point3 *me = &pos;
        Point3 *h = &home;
        float hx = me->x - h->x;
        float hy = me->y - h->y;
        float hz = me->z - h->z;
        if (homeRadius * homeRadius - 400.0f < hx * hx + hy * hy + hz * hz)
            *goal = *h;
    }
    if (!((frameNm ^ frameSlot) & 7))
        steer = wallAndObjectSteering(this, radius + 10.0f, radius + radius, 0);
    if (steer.x != 0.0f && steer.y != 0.0f) {
        Point3 dest = steer;
        dest.x = dest.x + pos.x;
        dest.y = dest.y + pos.y;
        dest.z = dest.z + pos.z;
        turnToFace(0, dest);
    } else {
        Point3 next = getCurrentRoutePoint();
        int tries = 0;
        while (next.x == -1.0f || dist2D(&next, &pos) < radius) {
            getNextRoutePoint(&next, from->pos, 0.0f, homeRadius, 1);
            if (next.x == -1.0f)
                break;
            if (++tries >= 16)
                break;
        }
        if (next.x == -1.0f)
            next = *goal;
        turnToFace(0, next);
    }
    float speed = moveSpeed;
    if ((unsigned char)slowPct - 1 < 0x3C)
        speed = speed * ((float)(0x3C - slowPct) * D_0047FC5C);
    float vx = icos(heading) * speed;
    float vy = isin(heading) * speed;
    Point3 mv;
    mv.x = vx;
    mv.y = vy;
    mv.z = 0;
    move2(mv);
}
#endif

extern const float D_0047FC54, D_0047FC58;

#ifdef NONMATCHING
// 278/300 aligned, 0x4b4 vs 0x4c0: logic agrees (distance is fabsf(sqrtf()), the last turnToFace's result is dropped
// so the turn stays 0; `from` is filled field by field, x through a pointer, which removed the hoisted &pos).
// What's left is the three turnToFace(0, <point>) paths: retail builds each argument copy straight in a2 and merges
// the jalr tail of three of them; we go through v0 and merge less (3 words more in retail).
// Chase `target`: steer around walls while it is far, else walk straight at it when the line is clear, else follow
// the route points (re-planned every 30 frames), then advance.
void Creature::persue2(GameObject *target, float unused, float reach, float shootRadius)
{
    if (!target)
        return;
    short turn = 0;
    Point3 d;
    d.x = target->pos.x - pos.x;
    d.y = target->pos.y - pos.y;
    d.z = (target->pos.z + 13.0f) - (pos.z + 13.0f);
    float dist = fabsf(sqrtf(d.x * d.x + d.y * d.y + d.z * d.z));
    if (!((frameNm ^ frameSlot) & 7)) {
        float ahead = radius + 10.0f;
        steer = wallAndObjectSteering(this, dist > ahead ? ahead : dist, radius + radius, target);
    }
    if (steer.x != 0.0f && steer.y != 0.0f && reach + 5.0f < dist) {
        Point3 dest = steer;
        dest.x = dest.x + pos.x;
        dest.y = dest.y + pos.y;
        dest.z = dest.z + pos.z;
        turn = turnToFace(0, dest);
    } else {
        Point3 from;
        Point3 *pf = &from;
        pf->x = pos.x;
        from.y = pos.y;
        from.z = pos.z + 13.0f;
        float hit = worldHitscan(world, from, d, D_0047FC54, 3);
        if (hit < 0.0f || hit > 1.0f) {
            turn = turnToFace(0, target->pos);
        } else {
            int tries;
            for (tries = 0; tries < 16; tries++) {
                if (routeTarget.x == -1.0f || dist2D(&routeTarget, &pos) < radius || routeRetryFrame < frameNm) {
                    routeRetryFrame = frameNm + 30;
                    getNextRoutePoint(&routeTarget, target->pos, reach, shootRadius, 0);
                    if (routeTarget.x == -1.0f)
                        break;
                } else
                    break;
            }
            if (routeTarget.x != -1.0f)
                turn = turnToFace(0, routeTarget);
            else
                turnToFace(0, target->pos);
        }
    }
    int a = turn < 0 ? -turn : turn;
    float speed = moveSpeed;
    if (a >= 0x3E81) {
        Point2 *pv = &vel;
        speed = speed * 0.5f;
        pv->x = pv->x * 0.5f;
        pv->y = pv->y * 0.5f;
    }
    if ((unsigned char)slowPct - 1 < 0x3C)
        speed = speed * ((float)(0x3C - slowPct) * D_0047FC58);
    if (reach + 5.0f < dist) {
        float vx = icos(heading) * speed;
        float vy = isin(heading) * speed;
        Point3 mv;
        mv.x = vx;
        mv.y = vy;
        mv.z = 0;
        move2(mv);
    }
}
#endif

#include "monsters.h"

// Common fields, then for a dead creature its death animation looked up by name in the resource map (the
// loop runs on a plain index: the entry is used again after it), the Orc tweak, boss extras and the packed
// flag byte. Creature::msg_save is the mirror.
int Creature::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    chunkSet = ((int *)buf)[-1];
    buf += 4;
    hitPoints = ((int *)buf)[-1];
    buf += 4;
    hasDialog = (int)objectSaveGetFromStringPool(((int *)buf)[-1]);
    vfnC8();
    if (hitPoints <= 0) {
        state = 10;
        flags |= 0x2009;
        objectRemoveFromRunList(this);
        buf += 4;
        const char *name = objectSaveGetFromStringPool(((int *)buf)[-1]);
        if (name) {
            int i;
            for (i = 1; resources[i].id; i++) {
                if (!strcmp((const char *)resources[i].id, name))
                    break;
            }
            if (resources[i].id) {
                animInitState(&animation);
                animAdd(&animation, (AnimationHeader *)resources[i].anim, 4);
                animSetToEnd(&animation);
                vfnC0();
            }
        }
        if (typeid(*this) == typeid(Orc))
            c28 = 0x46;
    }
    if (flags64 & 1) {
        buf += 4;
        maxHitPoints = ((int *)buf)[-1];
        buf += 4;
        int boss = ((int *)buf)[-1];
        miniboss = boss;
    }
    buf += 1;
    int busy = buf[-1];
    processing = busy;
    buf += 1;
    int bits = buf[-1];
    if (bits & 1)
        flags64 |= 0x1000000;
    if (bits & 2)
        flags64 |= 0x100000000LL;
    if (bits & 4)
        flags64 |= 0x400000;
    if (bits & 8)
        flags64 |= 0x800000;
    buf += 2;
    return buf - start;
}

// Saved state: chunk set, hit points, dialog string, (for a dead creature) the name of its death animation,
// (miniboss) max hit points and miniboss kind, processing, and the flag bits. msg_load reads the same layout.
int Creature::msg_save(char *buf)
{
    char *start = buf;
    *(int *)buf = chunkSet;
    buf += 4;
    *(int *)buf = (int)hitPoints;
    buf += 4;
    *(int *)buf = objectSaveAddToStringPool((const char *)hasDialog);
    buf += 4;
    if (hitPoints <= 0) {
        AnimData *cur = animation.slots[animation.count - 1].anim;
        int i;
        for (i = 1; resources[i].id; i++) {
            if (resources[i].anim == cur)
                break;
        }
        if (resources[i].id)
            *(int *)buf = objectSaveAddToStringPool((const char *)resources[i].id);
        else
            *(int *)buf = -1;
        buf += 4;
    }
    if (flags64 & 1) {
        *(int *)buf = (int)maxHitPoints;
        buf += 4;
        *(int *)buf = miniboss;
        buf += 4;
    }
    *buf = processing;
    buf += 1;
    long long f = flags64;
    char bits = 1;
    if (!(f & 0x1000000))
        bits = 0;
    if (f & 0x100000000LL)
        bits |= 2;
    if (f & 0x400000)
        bits |= 4;
    if (f & 0x800000)
        bits |= 8;
    *buf = bits;
    buf += 1;
    *(short *)buf = 0;
    buf += 2;
    return buf - start;
}

// The flag word is widened to 64 bits (retail keeps it in a 64-bit register).
// Kept at the end of the file: defined before msg_poke it changes msg_poke's code in the real (no-draft) build,
// although tools/match.py (which compiles the drafts too) still says OK.
int Creature::isEnemy(GameObject *o)
{
    long long f;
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
    } else if (!(f & 0x40) && !((Creature *)o)->charmTimer)
        return 0;
    if (f & 0x20) {
        long long v = ((Creature *)o)->flags64;
        if (v & 0x4000000)
            return 0;
        if (v & 0x800)
            return 0;
    }
    return (f & 0x40) ? 2 : 1;
}

extern const float D_0047FBB8, D_0047FBBC;

#ifdef NONMATCHING
// 280/303 aligned, same size: everything agrees except the float register numbering of the first block (the
// current enemy's distances: retail keeps the enemy's coordinates in $f1-$f3 and home-e in $f5/$f4/$f0, we get
// $f0-$f2 and $f4/$f5/$f3). isEnemy is the virtual at 0xA0; the lo/hi box is filled through pointers as in numInRegion.
// Pick the enemy to keep: the current one (or whoever hurt us) unless it is far from home, else the best enemy found
// near home (more weight for the current one and the attacker, then the closest).
void Creature::updateEnemy()
{
    if (processing)
        return;
    GameObject *target = 0;
    if (confuseTimer || (flags64 & 0x4000000)) {
        listDestroy(&enemies);
        enemies.first = 0;
    } else {
        if (enemies.first) {
            if (isEnemy(firstEnemy())) {
                target = firstEnemy();
                float meDist = distSq(&target->pos, &pos);
                float homeDist = distSq(&home, &target->pos);
                if (frameNm - 0x1E0 >= lastHurtFrame) {
                    if (homeRadius * homeRadius < homeDist) {
                        if (distSq(&pos, &home) < homeDist && target->radius + radius + 50.0f < meDist)
                            target = 0;
                    }
                }
            }
        }
        if (!target) {
            if (hurtBy.first) {
                if (isEnemy((GameObject *)hurtBy.first->object)) {
                    GameObject *h = (GameObject *)hurtBy.first->object;
                    float homeDist = distSq(&home, &h->pos);
                    float r2 = homeRadius * homeRadius;
                    if (r2 * D_0047FBB8 < homeDist) {
                        target = h;
                        float meDist = distSq(&h->pos, &pos);
                        if (frameNm - 0x1E0 >= lastHurtFrame && r2 < homeDist) {
                            if (distSq(&pos, &home) < homeDist && target->radius + radius + 50.0f < meDist)
                                target = 0;
                        }
                    }
                }
            }
        }
        if (!target || !((frameNm ^ frameSlot) & 0x1F)) {
            GameObject *list[128];
            Point3 lo, hi;
            float reach = homeRadius * D_0047FBBC;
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
}
#endif
