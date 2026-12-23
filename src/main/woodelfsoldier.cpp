// Unit main/WoodElfSoldier.
#include "monsters.h"
#include "list.h"
#include "vec.h"

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void matRot(Matrix34 *m, int axis, short ang);

// Picks the model chunks of its variant (0: 0x80, 1: 0x100 and it becomes a commander, 3: 0x4000, else 0x200).
void WoodElfSoldier::initType()
{
    if (variant == 0) {
        chunkSet = 0x80;
    } else if (variant == 1) {
        addCommander();
        chunkSet = 0x100;
    } else if (variant == 3) {
        chunkSet = 0x4000;
    } else {
        chunkSet = 0x200;
    }
}

// Links itself and the commander found for it to each other (the list at 0x3C0 of each); 1 when there is one, else 0.
int WoodElfSoldier::joinCommander()
{
    WoodElfSoldier *c = findCommander();
    if (c) {
        listOnewayLink((ListHead *)((char *)this + 0x3C0), (ListHead *)c, c);
        listOnewayLink((ListHead *)((char *)c + 0x3C0), (ListHead *)this, this);
        return 1;
    }
    return 0;
}

// Cuts the mutual link to its commander: both lists (the commander's at 0x3C0 too) are destroyed and cleared.
void WoodElfSoldier::leaveCommander()
{
    if (*(ListNode **)((char *)this + 0x3C0)) {
        ListHead *mine = (ListHead *)((char *)this + 0x3C0);
        ListHead *other = (ListHead *)((char *)mine->first->object + 0x3C0);
        listDestroy(other);
        other->first = 0;
        listDestroy(mine);
        mine->first = 0;
    }
}

// Flies the arrow along its yaw (400 units a second, with a downward slope) and ends it when it drops below z = 0.
void WoodElfSoldier::moveArrow()
{
    if (arrowActive) {
        Point3 v(icos(arrowYaw) * 400.0f, isin(arrowYaw) * 400.0f, isin(-0x2000) * 400.0f);
        Point3 d = v * 0.0166666657f;
        arrowPos += d;
        if (arrowPos.z < 0.0f)
            arrowActive = 0;
    }
}

// Draws the flying arrow (the first global item's model) at its position, turned along its yaw and pitched down.
void WoodElfSoldier::drawArrow()
{
    if (arrowActive) {
        Matrix34 mat;
        matMakeTransYaw(&mat, arrowPos, arrowYaw - 0x4000);
        matRot(&mat, 0, -0x1C18);
        modelDraw((_modelHeader *)item::globalItem[0].resource0, (_texture *)item::globalItem[0].resource1, 3, arrowPos, &mat,
                  0, -1, 0, 0);
    }
}

extern const char D_004745E0[];         // "dialogScript"
extern const char D_00474580[];         // "swsh_arrow%d.anm"
extern const char D_00485920[];         // "fx.lmp"

// The shot: without a dialogScript tag it hides the quiver chunk and looses an arrow from its chest along its heading.
void WoodElfSoldier::msg_trigger(int id)
{
    if (!findTagString((char *)D_004745E0, 0)) {
        chunkSet &= ~0x400;
        activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
        Point3 at(pos.x, pos.y, pos.z + 58.0f);
        Point3 dir(icos(heading) * 400.0f, isin(heading) * 400.0f, 0.0f);
        char name[0x40];
        sprintf(name, D_00474580, (eRand() & 3) + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00485920, name), this, 1.0f);
        new (blockAlloc(sizeof(MissileWeapon)))
            MissileWeapon(0, (_modelHeader *)item::globalItem[0].resource0, (_texture *)item::globalItem[0].resource1, at, dir,
                          heading - 0x4000, this, 0, 0, statA, statB / 2, 0, 0, statC, 4, 0);
    } else {
        Creature::msg_trigger(id);
    }
}

// Takes itself out of the commander list: destroys the entry whose commander is this soldier.
void WoodElfSoldier::deleteCommander()
{
    for (int i = 0; i < 10; i++) {
        ListHead *e = &m_commanderList[i];
        if (e->first && e->first->object == this)
            listDestroy(e);
    }
}

