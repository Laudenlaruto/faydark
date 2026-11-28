// Unit main/CloudGiant.
#include "creature.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern char cutMode;extern "C" char *strcpy(char *dst, const char *src);
extern "C" int sprintf(char *dst, const char *fmt, ...);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws the giant, and its cloud as an attachment while showCloud is set (not in cut scenes).
void CloudGiant::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (showCloud && !cutMode)
        modelDrawAttachment((_modelHeader *)resources[24].anim, (_texture *)resources[25].anim, 0, (_modelHeader *)resources[1].anim,
                            rec, -1, -1, 0);
}

// Reads the saved state (the word at 0xD0); a giant that was in state 10 comes back without its cloud.
int CloudGiant::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    fD0 = *(GameObject **)(buf - 4);
    if (state == 10)
        showCloud = 0;
    return buf - start;
}

// Writes the word at 0xD0 after the creature's own state.
int CloudGiant::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = (int)fD0;
    buf += 4;
    return buf - start;
}

// While it fights (phase set) the boss meter shows it; the trigger starts the boss music, one of four tracks.
void CloudGiant::msg_trigger(int id)
{
    if (phase) {
        char name[32];
        strcpy(bossMeterName, "CloudGiantKing");
        bossMeterCurrent = (int)hitPoints;
        soundResetStream(0);
        sprintf(name, "mx_boss_generic%d_l.vag", (eRand() & 3) + 1);
        soundStartMusic(name, 0x103);
    } else
        Creature::msg_trigger(id);
}

// The meter follows its hit points while it fights.
void CloudGiant::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    if (phase)
        bossMeterCurrent = (int)hitPoints;
}
