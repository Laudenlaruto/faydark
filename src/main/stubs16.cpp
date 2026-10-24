// amx natives that take a string, plus a few net helpers.
#include "net.h"

struct __amx;

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out);
extern "C" int amx_GetString(char *dst, int *src);
extern "C" char *strcpy(char *dst, const char *src);

struct PropObject {
    char pad000[0x58];
    char animPlaying;           // 0x58
    char pad059;
    unsigned short propFlags;   // 0x5A
};

struct NpcObject {
    char pad000[0x126];
    unsigned short npcFlags;    // 0x126
};

extern char startEntranceName[];
extern char DLG_NewWorld[];

void *objectFindObject(char *name);
void removeQuestFromLog(char *name);

int amxPreloadResource(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    lumpLoad(buf);
    return 0;
}

int amxSetEntrance(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    strcpy(startEntranceName, buf);
    return 0;
}

int amxNewWorldPost(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    strcpy(DLG_NewWorld, buf);
    return 0;
}

int amxRemoveQuest(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    removeQuestFromLog(buf);
    return 0;
}

int amxNPCAnimAtEnd(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    NpcObject *o = (NpcObject *)objectFindObject(buf);
    return (o->npcFlags >> 7) & 1;
}

int amxStopPropAnim(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    PropObject *o = (PropObject *)objectFindObject(buf);
    o->animPlaying = 0;
    return 0;
}

int amxPropAnimAtEnd(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    PropObject *o = (PropObject *)objectFindObject(buf);
    return (o->propFlags >> 7) & 1;
}

void scriptSetPostAction(char *s);
void scriptAddDeferedCall(char *s);
int scriptSetGameState(char *name, int value);
int queryInventoryItem(char *name, int n);
void soundStartMusic(char *name, int mode);
void soundStartDialogStream(int stream, char *name, int mode);

int scriptGetGameState(char *name);
unsigned short *textGetString(char *key);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

class Vehicle {
public:
    void SetHold(int hold);
};

struct HpObject {
    char pad000[0xC];
    int flags;                  // 0xC
    char pad010[0x230 - 0x10];
    float hp;                   // 0x230
};

int amxAddv(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    int v = scriptGetGameState(buf) + params[2];
    scriptSetGameState(buf, v);
    return v;
}

int amxSetInfo(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    hudSetInfoMessage(textGetString(buf), 0xB4, -1, 0);
    return 0;
}

int amxHoldVehicle(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    Vehicle *v = (Vehicle *)objectFindObject(buf);
    if (v)
        v->SetHold(params[2]);
    return 0;
}

int amxGetHitPoints(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    HpObject *o = (HpObject *)objectFindObject(buf);
    if (!o)
        return (int)o;
    if (o->flags & 0x20)
        return (int)o->hp;
    return 0;
}

int amxSetHitPoints(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    HpObject *o = (HpObject *)objectFindObject(buf);
    if (o->flags & 0x20)
        o->hp = (float)params[2];
    return 0;
}

int amxPlayersLoaded(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].creature)
            return 1;
    }
    return 0;
}

int gameCheckPlayerAlive()
{
    int n = 0;
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].hp > 0.0f)
            n++;
    }
    return n;
}

int amxSetPostAction(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    scriptSetPostAction(buf);
    return 0;
}

int amxAddDeferedCall(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    scriptAddDeferedCall(buf);
    return 0;
}

int amxCountQuestItems(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    return queryInventoryItem(buf, 0);
}

int amxStartMusic(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    soundStartMusic(buf, 3);
    return 0;
}

int amxStartAudio(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    soundStartDialogStream(2, buf, 2);
    return 0;
}

int amxSetv(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    scriptSetGameState(buf, params[2]);
    return 0;
}

int amxCheckPlayerGold(__amx *amx, int *params)
{
    int sum = 0;
    for (int i = 0; i < nmPlayers; i++)
        sum += player[i].gold;
    return sum;
}

