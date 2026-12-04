// Unit main/Goblin.
#include "monsters.h"
#include "animationstate.h"
#include "fx.h"

extern GameObject::resourceMap goblinWeaponResourceMap[];    // the weapon and shield models of the goblins

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3DC is set), then its weapon (f3DC), shield (f3E0) and, in mode 4
// with f3E4 set, the helmet on top; each model's texture is 7 entries after it.
void Goblin::msg_draw()
{
    if (f3DC)
        fxRunWeapon(&attack, (_modelHeader *)goblinWeaponResourceMap[f3DC].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, speedScale, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3DC)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[f3DC].anim, (_texture *)goblinWeaponResourceMap[f3DC + 7].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f3E0)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[f3E0].anim, (_texture *)goblinWeaponResourceMap[f3E0 + 7].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f3CC == 4 && f3E4)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[1].anim, (_texture *)goblinWeaponResourceMap[8].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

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

// Goblin::msg_moveCollision(GameObject **) (0x22F240) matches in tools/match.py with the body below (needs gameobject.h for
// Container), but declaring it in monsters.h makes msg_poke__8Creaturei 8 bytes longer in the image, wherever in the class:
//     if (state == 8 && !(((AnimationState *)&animation)->status & 0x20)) {
//         animAddOneShot((AnimationState *)&animation, (AnimationHeader *)resources[0x15].anim, 0.1f, 0.1f, 0x20);
//         for (int i = 0; others[i]; i++)
//             if (typeid(*others[i]) == typeid(Container))
//                 others[i]->msg_hurt(1.0f, this, 1);
//     }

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
