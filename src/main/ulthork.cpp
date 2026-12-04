// Unit main/Ulthork.
#include "ulthork.h"
#include "fx.h"

void modelSetShadowScale(float scale);
void modelResetOptionalParams(void);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

extern GameObject::resourceMap ulthorkResourceMap[];
void objectAddToSlowRunList(GameObject *o);

// Picks one of its three phases at random: 2 glows (and carries its weapon from the start).
Ulthork::Ulthork(Point3 pos, short heading, char **tags) : Creature(pos, heading, ulthorkResourceMap, 10.0f, tags)
{
    c28 = 0x5A;
    turnSpeed = 1.2f;
    radius = 35.0f;
    flags64 |= 0x8001LL << 18;
    f58[1] = 1.0f;
    f58[0] = -0.3f;
    createdFrame = frameNm;
    moveSpeed = 0.0f;
    damageTaken = 0.0f;
    active = 0;
    state = 0;
    f100 = 0;
    speedScale = (float)(int)eRand() * (1.0f / 65536.0f) * 0.3f + 0.8f;
    phase = eRand() % 3;
    chunkSet = 0;
    if (phase == 2) {
        glowType = 6;
        f3C0 = 0x17;
        chunkSet = 1;
    } else {
        f3C0 = 0x13 + (eRand() & 1) * 2;
    }
    setParameters(8.0f, 1.2f, 2.0f, 1.0f, 1.0f, 1);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[14].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(5, 0.2f, 1, 0.4f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.2f, 1, 0.4f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, 0.2f, 1, 0.4f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x12, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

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
