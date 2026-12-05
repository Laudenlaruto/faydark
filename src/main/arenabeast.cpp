// Unit main/Arenabeast.
#include "creature.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts it on the boss meter and starts its music.
void Arenabeast::msg_trigger(int id)
{
    strcpy(bossMeterName, "ArenaBeast");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    soundStartMusic("mx_boss_act4_arenabeast_l.vag", 0x103);
}

// The meter follows its hit points.
void Arenabeast::msg_hurt(float damage, GameObject *from, int kind)
{
    Creature::msg_hurt(damage, from, kind);
    strcpy(bossMeterName, "ArenaBeast");
    bossMeterCurrent = (int)hitPoints;
}