// The nearest commander (within 600 units) that is not flagged 8 and has no soldier yet; leaves its own commander first.
WoodElfSoldier *WoodElfSoldier::findCommander()
{
    float best = 360000.0f;
    WoodElfSoldier *found = 0;
    if (*(ListNode **)((char *)this + 0x3C0))
        leaveCommander();
    ListHead *l = m_commanderList;
    for (int i = 9; i >= 0; i--, l++) {
        if (!l->first)
            continue;
        WoodElfSoldier *o = (WoodElfSoldier *)l->first->object;
        if (o->flags & 8)
            continue;
        if (*(ListNode **)((char *)o + 0x3C0))
            continue;
        Point3 *a = &pos;
        Point3 *b = &o->pos;
        float dx = a->x - b->x;
        float dy = a->y - b->y;
        float dz = a->z - b->z;
        float d = dx * dx + dy * dy + dz * dz;
        if (d < best) {
            found = o;
            best = d;
        }
    }
    return found;
}

#ifdef NONMATCHING
// Nonzero when the byte at 0x23A is set or the floor 30 units ahead, behind or to either side is more than 100 below it.
// Draft (107/163 aligned, size 0x27c vs 0x28c): retail adds the offset to a single Point3 copy of pos in place (the second
// probe through a temporary) and adds only x and y; the sequence of copies around the calls still differs.
int WoodElfSoldier::bNextToEdge()
{
    if (processing)
        return 1;
    Point3 base = pos;
    Point3 a(icos(0) * 30.0f, isin(0) * 30.0f, 0.0f);
    base += a;
    if (!(worldFindStandHeight(world, base, 10.0f) < pos.z - 100.0f))
        return 1;
    Point3 b(icos(0x4000) * 30.0f, isin(0x4000) * 30.0f, 0.0f);
    base = pos + b;
    if (!(worldFindStandHeight(world, base, 10.0f) < pos.z - 100.0f))
        return 1;
    Point3 c(icos(0x7FFF) * 30.0f, isin(0x7FFF) * 30.0f, 0.0f);
    base += c;
    if (!(worldFindStandHeight(world, base, 10.0f) < pos.z - 100.0f))
        return 1;
    Point3 d(icos(-0x4000) * 30.0f, isin(-0x4000) * 30.0f, 0.0f);
    base += d;
    return worldFindStandHeight(world, base, 10.0f) < pos.z - 100.0f;
}

// Draft, 170/197 aligned, same size (0x314): the control flow and stack slots match (a probe + `pos + Point3(...)` temporary);
// retail schedules the z store of each offset and the x/y adds differently (stores z before reloading probe.x/y).
// Picks the first of the four directions (0, 0x4000, 0x7FFF, -0x4000) whose point 30 units away has a drop of more than
// 100 below it (the last one when none does), makes it the wander target and turns towards it.
void WoodElfSoldier::TurnToFaceEdge()
{
    Point3 probe = pos;
    Point3 a(icos(0) * 30.0f, isin(0) * 30.0f, 0.0f);
    probe.x += a.x;
    probe.y += a.y;
    if (worldFindStandHeight(world, probe, 10.0f) < pos.z - 100.0f) {
        wanderTarget = probe;
    } else {
        probe = pos + Point3(icos(0x4000) * 30.0f, isin(0x4000) * 30.0f, 0.0f);
        if (worldFindStandHeight(world, probe, 10.0f) < pos.z - 100.0f) {
            wanderTarget = probe;
        } else {
            Point3 c(icos(0x7FFF) * 30.0f, isin(0x7FFF) * 30.0f, 0.0f);
            probe.x += c.x;
            probe.y += c.y;
            if (worldFindStandHeight(world, probe, 10.0f) < pos.z - 100.0f) {
                wanderTarget = probe;
            } else {
                Point3 d(icos(-0x4000) * 30.0f, isin(-0x4000) * 30.0f, 0.0f);
                probe.x += d.x;
                probe.y += d.y;
                if (worldFindStandHeight(world, probe, 10.0f) < pos.z - 100.0f)
                    wanderTarget = probe;
            }
        }
    }
    turnToFace(0, wanderTarget);
}

#endif

