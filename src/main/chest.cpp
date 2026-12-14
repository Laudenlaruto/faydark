// Unit main/Container (Chest).
#include "gameobject.h"
#include "trigger.h"
#include "timer.h"
#include "container.h"
#include "player.h"
#include "vec.h"
#include "map.h"

extern GameObject::resourceMap *chestResourceList[];
extern char levelName[];

// Loads the chest's contents (f54), amount (f4C), two flag bytes and whether it is open; an open one plays its opening
// animation to the end (and drops the ready flag when empty). f59 picks the resources of its look.
int Chest::msg_load(char *buf)
{
    char *start = buf;
    int v = *(int *)((buf += 4) - 4);
    short s = *(short *)((buf += 2) - 2);
    buf++;
    f54 = v;
    f4C = s;
    char c = buf[-1];
    buf++;
    f58 = c;
    char d = buf[-1];
    buf += 4;
    f59 = d;
    int open = *(int *)(buf - 4);
    f84 = open;
    if (open) {
        animAdd(&anim, (AnimationHeader *)resources[3].anim, 0x204);
        animSetToEnd(&anim);
        if (f4C <= 0)
            flags &= 0xFFEFFFFF;
    }
    setResource(chestResourceList[f59]);
    return buf - start;
}

extern char D_00485398[];   // "cellar1"
extern char D_00485420[];   // "tutor"
extern char D_00485438[];   // "gold"
extern char D_00485440[];   // "bomb"
extern char layoutPadding1234567890abcdef[];

Chest::Chest(Point3 pos, short h, char **tags, int type) : GameObject(pos, chestResourceList[type], tags)
{
    float mult = 1.0f;
    heading = h;
    f59 = type;
    f58 = eRand() < 2000;
    if (!strcmp(levelName + 0x51, D_00485398) || !strcmp(levelName + 0x51, D_00485420))
        f58 = 0;
    char *key = D_00485438;
    if (findTagString(key, 0))
        mult = findTagFloat(key, 0);
    if (findTagInt(D_00485440, 0))
        f58 = 1;
    if (levelFlags & 0x10000)
        mult += mult;
    if (levelFlags & 0x8000)
        mult *= 3.0f;
    f4C = (int)((int)(eRand() % 12 + 12) * mult * gameTreasureRamp());
    if (!strcmp(levelName + 0x51, D_00485420))
        f4C = 0;
    flags |= 0x100018;
    height = 25.0f;
    radius = 22.0f;
    int mode = 0;
    if (f4C) {
        mode = 1;
        if (f4C >= 40)
            mode = f4C < 80 ? 2 : 4;
    }
    if (*(signed char *)&f58) {
        f4C = 0;
        mode = 8;
    }
    f54 = modelGetActiveChunks((_modelHeader *)resources[1].anim, mode);
    animInitState(&anim);
}
