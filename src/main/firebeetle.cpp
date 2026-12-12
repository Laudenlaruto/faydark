// FireBeetle, FireFly and beetleProjectile (main/FireBeetle).
#include "gameobject.h"
#include "monsters.h"

void beetleProjectile::msg_collision(GameObject *other)
{
    if (typeid(*other) == typeid(FireBeetle))
        return;
    MissileWeapon::msg_collision(other);
}

extern _texture *haloTexture4;
extern const float D_00481548;

// Hovers the beetle model on a bobbing path, draws a glow sprite at each wing and restores the position.
void FireFly::msg_draw()
{
    Point3 *pp = &pos;
    Point3 saved = *pp;
    pp->x += icos(stunStart * 1000) * 10.0f;
    pos.y += isin(stunStart * 1000) * 10.0f;
    pos.z += icos(stunStart * 1000) * 10.0f + 20.0f;
    {
        Point3 a;
        Point3 *ap = &a;
        float ax = icos(heading) * -5.0f;
        float ay = isin(heading) * -5.0f;
        ap->x = ax;
        ap->z = 30.0f;
        ap->y = ay;
        pp->x += ap->x;
        pp->y += ap->y;
        pp->z += ap->z;
    }
    P_FaceSprite(*pp, 5.0f, isin(frameNm << 14) * 1000.0f + D_00481548, 250, 150, 0, 40, haloTexture4, 0, 2);
    {
        Point3 b;
        Point3 *bp = &b;
        float bx = icos(heading) * -5.0f;
        float by = isin(heading) * -5.0f;
        bp->x = bx;
        bp->z = 30.0f;
        bp->y = by;
        pp->x -= bp->x;
        pp->y -= bp->y;
        pp->z -= bp->z;
    }
    ((FireBeetle *)this)->FireBeetle::msg_draw();
    *pp = saved;
}

#ifdef NONMATCHING
// The chunk of the model that the lost part (drawFlags) leaves behind.
static inline GutChunk *makeChunk(Creature *s, long drawFlags)
{
    GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
    if (chunk)
        new (chunk) GutChunk(s->pos, s->heading, (_modelHeader *)s->resources[1].anim, &s->animation,
                             (char *)s->resources[0].id, (char *)s->resources[1].id, (char *)s->resources[2].id, drawFlags, 7, 2,
                             1.0f);
    return chunk;
}

// Marks body part `part` (2 to 7) as lost and throws it off as a gut chunk, hopping up.
// Identical to retail but for the jump-table address: our switch emits its own .rodata table, retail's is jtbl_00470560 in
// the migrated rodata, so it stays out of the build until rodata is migrated (like Ant::loseBodyPart).
void FireBeetle::loseBodyPart(int part)
{
    long drawFlags = 0;
    switch (part) {
    case 2:
        chunkSet |= 2;
        drawFlags = 4;
        break;
    case 3:
        chunkSet |= 4;
        drawFlags = 6;
        break;
    case 4:
        chunkSet |= 8;
        drawFlags = 0x40;
        break;
    case 5:
        chunkSet |= 0x10;
        drawFlags = 0xC00;
        break;
    case 6:
        chunkSet |= 0x20;
        drawFlags = 0x80;
        break;
    case 7:
        chunkSet |= 0x40;
        drawFlags = 0x300;
        break;
    }
    GutChunk *chunk = makeChunk(this, drawFlags);
    if (chunk)
        chunk->body.vel.z += 2.0f;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
}
#endif

// A fireball of the beetle: a missile weapon with no model or sounds, linked to its owner; f1C8 keeps its animation.
beetleProjectile::beetleProjectile(Point3 at, Point3 dir, int h, Creature *owner, int a, int b, int c, int d, int e,
                                   AnimationHeader *hdr)
    : MissileWeapon(0, 0, 0, at, dir, h, owner, 0, 0, a, b, c, d, e, 4, 0)
{
    ListHead *links = &f1C4;
    links->first = 0;
    if (owner)
        listOnewayLink(links, (ListHead *)owner, owner);
    f1C8 = (int)hdr;
}

