// Unit main/amxAutoPropSetState: amx natives that take an object or script name.
#include "script.h"

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out);
extern "C" int amx_GetString(char *dst, int *src);

// A vehicle-like object; only the position field read here is known.
struct VPositionObject {
    char pad000[0x90C];
    float vposition;            // 0x90C
};

void *objectFindObject(char *name);

int amxGetVPosition(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    VPositionObject *obj = (VPositionObject *)objectFindObject(buf);
    if (obj == 0) {
        return 0;
    }
    return (int)(obj->vposition * 128.0f);
}

int amxCallScript(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    return scriptStart(buf);
}
