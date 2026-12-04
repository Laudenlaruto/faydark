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

struct _vagHeader;
struct Point3 {
    float x, y, z;
};
unsigned short *textGetString(char *name);
void addQuestToLog(char *a, char *b);
void hudAddHelpMessage(int a, unsigned short *b, unsigned short *c);
_vagHeader *lumpFindResource(char *a, char *b);
void soundPlaySound(_vagHeader *vag, Point3 *pos, float a, float b, float c);

void hudShowBust(char *name, unsigned short *text, int a, int b);

int amxShowBust(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(b, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(a, addr);
    hudShowBust(b, textGetString(a), params[3], params[4]);
    return 0;
}

struct FloorObject {
    char pad000[0x10];
    Point3 pos;                 // 0x10
};
void floorAdd(Point3 pos, short a, float b, int c, int d);

int amxAddExpandingPoolUnder(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    FloorObject *obj = (FloorObject *)objectFindObject(buf);
    floorAdd(obj->pos, 0, (float)params[3], 10, 2);
    return 0;
}

void hudShowCompass(Point3 target, unsigned short *text);

int amxShowCompass(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(a, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(b, addr);
    FloorObject *obj = (FloorObject *)objectFindObject(a);
    unsigned short *text = textGetString(b);
    hudShowCompass(obj->pos, text);
    return 0;
}

class NPC;
class Vehicle {
public:
    void AddNPCDriver(NPC *npc);
};

int amxPutNPCInVehicle(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(a, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(b, addr);
    Vehicle *v = (Vehicle *)objectFindObject(a);
    if (v != 0) {
        v->AddNPCDriver((NPC *)objectFindObject(b));
    }
    return 0;
}

// A vehicle driven by a script: the controlling slot and its throttle.
struct ControlledVehicle {
    char pad000[0x2F0];
    float throttle;             // 0x2F0
    char pad2F4[0x410 - 0x2F4];
    int controller;             // 0x410
};

int amxControlVehicle(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    ControlledVehicle *v = (ControlledVehicle *)objectFindObject(buf);
    if (v != 0) {
        v->controller = params[2];
        v->throttle = (float)params[3];
    }
    return 0;
}

int amxAddHelpMessage(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(a, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(b, addr);
    unsigned short *t1 = textGetString(a);
    hudAddHelpMessage(-1, t1, textGetString(b));
    return 0;
}

int amxAddQuest(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(a, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(b, addr);
    addQuestToLog(a, b);
    return 0;
}

int amxSound(__amx *amx, int *params)
{
    char a[0xA0];
    char b[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(a, addr);
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(b, addr);
    _vagHeader *p = lumpFindResource(a, b);
    if (p != 0) {
        soundPlaySound(p, 0, 1.0f, 1.0f, 0.0f);
    }
    return 0;
}

int amxCallScript(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    return scriptStart(buf);
}