#ifdef NONMATCHING
// MATCHES in tools/match.py with `others[i]->...` (instead of a byte-offset slot pointer), but listing it in config/decompiled.txt
// breaks the image the same way as loseBodyPart (bitoff 3880 bytes shorter, atanhi at 0x47caf0 instead of 0x47da18): the typeid
// data of the per-function object. Re-list it when that is fixed.
// While it is in state 13 everything it touches that is not another beetle of its kind is hurt by 4 to 11; once it has
// touched something that cannot take part in the fight (flag 4 clear) and still has enemies, it is deleted. Otherwise the
// common handling.
void FireBeetle::msg_moveCollision(GameObject **others)
{
    if (state == 13) {
        int ok = 1;
        int i = 0;
        if (*(int *)others) {
            do {
                if (typeid(*others[i]) != typeid(*this)) {
                    if (!(others[i]->flags & 4))
                        ok = 0;
                    others[i]->msg_hurt((float)(int)((eRand() & 7) + 4), this, 0x40001);
                }
                i++;
            } while (others[i]);
        }
        if (enemies.first && !ok)
            setState(3);
    } else {
        Creature::msg_moveCollision(others);
    }
}
#endif

#ifdef NONMATCHING
// 78/153 aligned, 0x260 vs 0x24c: retail's frame is 16 bytes larger (separate Point3 temporaries per steer call and for the
// hover target), the conditional move for the turn direction also differs.
// Alternates between circling a point 100 units to the side of its heading and wandering to random destinations.
void FireFly::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    Point3 *pp = &pos;
    objectActivationCheck(600);
    creatureAdvanceAnimation(1.0f);
    slideBack(1.0f);
    if (hoverTimer < stunStart) {
        int next = stunStart + 30;
        if (!hovering) {
            short h = heading;
            short a = h + 0x2000;
            if (eRand() & 1)
                a = h - 0x2000;
            Point3 t;
            float cx = icos(a);
            t.y = pp->y + isin(a) * 100.0f;
            t.x = pp->x + cx * 100.0f;
            t.z = pp->z;
            hoverTarget = t;
            next = stunStart + 20;
        }
        hoverTimer = next;
        hovering ^= 1;
    }
    int arrived;
    if (hovering)
        arrived = steerAndRouteToPosition(hoverTarget);
    else
        arrived = steerAndRouteToPosition(wanderTarget);
    if (arrived || *(int *)&f100 < stunStart) {
        resetRouting();
        Point3 dest = getSmartRandomDestination(300);
        Point3 chosen = dest;
        wanderTarget = chosen;
        *(int *)&f100 = stunStart + eRand() % 3 + 300;
    }
    homePos = *pp;
}
#endif

#ifdef NONMATCHING
extern const float D_00481540;
extern const float D_00481544;
void animRandomizeTime(AnimationState *a);
void objectAddToSlowRunList(GameObject *o);

// 49/123 aligned, 0x1ec vs 0x1e4: our frame is 16 bytes larger (an extra saved register and Point3 temporary), so the whole
// prologue and the order of the light stores are off. In the NONMATCHING build FireFly derives from FireBeetle (retail calls
// its constructor); the build-visible class stays on Creature.
// A FireBeetle body that flies: a firefly carries a small light (at 0x428, filled in by hand rather than constructed).
FireFly::FireFly(Point3 at, short h, char **tags) : FireBeetle(at, h, tags, 0)
{
    Point3 spot = at;
    Light *l = (Light *)((char *)this + 0x428);
    l->castsFloorLight = 0;
    homePos = spot;
    l->worldCol[2] = 50;
    l->colB = 50;
    l->worldRadius = 120.0f;
    l->worldDirZ = D_00481540;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->radius = 120.0f;
    l->intensity = D_00481540;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    setParameters(D_00481544, 1.0f, 2.0f, 1.0f, 1.0f, 1);
    moveSpeed = 160.0f;
    turnSpeed = 20.0f;
    radius = 12.0f;
    createdFrame = frameNm;
    speedScale = 0.5f;
    flags64 |= 0x101000;
    state = 1;
    fAC = 0x12;
    *(int *)&f100 = 0x168;
    active = 0;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[8].anim, 1);
    animRandomizeTime(&animation);
    objectAddToSlowRunList(this);
    Light *after = (Light *)((char *)this + 0x428);
    after->worldCol[0] = 0x33;
    after->worldCol[1] = 0x27;
    after->worldCol[2] = 0x12;
    after->worldCol[3] = 0;
    finishConstruction();
}
#endif

