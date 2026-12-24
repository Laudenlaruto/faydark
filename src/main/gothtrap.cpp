// GothTrap (main/GothTrap).
#include "gothtrap.h"

HackDoor::HackDoor(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    flags |= 1;
}

HateGate::HateGate(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    fD0 |= 1;
}

HateInto::HateInto(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    anim.count = 0;
    animAdd(&anim, f128, 1);
    fD0 |= 1;
}

void objectAddToRunList(GameObject *o);
float gameDifficultyScale();

struct _worldHeader;
extern _worldHeader *world;
int worldGetDoorHeight(_worldHeader *w, int door);

void worldSetDoorCollision(_worldHeader *w, int door, int on);
void worldMoveDoor(_worldHeader *w, int door, Point3 pos, short heading);
void worldSetDoorHeight(_worldHeader *w, int door, float h);

void HateBridge::setPassableState(bool passable)
{
    worldSetDoorCollision(world, doorId, 1);
    if (state == 0) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, 0.0f), 0);
        worldSetDoorHeight(world, doorId, baseHeight);
    }
    if (state == 1) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, -350.0f), 0);
        worldSetDoorHeight(world, doorId, baseHeight - 350.0f);
    } else if (state == 2) {
        worldSetDoorHeight(world, doorId, baseHeight + 256.0f);
    }
}

void GothTrap::setPassableState(bool passable)
{
    worldSetDoorCollision(world, doorId, 1);
    if (state == 0) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, 0.0f), 0);
        worldSetDoorHeight(world, doorId, baseHeight);
    }
    if (state == 1) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, -350.0f), 0);
        worldSetDoorHeight(world, doorId, baseHeight - 350.0f);
    } else if (state == 2) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, -350.0f), 0);
        worldSetDoorHeight(world, doorId, baseHeight + 256.0f);
    }
}

void HateHole::setPassableState(bool passable)
{
    if (state == 1) {
        worldMoveDoor(world, doorId, Point3(0.0f, 0.0f, -350.0f), 0);
        worldSetDoorHeight(world, doorId, doorHeight - 350.0f);
    } else if (state == 2) {
        worldSetDoorHeight(world, doorId, doorHeight + 256.0f);
    }
}

HateHole::HateHole(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    flags |= 1;
    doorHeight = worldGetDoorHeight(world, doorId);
    objectAddToRunList(this);
}

GothTrap::GothTrap(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    flags |= 1;
    objectAddToRunList(this);
    setPassableState(true);
}

EggSack::EggSack(char *name, Point3 pos, short heading, char **res) : AutoPropLP(name, pos, heading, res)
{
    for (int i = 0; i < 4; i++)
        tint[i] = 2;
    f13C |= 2;
}

AntTrap::AntTrap(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    flags |= 1;
    trapAnim = (AnimationHeader *)lumpFindResource(&modelName[0x21], "anttrapa.anm");
    if (trapAnim) {
        animInitState(&anim);
        animAdd(&anim, trapAnim, 4);
        animSetToEnd(&anim);
        anim.status |= 0x80;
        trapAnim->f14 = 1.0f;
        trapAnim->f18 = 1;
    }
}

HateBridge::HateBridge(char *name, Point3 pos, short heading, char **res) : AutoProp(name, pos, heading, res)
{
    flags |= 1;
    setPassableState(true);
    objectAddToRunList(this);
    c28 = -0x50;
}

void HateBridge::msg_run()
{
    int wasActive = f118;
    AutoProp::msg_run();
    f118 = objectActiveProcessing(this, f118, 1000) != 0;
    if (wasActive == 0) {
        if (f118)
            objectAlwaysDraw(this);
    } else if (f118 == 0)
        objectCancelAllAlwaysDraw();
}

extern ParticleDef HateGateParticle;
extern ParticleDef FireParticle;

// Sparks at every eighth point of the gate's shadow model, a different eighth each frame.
void HateGate::msg_run()
{
    AutoProp::msg_run();
    Point3 p;
    int n = modelGetNmShadowPoints(model);
    for (int i = frameNm & 7; i < n; i += 8) {
        Point3 zero(0.0f, 0.0f, 0.0f);
        float f;
        modelGetShadowPos(model, &anim, pos, heading, i, &p, &f, 0, 1.0f);
        Point3 jitter(2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f), 2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f),
                      2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f));
        p += jitter;
        P_AddParticle(&HateGateParticle, &p, &zero, 0.0f);
    }
}

#ifdef NONMATCHING
// 52/129 aligned, 0x1c0 vs 0x204: retail keeps both a pointer into list[] and the index (s0/s1, a 4th saved s3 in the
// second loop) and tests the flags with two separate andi; ours strength-reduces both loops to one pointer.
// While armed the trap hurts everything in its box; every thirtieth frame it plays its animation if something
// alive is in the way.
void AntTrap::msg_run()
{
    AutoProp::msg_run();
    if (fC0 & 1) {
        GameObject *list[128];
        Point3 hi, lo;
        lo.x = pos.x - radius;
        lo.y = pos.y - radius;
        lo.z = pos.z - radius;
        hi = Point3(pos.x + radius, pos.y + radius, pos.z + radius);
        objectFindInBox(lo, hi, list, 128);
        for (int i = 0; list[i]; i++) {
            if (!(list[i]->flags & 8)) {
                float damage = 2.0f * gameDifficultyScale();
                gameAttackResolver(list[i], this, damage, damage, 10000, 0, 0, 8, 0, false);
            }
        }
    }
    if (frameNm % 30 == 0 && (anim.status & 0x80)) {
        GameObject *list[128];
        Point3 hi, lo;
        lo.x = pos.x - radius;
        lo.y = pos.y - radius;
        lo.z = pos.z - radius;
        hi.x = pos.x + radius;
        hi.y = pos.y + radius;
        hi.z = pos.z + radius;
        objectFindInBox(lo, hi, list, 128);
        for (int i = 0; list[i]; i++) {
            if (!((list[i]->flags & 0x20)))
                continue;
            if ((list[i]->flags & 8))
                continue;
            animAddTransitionTo(&anim, trapAnim, 0.1f, 6);
        }
    }
}
#endif

// The same for the gate's entrance, every other point.
void HateInto::msg_run()
{
    AutoProp::msg_run();
    Point3 p;
    int n = modelGetNmShadowPoints(model);
    for (int i = frameNm & 1; i < n; i += 2) {
        Point3 zero(0.0f, 0.0f, 0.0f);
        float f;
        modelGetShadowPos(model, &anim, pos, heading, i, &p, &f, 0, 1.0f);
        Point3 jitter(2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f), 2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f),
                      2.0f * ((int)eRand() * 0.0000152587890625f - 0.5f));
        p += jitter;
        P_AddParticle(&FireParticle, &p, &zero, 0.0f);
    }
}
