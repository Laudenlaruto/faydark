// Unit main/Orc.
#include "monsters.h"
#include "list.h"
#include "fx.h"

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3CC is set), then its weapon (f3CC), shield (f458) and, in mode 4,
// the helmet and its plume (f464) of the gear table on top; each model's texture is 17 entries after it.
void Orc::msg_draw()
{
    if (f3CC)
        fxRunWeapon(&attack, (_modelHeader *)gear[f3CC].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, speedScale, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3CC)
        modelDrawAttachment((_modelHeader *)gear[f3CC].anim, (_texture *)gear[f3CC + 17].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f458)
        modelDrawAttachment((_modelHeader *)gear[f458].anim, (_texture *)gear[f458 + 17].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f45C == 4) {
        modelDrawAttachment((_modelHeader *)gear[6].anim, (_texture *)gear[23].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
        if (f464)
            modelDrawAttachment((_modelHeader *)gear[17].anim, (_texture *)gear[34].anim, 0,
                                (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    }
}

// Orc::addCommander (0x22B7C8, takes the first free entry of the static ListHead _3Orc$m_commanderList[20]) is not matched:
// retail walks a pointer (addiu a0,v1,4 at the loop head, entered through `b` to the i < 20 test); the pointer, index and
// `for (; i < 20; i++, p = q + 1)` forms all give gcc's rotated loop (0x54-0x58 bytes against 0x50).

// Takes itself out of the commander list: destroys the entry whose commander is this orc.
void Orc::deleteCommander()
{
    for (int i = 0; i < 20; i++) {
        ListHead *e = &m_commanderList[i];
        if (e->first && e->first->object == this)
            listDestroy(e);
    }
}

// Links itself to the commander found for it (the list at 0x468) and counts itself in the commander's byte at 0x46C; 1 when
// there is one, else 0.
int Orc::joinCommander()
{
    Orc *c = findCommander();
    ListHead *mine = (ListHead *)((char *)this + 0x468);
    if (c) {
        listOnewayLink(mine, (ListHead *)c, c);
        ((unsigned char *)mine->first->object)[0x46C]++;
        return 1;
    }
    return 0;
}

// Orc::leaveCommander (0x22B8E0) matches in tools/match.py with the body below, but declaring it in monsters.h breaks the
// image (msg_poke__8Creaturei comes out 8 bytes longer), so it stays a note:
//     ListNode *n = *(ListNode **)((char *)this + 0x468);
//     ListHead *mine = (ListHead *)((char *)this + 0x468);
//     if (n) {
//         signed char *c = (signed char *)n->object;
//         if (c[0x46C] > 0) c[0x46C]--;
//         listDestroy(mine);
//         mine->first = 0;
//     }

// Saves what the orc keeps beyond the creature: f45C, f3CC, f458 and fD0.
int Orc::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f45C;
    buf += 4;
    *(int *)buf = f3CC;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again; an orc in state 10 comes back with f464 cleared.
int Orc::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f45C = *(int *)(buf - 4);
    buf += 4;
    f3CC = *(int *)(buf - 4);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f458 = t;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    if (state == 10)
        f464 = 0;
    return buf - start;
}
