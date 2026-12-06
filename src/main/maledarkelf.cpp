// main/MaleDarkElf
#include "monsters.h"

void MaleDarkElf::initMiniboss() { miniboss = (eRand() & 0xF) + 1; }

// Saves the creature, then the elf's own words.
int MaleDarkElf::msg_save(char *buf)
{
    char *start = buf;
    buf += Creature::msg_save(buf);
    *(int *)buf = f3C0;
    buf += 4;
    *(int *)buf = f3C4;
    buf += 4;
    *(int *)buf = f3C8;
    buf += 4;
    *(int *)buf = f458;
    buf += 4;
    *(int *)buf = *(int *)&fD0;
    buf += 4;
    return buf - start;
}

// Reads them back and sets its type again.
int MaleDarkElf::msg_load(char *buf)
{
    char *start = buf;
    buf += Creature::msg_load(buf);
    buf += 4;
    int t = *(int *)(buf - 4);
    buf += 4;
    f3C0 = t;
    f3C4 = *(int *)(buf - 4);
    buf += 4;
    f3C8 = *(int *)(buf - 4);
    buf += 4;
    f458 = *(int *)(buf - 4);
    buf += 4;
    *(int *)&fD0 = *(int *)(buf - 4);
    initType(1);
    return buf - start;
}

int iatan2(float y, float x);

// With its weapon up (f458), an elf walking or running (state 3 or 5) turns to fight (state 16) at an alert of kind 2 from
// within about 55 degrees of the way it faces.
void MaleDarkElf::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 2) {
        if (f458 != 0) {
            if (state == 3 || state == 5) {
                if (who) {
                    int r = iatan2(who->pos.y - pos.y, who->pos.x - pos.x);
                    if ((unsigned)(r - heading + 0x270F) < 0x4E1F)
                        setState(16);
                }
            }
        }
    }
}
