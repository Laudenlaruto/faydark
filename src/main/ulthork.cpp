// Unit main/Ulthork.
#include "ulthork.h"
#include "fx.h"

void modelSetShadowScale(float scale);
void modelResetOptionalParams(void);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3C0 is set), its shadow twice as big; the second model of the
// resource map goes on it in the form the phase picks, and the attachment of f3C0 on top.
void Ulthork::msg_draw()
{
    if (f3C0)
        fxRunWeapon(&attack, (_modelHeader *)resources[f3C0].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    modelSetShadowScale(2.0f);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[phase + 2].anim, 0);
    modelResetOptionalParams();
    if (f3C0)
        modelDrawAttachment((_modelHeader *)resources[f3C0].anim, (_texture *)resources[f3C0 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

int Ulthork::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = phase;
    buf += 4;
    return buf - start;
}

int Ulthork::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    f3C0 = *(int *)(buf - 4);
    buf += 4;
    int v = *(int *)(buf - 4);
    glowType = 0;
    chunkSet = 0;
    phase = v;
    if (phase == 2) {
        glowType = 6;
        chunkSet = 1;
    }
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    if (state == 10)
        f3C0 = 0;
    return buf - start;
}
