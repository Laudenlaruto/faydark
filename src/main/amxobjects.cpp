// Script functions of main/amxAutoPropSetState that act on every object found under a name.
#include "script.h"
#include "creature.h"

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out);
extern "C" int amx_GetString(char *dst, int *src);
void objectFindObject(char *name, GameObject **out, int max);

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
