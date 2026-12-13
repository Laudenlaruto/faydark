// Unit main/Goblin.
#include "monsters.h"
#include "gameobject.h"    // Container
#include "animationstate.h"
#include "fx.h"

extern GameObject::resourceMap goblinWeaponResourceMap[];    // the weapon and shield models of the goblins

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Goblin::msg_draw is in goblindraw.cpp: here its code changed with new names in creature.h.

// Picks its weapon (f3DC) from its kind (f3CC): a random one of 5 to 7 for most kinds, 3 for kind 4, 2 for kind 5.
void Goblin::setWeapons()
{
    int kind = f3CC;
    if (kind == 0) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 1) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 3) {
        f3DC = (unsigned short)(eRand() % kind) + 5;
    } else if (kind == 2) {
        f3DC = eRand() % 3 + 5;
    } else if (kind == 4) {
        f3DC = 3;
    } else if (kind == 5) {
        f3DC = 2;
    }
}

void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);

// Touching the world in state 8 plays the animation of resource 0x15 once, unless one has just finished (status bit 0x20).
void Goblin::msg_collisionWorld(Point3 where)
{
    if (state == 8 && !(((AnimationState *)&animation)->status & 0x20))
        animAddOneShot((AnimationState *)&animation, (AnimationHeader *)resources[0x15].anim, 0.1f, 0.1f, 0x20);
}

// In its state 8, without the 0x20 one-shot playing: plays that one-shot and hurts every Container it touches.
void Goblin::msg_moveCollision(GameObject **others)
{
    if (state == 8 && !(((AnimationState *)&animation)->status & 0x20)) {
        animAddOneShot((AnimationState *)&animation, (AnimationHeader *)resources[0x15].anim, 0.1f, 0.1f, 0x20);
        for (int i = 0; others[i]; i++)
            if (typeid(*others[i]) == typeid(Container))
                others[i]->msg_hurt(1.0f, this, 1);
    }
}

// Saves what the goblin keeps beyond the creature: f3CC, f3DC, f3E0 and fD0.
int Goblin::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3CC;
    buf += 4;
    *(int *)buf = f3DC;
    buf += 4;
    *(int *)buf = f3E0;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; a goblin in state 10 comes back with f3E4 cleared.
int Goblin::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f3CC = *(int *)(buf - 4);
    buf += 4;
    f3DC = *(int *)(buf - 4);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f3E0 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f3E4 = 0;
    return buf - start;
}

int iatan2(float y, float x);

// Unless it is busy with a state change: another goblin calling an alert (kind 0) sends a goblin still idle or wandering
// (state 0 or 1) to where; with its shield up (f3E0), a goblin walking or running (state 3 or 5) turns to fight (state 15)
// at an alert of kind 2 from within about 55 degrees of the way it faces.
void Goblin::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (processing)
        return;
    if (kind == 0) {
        if (who && typeid(*who) == typeid(Goblin) && (unsigned short)state < 2) {
            setState(2);
            wanderTarget = where;
        }
    } else if (kind == 2) {
        if (f3E0 != 0) {
            if (who) {
                if (state == 3 || state == 5) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(15);
                }
            }
        }
    }
}

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void matRot(Matrix34 *m, int axis, short angle);
extern char D_004857B8[];       // "fx.lmp"
extern char D_00471FE8[];       // "boulder.vif"
extern char D_00471FF8[];       // "boulder.tex"

// Draws the spinning boulder.
void SnowballSpell::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    matRot(&mat, 0, roll);
    _modelHeader *model = (_modelHeader *)lumpFindResource(D_004857B8, D_00471FE8);
    _texture *tex = (_texture *)lumpFindResource(D_004857B8, D_00471FF8);
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
}

void *blockAlloc(int size);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir,
                               float scale);

// Item 1 (its weapon) or 2 (its shield) falls off the hand as a physical prop.
// Identical under match.py, but guarded: building it shifts the data layout (3880 bytes before atanhi).
#ifdef NONMATCHING
void Goblin::dropItem(int item)
{
    int which = 0;
    int flags = 1;
    int hand = 0;
    if (item == 1) {
        which = f3DC;
        f3DC = 0;
        flags = 0x101;
    } else if (item == 2) {
        which = f3E0;
        f3E0 = 0;
        hand = 1;
    }
    flags |= which == 3 ? 0x2000 : 0x4000;
    if (which) {
        Point3 held = pos;
        Point3 dir;
        modelGetCharAttachmentPos((_modelHeader *)resources[1].anim, pos, heading - 0x4001, &animation, hand, &held, &dir, 1.0f);
        PhProp *prop = (PhProp *)blockAlloc(sizeof(PhProp));
        if (prop)
            new (prop) PhProp(held, (char *)goblinWeaponResourceMap[0].id, (char *)goblinWeaponResourceMap[which].id,
                              (char *)goblinWeaponResourceMap[which + 7].id, 1, flags, 0, 1.0f);
    }
}
#endif

void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// Hits the first creature it touches that its owner may attack, once, for its life as the damage.
void SnowballSpell::msg_collision(GameObject *other)
{
    if (f6C == 0) {
        if (f4C.first && other && (other->flags & 0x20)) {
            GameObject *ow = (GameObject *)f4C.first->object;
            if (ow->flags & 0x40) {
                if (other->flags & 0x40)
                    return;
                if (((Creature *)other)->charmTimer)
                    return;
            } else if (!(other->flags & 0x40)) {
                return;
            }
            if (((Creature *)ow)->charmTimer) {
                if (other->flags & 0x40)
                    return;
                if (((Creature *)other)->charmTimer)
                    return;
            }
        } else if (other && !(other->flags & 0x20)) {
            f6C = 1;
        }
        if (other) {
            if (other->flags & 0x40) {
                if (eRand() < 0)
                    return;
            } else if (other->flags & 0x20) {
                if (((Creature *)other)->flags64 & 0x200)
                    return;
            }
        }
        item::description desc;
        gameAttackResolver(other, this, (float)life, (float)life, 100000, 0, 0, 0, &desc, false);
        f6C = 1;
    }
}
#endif

SnowballSpell::SnowballSpell(Point3 at, Point3 d, int l, GameObject *owner)
    : Projectile(at, owner, 0)
{
    dir = d;
    expireFrame = frameNm + 300;
    life = l;
    f6C = 0;
    objectAddToRunList(this);
}
