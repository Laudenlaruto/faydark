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

#ifdef NONMATCHING
// 50/61 aligned, 0xf0 vs 0xf4: retail keeps the touched object in v1 and copies it to a0 in the delay slot of the flags
// test (this loads it straight into a0), and numbers the state temporary a0 instead of a2. Permuter: no match.
// In its charge states (0x16, 0x17, or 0x15 while nothing is held) everything it touches that can be hurt takes a hit,
// and it remembers having hit something (f3CC).
void Arenabeast::msg_moveCollision(GameObject **others)
{
    if ((!f3CC && !f3C8 && state == 0x15) || state == 0x16 || state == 0x17) {
        GameObject **p;
        GameObject *o;
        if (*(int *)others) {
            p = others;
            do {
                o = *p;
                p++;
                if (o->flags & 0x20) {
                    gameAttackResolver(o, this, (float)statA, (float)statB, 100000, 0, 0, 0x100041, 0, false);
                    f3CC = 1;
                }
            } while (*(int *)p);
        }
    }
}
#endif
