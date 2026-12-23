// Script functions of main/amxAutoPropSetState that act on every object found under a name.
#include "script.h"
#include "creature.h"

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out);
extern "C" int amx_GetString(char *dst, int *src);
void objectFindObject(char *name, GameObject **out, int max);
GameObject *objectFindObject(char *name);
void objectRemoveFromGrid(GameObject *obj);

int amxDeleteMonster(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    int i = 0;
    while (found[i]) {
        delete found[i];
        i++;
    }
    return 0;
}

int amxFollowPlayer(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20) {
            Creature *c = (Creature *)found[i];
            c->flags64 |= 0x800000;
            c->charm(-1);
        }
    }
    return 0;
}

int amxStopFollowingPlayer(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20)
            ((Creature *)found[i])->flags64 &= ~0x800000;
    }
    return 0;
}

int amxDeleteObjects(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x19];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x19);
    int i = 0;
    while (found[i]) {
        delete found[i];
        i++;
    }
    return 0;
}

// Makes every object found under a name follow its path (sets the path-follow bit).
int amxFollowPath(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20)
            ((Creature *)found[i])->flags64 |= 0x8000000;
    }
    return 0;
}

// Stops every object found under a name following a path, leaving it at home where it stands.
int amxStopFollowingPath(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20) {
            Creature *c = (Creature *)found[i];
            c->flags64 &= ~0x8000000;
            c->home = c->pos;
        }
    }
    return 0;
}

// Makes every object found under a name friendly.
int amxFriendly(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20) {
            Creature *c = (Creature *)found[i];
            c->flags64 |= 0x4000000;
            c->flags |= 0x1000000;
        }
    }
    return 0;
}

// Makes every object found under a name unfriendly again.
int amxUnFriendly(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        if (found[i]->flags & 0x20) {
            Creature *c = (Creature *)found[i];
            found[i]->flags &= ~0x1000000;
            c->flags64 &= ~0x4000000;
        }
    }
    return 0;
}

// Takes every object found under a name out of the collision grid and hides it.
int amxHideMonster(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        objectRemoveFromGrid(found[i]);
        if (found[i]->flags & 0x20)
            ((Creature *)found[i])->processing |= 8;
    }
    return 0;
}

// The reverse: puts the objects found under a name back in the grid.
int amxShowMonster(__amx *amx, int *params)
{
    char name[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    for (int i = 0; found[i]; i++) {
        objectUpdateInGrid(found[i]);
        if (found[i]->flags & 0x20)
            ((Creature *)found[i])->processing &= ~8;
    }
    return 0;
}

// Moves every object found under the first name onto the position and heading of the object named second.
int amxMoveMonster(__amx *amx, int *params)
{
    char name[0xA0];
    char target[0xA0];
    int *addr;
    GameObject *found[0x200];
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(name, addr);
    objectFindObject(name, found, 0x200);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(target, addr);
    GameObject *dst = objectFindObject(target);
    if (!dst)
        return 0;
    for (int i = 0; found[i]; i++) {
        found[i]->pos = dst->pos;
        found[i]->heading = dst->heading;
        objectUpdateInGrid(found[i]);
    }
    return 0;
}