// Wobbles while charging (state 13); in state 14 glows for about a second, and the ambient light follows its own offset.
void FireBeetle::msg_draw()
{
    Point3 *pp = &pos;
    Point3 saved = *pp;
    if (state == 13) {
        pp->x += icos(stunStart * 1500) * 3.0f;
        pos.y += isin(stunStart * 1500) * 3.0f;
        pos.z += icos(stunStart * 1500) * 5.0f;
    }
    if (state == 14) {
        short c0[4] = {0xFA, 0xDD, 0x3D, 0x60};
        short c1[4] = {0x96, 0x84, 0x25, 0x17};
        int t = frameNm - createdFrame;
        if (t < 16)
            fxRunCreatureGlow(this, (_modelHeader *)resources[1].anim, &animation, *pp, heading, &fx, 0.0f, 1.0f, 0.0f, c0,
                              c1, 0, 0.25f, -2000);
        else if (t >= 41)
            fxRunCreatureGlow(this, (_modelHeader *)resources[1].anim, &animation, *pp, heading, &fx, 0.0f, 1.0f, 0.0f, c0,
                              c1, 2, 0.25f, -2000);
        else
            fxRunCreatureGlow(this, (_modelHeader *)resources[1].anim, &animation, *pp, heading, &fx, 0.0f, 1.0f, 0.0f, c0,
                              c1, 1, 1.0f, -2000);
        short amb[4];
        for (int j = 0; j < 4; j++)
            amb[j] = (int)ambientOffset[j];
        lightSetAmbientOffset(amb);
    }
    draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    lightResetOptionalParams();
    *pp = saved;
}

#ifdef NONMATCHING
extern ParticleDef fuseParticle asm("fuseParticle_007D72B0");
extern ParticleDef smokeParticle asm("smokeParticle_007D7300");
extern const float D_0048154C;
extern const float D_00481550;
extern const float D_00481554;
void floorAdd(Point3 pos, short heading, float size, int a, int b);

