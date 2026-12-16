// Unit main/Minion.
#include "creature.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

extern GameObject::resourceMap minionResourceMap[];
void objectAddToSlowRunList(GameObject *o);

// Placed from the level: sturdy (hit points 10, scaled by its parameters), slow to turn, and its animation events set up.
Minion::Minion(Point3 pos, short heading, char **tags) : Creature(pos, heading, minionResourceMap, 10.0f, tags)
{
    c28 = 0x64;
    c29 = 0x32;
    turnSpeed = 1.2f;
    radius = 45.0f;
    flags64 |= 0x220040000LL;
    createdFrame = frameNm;
    speedScale = 1.3f;
    hasWeapon = 1;
    f58[3] = 0.5f;
    f58[2] = 0.5f;
    f58[0] = 0.5f;
    f58[1] = 0.5f;
    f58[4] = 0.5f;
    f3C0 = 0;
    f3C8 = 0;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    f100 = 0;
    f3D4 = 0;
    f3D8 = 0;
    setParameters(34.0f, 1.4f, 2.0f, 4.2f, 10.5f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[13].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(4, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(3, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 2.0f, 1, 2.5f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 0.7f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xF, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x11, 1.65f, 1, 0.01f, 0x40, 1.65f, 0x80, 0.0f, 0);
    setAnimEventFlags(0x13, 0.01f, 0x10, 4.0f, 0x20, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}

void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it, then its weapon.
void Minion::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (hasWeapon)
        modelDrawAttachment((_modelHeader *)resources[21].anim, (_texture *)resources[22].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}

void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts it on the boss meter and starts its music.
void Minion::msg_trigger(int id)
{
    strcpy(bossMeterName, "GreaterMinion");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    soundStartMusic("mx_boss_act4_grdemon_1.vag", 0x103);
}

// The meter follows its hit points.
void Minion::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    strcpy(bossMeterName, "GreaterMinion");
    bossMeterCurrent = (int)hitPoints;
}

void modelGetCharAttachmentMatrix(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Matrix34 *out,
                                  float scale);

// The soul rides on attachment point 0 of its model.
void Minion::getSoulAttachMatrix(Matrix34 *out)
{
    modelGetCharAttachmentMatrix((_modelHeader *)resources[1].anim, pos, heading, &animation, 0, out, speedScale);
}
