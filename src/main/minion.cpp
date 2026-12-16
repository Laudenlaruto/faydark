// Unit main/Minion.
#include "creature.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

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