// Sparks and smoke trail behind the fireball, which falls (gravity D_00481554 on z) and moves; once it has hit something
// (frame past f_EC) it plays its sound, scatters five loose fires and scorch marks around it and deletes itself.
void beetleProjectile::msg_run()
{
    Point3 *pp = &pos;
    Point3 v;
    for (int n = 0; n < 2; n++) {
        do {
            v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        if (v.z < 0.0f)
            v.z = -v.z;
        v.x *= 5.0f;
        v.y *= 5.0f;
        v.z = v.z * 5.0f * 5.0f;
        P_AddParticle(&fuseParticle, pp, &v, 0.0f);
    }
    do {
        v.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        v.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
        v.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
    if (v.z < 0.0f)
        v.z = -v.z;
    v.x *= D_0048154C;
    v.y *= D_0048154C;
    v.z = v.z * D_0048154C * D_00481550;
    P_AddParticle(&smokeParticle, pp, &v, 0.0f);
    f1AC.z -= D_00481554;
    Point3 d = f1AC;
    if (move(d))
        *(int *)((char *)this + 0xEC) = 0;
    if (frameNm >= *(int *)((char *)this + 0xEC)) {
        soundPlaySequence((AnimationHeader *)f1C8, this, 1.0f);
        for (int n = 0; n < 5; n++) {
            Point3 pt;
            do {
                pt.x = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
                pt.y = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
                pt.z = 2.0f * ((float)(int)eRand() * (1.0f / 65536.0f)) - 1.0f;
            } while (pt.x * pt.x + pt.y * pt.y + pt.z * pt.z > 1.0f);
            pt.x *= 20.0f;
            pt.y *= 20.0f;
            pt.z *= 20.0f;
            pt.x += pp->x;
            pt.y += pp->y;
            pt.z += pp->z;
            pt.z = worldFindHeight(world, *pp, 6.0f) + 1.0f;
            if (f1C4.first) {
                void *mem = blockAlloc(0x54);
                if (mem)
                    new (mem) LooseFire(pt, (GameObject *)f1C4.first->object);
            }
            Point3 q;
            q.x = pt.x;
            q.y = pt.y;
            q.z = pt.z + 1.0f;
            floorAdd(q, eRand(), 24.0f, 9, 0);
        }
        delete this;
    }
}
#endif

#ifdef NONMATCHING
extern const float D_00481504, D_00481508, D_0048150C, D_00481510, D_00481514, D_00481518, D_0048151C, D_00481520;
extern const float D_00481524, D_00481528, D_0048152C, D_00481530, D_00481534, D_00481538, D_0048153C;
extern char D_00470510[];
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void animSetToEnd(AnimationState *a);

// 316/354 aligned, 0x578 vs 0x588: retail shares one tail between the state-13 and other paths of case 1 and keeps the
// animation address in a callee-saved register per case; the order of some operand loads differs. The switch emits its own .rodata jump table, so it would stay out of the build even if identical
// (retail's is jtbl_00470520). The resource index is (offset - 4) / 8 of the loads from the resource table at 0x24.
// The beetle's states: 0 idle, 1 wander, 3 walk, 5 and 9 transitions, 6 and 14 pauses, 8 hurt, 10 dying (may lose a body
// part and drops treasure), 13 charge.
void FireBeetle::setState(int newState)
{
    if (setStateProcessing(&newState))
        return;
    switch (newState) {
    case 0:
        f100 = (GameObject *)(stunStart + eRand() % 60 + 0x78);
        animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 0.5f, 3);
        break;
    case 1:
        resetRouting();
        wanderTarget = getSmartRandomDestination(300);
        if (state == 13) {
            flags64 &= ~0x100000LL;
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 1.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, D_00481504, D_00481508, 8);
        }
        animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, D_0048150C, 3);
        moveSpeed = 160.0f;
        break;
    case 3:
        moveSpeed = 160.0f;
        if (state == 13) {
            flags64 &= ~0x100000LL;
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, 1.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, D_00481510, D_00481510, 8);
        } else if (state != 3) {
            animAddTransitionTo(&animation,(AnimationHeader *)resources[15].anim, D_00481514, 3);
        }
        break;
    case 5:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, D_00481518, 3);
        break;
    case 13:
        flags64 |= 0x100000LL;
        *(int *)((char *)this + 0x3C0) = stunStart + 0x78;
        moveSpeed = 180.0f;
        animAddTransitionTo(&animation,(AnimationHeader *)resources[8].anim, 2.0f, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[14].anim, D_0048151C, D_0048151C, 8);
        break;
    case 6:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, D_00481520, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[3].anim, D_00481520, D_00481520, 8);
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 14:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[12].anim, D_00481524, 3);
        animAddOneShot(&animation,(AnimationHeader *)resources[3].anim, D_00481524, D_00481524, 8);
        *(int *)((char *)this + 0x3C4) = stunStart + 0x12C;
        f100 = (GameObject *)(eRand() % 20 + 20);
        break;
    case 9:
        animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 0.5f, 3);
        break;
    case 8:
        if (state == 6 && (animation.status & 8)) {
            newState = 6;
        } else if (state == 13) {
            f100 = (GameObject *)(stunStart + eRand() % 60 + 0x78);
            animAddTransitionTo(&animation,(AnimationHeader *)resources[10].anim, 2.0f, 3);
            animAddOneShot(&animation,(AnimationHeader *)resources[13].anim, D_00481528, D_0048152C, 8);
            newState = 0;
        } else if (state != 8) {
            animAddOneShot(&animation,(AnimationHeader *)resources[9].anim, D_00481530, D_00481534, 0x10);
        }
        break;
    case 10:
        if (eRand() % 3 == 0) {
            int part = eRand() % 6 + 2;
            if (part == 5)
                part = 4;
            else if (part == 7)
                part = 6;
            loseBodyPart(part);
        }
        dropTreasure(pos, heading, 36.0f, 2.0f, D_00481538, 0.0f, 1.0f, 0.25f, D_00470510);
        animAddTransitionTo(&animation,(AnimationHeader *)resources[4 + (eRand() & 3)].anim, D_0048153C, 6);
        if (flags & 2)
            animSetToEnd(&animation);
        vfnC0();
        break;
    }
    state = newState;
}
#endif

