// Unit main/Soul.
#include "soul.h"
#include "demon.h"

extern char levelName[];
extern const char D_00485240[];     // "airhub"
extern "C" int strcasecmp(const char *a, const char *b);

// Whether a Demon that is not flagged 8 stands within 300 units.
int Soul::demonNear()
{
    GameObject *list[128];
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float lx = pos.x - 300.0f;
    float ly = pos.y - 300.0f;
    float lz = pos.z - 300.0f;
    plo->x = lx;
    lo.y = ly;
    lo.z = lz;
    float hx = pos.x + 300.0f;
    float hy = pos.y + 300.0f;
    float hz = pos.z + 300.0f;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++) {
        if (typeid(*list[i]) == typeid(Demon) && !(list[i]->flags & 8))
            return 1;
    }
    return 0;
}

// On trigger 0 it goes to state 10 with its processing flag cleared for the change.
void Soul::msg_trigger(int id)
{
    if (id != 0)
        return;
    char saved = processing;
    processing = 0;
    setState(10);
    processing = saved;
}

// Nothing is saved (or loaded, below) in the "airhub" level; returns the number of bytes used.
int Soul::msg_save(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_save(buf);
    return buf - start;
}

int Soul::msg_load(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_load(buf);
    return buf - start;
}
