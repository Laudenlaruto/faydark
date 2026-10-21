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
    int charmable = f & 0x20;
    if (charmable && !sleeping)
        c->processing = (unsigned char)c->processing & 0xEF;
}
#endif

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