#ifdef NONMATCHING
extern GameObject::resourceMap fireBeetleResourceMap[];
extern const float D_004814E4, D_004814E8, D_004814EC, D_004814F0, D_004814F4, D_004814F8;

// The skill object whose virtual at vtable offset 0x60 gives the power of a rank at a difficulty (not declared in the
// headers: adding it to SkillHead shifts gameInitSkillRamps, see Demon::initAttackVariant).
struct PowerSkill {
    char pad[0x60];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int getPower(int rank, int difficulty);
};
extern PowerSkill *skills[];

// 196/249 aligned, 0x3e4 vs 0x3f0: same calls in the same order, but the register assignment and where the argument setup
// is scheduled around the first eRand differ. A beetle of kind `a`: its resource map and size vary, 1 in 4 or so carry a bonus attribute
// (type 0x15) scaled by the difficulty, and its attack animations raise events at fixed times.
FireBeetle::FireBeetle(Point3 at, short h, char **tags, int a)
    : Creature(at, h, &fireBeetleResourceMap[a], (float)(int)(eRand() % 6 + 8), tags)
{
    setParameters(1.0f, D_004814E4, D_004814E4, 1.0f, D_004814E4, 1);
    fAC = 0x12;
    moveSpeed = 180.0f;
    turnSpeed = 20.0f;
    radius = 12.0f;
    createdFrame = frameNm;
    f58[1] = -0.25f;
    flags64 |= 0x8000001000LL;
    f58[0] = 1.0f;
    active = 0;
    state = 0;
    *(int *)((char *)this + 0x3C4) = 0;
    speedScale = (float)(int)(eRand() % 6) * D_004814E8 + D_004814EC;
    radius *= speedScale;
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[10].anim, 1);
    animRandomizeTime(&animation);
    if ((float)(int)eRand() * 0.0000152587890625f < D_004814F0) {
        int base = skills[13]->getPower(0, (int)worldDifficulty);
        float range = (float)base * D_004814F4;
        int spread = base + (int)(range * ((float)(int)eRand() * 0.0000152587890625f));
        for (int i = 0; i < 4; i++) {
            if (attack.attributes[i].type == -1 || attack.attributes[i].type == 0x15) {
                attack.attributes[i].type = 0x15;
                attack.attributes[i].v2 = 0;
                attack.attributes[i].value = base;
                attack.attributes[i].v1 = spread;
                break;
            }
        }
    }
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, D_004814F8, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.5f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.5f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.5f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    chunkSet |= 1;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    finishConstruction();
}
#endif

#ifdef NONMATCHING
// PARTIAL draft (prelude and hover only): the state switch (jtbl_004704D0, 15 cases) is not decoded yet.
// Same hover logic as FireFly::msg_run with 15/10 tick delays; retail then switches on `state`.
void FireBeetle::msg_run()
{
    newDamageHandler((_modelHeader *)resources[1].anim);
    if (everyFrame((_modelHeader *)resources[1].anim))
        return;
    Point3 *pp = &pos;
    objectActivationCheck(600);
    creatureAdvanceAnimation(1.0f);
    slideBack(1.0f);
    if (hoverTimer < stunStart) {
        int next = stunStart + 15;
        if (!hovering) {
            short h = heading;
            short a = h + 0x2000;
            if (eRand() & 1)
                a = h - 0x2000;
            Point3 t;
            float cx = icos(a);
            t.y = pp->y + isin(a) * 100.0f;
            t.x = pp->x + cx * 100.0f;
            t.z = pp->z;
            hoverTarget = t;
            next = stunStart + 10;
        }
        hoverTimer = next;
        hovering ^= 1;
    }
    // switch (state) { ... } not yet transcribed
}
#endif
