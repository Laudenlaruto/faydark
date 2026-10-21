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
