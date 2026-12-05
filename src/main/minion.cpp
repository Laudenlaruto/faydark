// Unit main/Minion.
#include "creature.h"

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);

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