// Item 1 knocked off: each variant sets its chunk flag and drops two props (draw flags per variant), then the active chunks
// are worked out again.
void WoodElfSoldier::dropItem(int item)
{
    if (item == 1) {
        int propFlags = 0x4001;
        if (variant == 0) {
            chunkSet |= 0x800;
            PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x34000000, propFlags, 0, 1.0f);
            p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x40000000, propFlags, 0, 1.0f);
        }
        if (variant == 1) {
            chunkSet |= 0x1000;
            PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x1800000, propFlags, 0, 1.0f);
            p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x2000000, propFlags, 0, 1.0f);
        }
        if (variant == 2) {
            chunkSet |= 0x2000;
            PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x34000000, propFlags, 0, 1.0f);
            p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x180000, propFlags, 0, 1.0f);
        }
        if (variant == 3) {
            chunkSet |= 0x1000;
            PhProp *p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x1800000, propFlags, 0, 1.0f);
            p = (PhProp *)blockAlloc(sizeof(PhProp));
            if (p)
                new (p) PhProp(pos, heading, (_modelHeader *)resources[1].anim, &animation, (char *)resources[0].id,
                               (char *)resources[1].id, (char *)resources[2].id, 0x2000000, propFlags, 0, 1.0f);
        }
        activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    }
}

#ifdef NONMATCHING
extern GameObject::resourceMap wesResourceMap[];
extern const char D_00474540[];         // "woodelfsoldier"
extern const char D_00474550[];         // "woodelfarcher"
extern const char D_00474560[];         // "woodelfspear"
extern const char D_00474570[];         // "woodelfscout"
int strticmp(const char *a, const char *b);
void objectAddToRunList(GameObject *o);
void objectAddToSlowRunList(GameObject *o);

// Draft, 233/236 aligned, same size (0x3b0): retail makes the first three name tests branch-likely (the next test's lui in
// the delay slot); ours uses plain bnez with the same lui.
// Soldier, archer, spearman or scout (0 to 3: a random one that is mostly 0 unless the name says otherwise); the scout is
// run every frame, the others from the slow list.
WoodElfSoldier::WoodElfSoldier(Point3 pos, short h, char **tags, char *name)
    : Creature(pos, h, wesResourceMap, (float)(int)(eRand() % 14 + 4), tags)
{
    c28 = 0x28;
    moveSpeed = 100.0f;
    turnSpeed = 1.2f;
    radius = 20.0f;
    createdFrame = frameNm;
    flags64 |= 0x800040000LL;
    flags |= 0x1000000;
    f3C0.first = 0;
    active = 0;
    state = 0;
    arrowActive = 0;
    setParameters(2.0f, 2.0f, 0.3f, 0.3f, 1.0f, 1);
    charmTimer = -1;
    f3C8 = 0;
    variant = (unsigned short)(eRand() % 3);
    if (variant != 0) {
        if (eRand() % 3 != 0)
            variant = 0;
    }
    if (!strticmp(name, D_00474540))
        variant = 0;
    else if (!strticmp(name, D_00474550))
        variant = 1;
    else if (!strticmp(name, D_00474560))
        variant = 2;
    else if (!strticmp(name, D_00474570))
        variant = 3;
    initType();
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    setState(0);
    f100 = 0;
    if (variant == 3) {
        active = 1;
        objectAddToRunList(this);
    } else {
        objectAddToSlowRunList(this);
    }
    setAnimEventFlags(0x11, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x18, 0.48f, 1, 1.1f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x19, 3.15f, 1, 3.9f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x22, 0.3f, 1, 1.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x1B, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x23, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x26, 0.5f, 0x10, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

// Puts itself in the first free entry of the commander list.
// Draft: same rotated-loop problem as Orc::addCommander (see orc.cpp): retail enters the loop through a `b` to the i < 10
// test with the pointer step at the loop head; gcc rotates every for/while/do form into a top-tested loop.
void WoodElfSoldier::addCommander()
{
    ListHead *p = m_commanderList;
    int i = 0;
    while (i < 10) {
        i++;
        ListHead *q = p;
        if (!q->first) {
            listOnewayLink(q, (ListHead *)this, this);
            break;
        }
        p = q + 1;
    }
}
#endif
