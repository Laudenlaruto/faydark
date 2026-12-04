// SkillConvertUndead (main/SkillConvertUndead).
#include "player.h"

extern const float D_00482804;
extern const char D_00477E88[];  // "convertundead_warn"

unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);

class SkillConvertUndead {
public:
    int canCast(Creature *c);
};

// Needs an undead (kind 0x10) enemy in reach; else the warning shows.
int SkillConvertUndead::canCast(Creature *c)
{
    GameObject *list[512];
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float x = c->pos.x, y = c->pos.y, z = c->pos.z;
    float lx = x - D_00482804;
    float ly = y - D_00482804;
    float lz = z - D_00482804;
    float hx = x + D_00482804;
    float hy = y + D_00482804;
    float hz = z + D_00482804;
    plo->x = lx;
    plo->y = ly;
    plo->z = lz;
    phi->x = hx;
    phi->y = hy;
    phi->z = hz;
    objectFindInBox(lo, hi, list, 512);
    for (int i = 0; list[i]; i++) {
        if (c->isEnemy(list[i])) {
            if ((signed char)((Creature *)list[i])->fAC == 0x10)
                return 1;
        }
    }
    hudSetInfoMessage(textGetString((char *)D_00477E88), 0xB4, ((Player *)c)->slot, 0);
    return 0;
}
