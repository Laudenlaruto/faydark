// amx natives that take a string, plus a few net helpers.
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

void *lumpLoad(char *name);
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

struct PlayerGold {
    char pad000[0xAC];
    float hp;                   // 0xAC
    char pad0B0[0xE8 - 0xB0];
    int gold;                   // 0xE8
    char pad0EC[0x5570 - 0xEC];
    void *creature;             // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerGold player[];
extern int nmPlayers;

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

struct NetPartner {
    char pad000[0x44D0];
    int contact;                // 0x44D0
    char isLocal;               // 0x44D4
    char disconnected;          // 0x44D5
    char f44D6;                 // 0x44D6
    char pad44D7[0x44E0 - 0x44D7];
};

struct PadBlank {
    int maxValue;               // 0x0
    int buttons;                // 0x4
    int blank;                  // 0x8
};

extern char netNetworkMode;
extern int nmPartners;
extern NetPartner partners[];
extern PadBlank padBlank[];
extern int trueNetFrameNm;
extern int sentStatePacketFrameNm;
extern int localNetFrameNm;
extern int syncRandState;
extern int noAdvanceTime;
extern int derivedFrameNm;

void worldPlotRouteSetEnable(int on);

void netStart()
{
    int v = trueNetFrameNm;
    localNetFrameNm = v;
    sentStatePacketFrameNm = v;
    syncRandState = 0;
    worldPlotRouteSetEnable(0);
    noAdvanceTime = 0;
    derivedFrameNm = localNetFrameNm - 10;
}

int netPlayerIsConnected(int i)
{
    if (!netNetworkMode)
        return 1;
    if (i >= nmPartners)
        return 0;
    return partners[i].disconnected == 0;
}

int netGetNmConnectedPartners()
{
    int n = 0;
    for (int i = 0; i < nmPartners; i++) {
        if (!partners[i].disconnected && !partners[i].f44D6)
            n++;
    }
    return n;
}

void netClearContact()
{
    for (int i = 0; i < nmPartners; i++)
        partners[i].contact = 0;
}

#ifdef NONMATCHING
// netBlankController / netBlankControllerButtons: right operations, register/schedule differs (retail uses two
// address registers for the read and the writes); 6/17 and 8/15 identical
void netBlankController(int i, int v)
{
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 1;
    padBlank[i].buttons = -1;
}

void netBlankControllerButtons(int i, int v, int buttons)
{
    padBlank[i].maxValue = v < padBlank[i].maxValue ? padBlank[i].maxValue : v;
    padBlank[i].blank = 0;
    padBlank[i].buttons = buttons;
}
#endif
