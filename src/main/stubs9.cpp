// Small helpers: unicode string copies, amx natives with a call or two, math helpers.
struct __amx;
struct Matrix33 {
    float m[9];
};

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out);
extern "C" int amx_GetString(char *dst, int *src);
extern "C" void scePrintf(const char *fmt, ...);
extern "C" float atan2f(float y, float x);

int scriptGetGameState(char *name);
void gameSetCameraShake(float amount, bool flag);
int netGetLocalPlayerNm(int i);
void MC_SaveGameBrowser(int player);
void MC_SaveCheckPoint(int a, int b, int c);

extern unsigned int syncRandState;
extern const float D_0047FCAC;
extern const float D_0047FF1C;
extern const char D_004614A0[];     // "amxSaveCheckPoint\n"-style debug text
extern unsigned char myaddr[];

struct NetPartner {
    char isLocal;               // 0x0
    char disconnected;          // 0x1
    char pad002[0x44E0 - 2];
};
extern NetPartner D_004E6754[];
extern int nmPartners;

void netDisconnectPlayer(int i)
{
    if (i < nmPartners)
        D_004E6754[i].disconnected = 1;
}

#ifdef NONMATCHING
// retail keeps the result in v0 and the compare in v1 (ours swaps them); permuter found nothing
int netPlayerIsLocal(int i)
{
    char r = 1;
    if (i < nmPartners)
        r = D_004E6754[i].isLocal;
    return r;
}
#endif

void netGetMyIP(unsigned char *out)
{
    out[3] = myaddr[7];
    out[2] = myaddr[6];
    out[1] = myaddr[5];
    out[0] = myaddr[4];
}

void ustrcpy(unsigned short *dst, unsigned short *src)
{
    while (*src) {
        *dst = *src;
        src++;
        dst++;
    }
    *dst = 0;
}

void ustrcpy(unsigned short *dst, char *src)
{
    while (*src) {
        *dst = *(unsigned char *)src;
        src++;
        dst++;
    }
    *dst = 0;
}

void ustrcpy(char *dst, unsigned short *src)
{
    while (*src) {
        *dst = *src;
        src++;
        dst++;
    }
    *dst = 0;
}

void ustrcat(unsigned short *dst, unsigned short *src)
{
    while (*dst)
        dst++;
    while (*src) {
        *dst = *src;
        src++;
        dst++;
    }
    *dst = 0;
}

void ustrcat(unsigned short *dst, char *src)
{
    while (*dst)
        dst++;
    while (*src) {
        *dst = *(unsigned char *)src;
        src++;
        dst++;
    }
    *dst = 0;
}

int ustrlen(unsigned short *s)
{
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

int ilog2(unsigned int x)
{
    int n = 0;
    x >>= 1;
    while (x != 0) {
        x >>= 1;
        n++;
    }
    return n;
}

#ifdef NONMATCHING
// retail frame is 32 bytes (ours 16): something reserves 16 more bytes of locals
short iatan2(float y, float x) { return (short)(atan2f(y, x) * D_0047FF1C); }
#endif

int amxGetScaledTime(__amx *amx, int *params) { return (int)((float)params[1] * 60.0f * D_0047FCAC); }

unsigned int amxGetRand(__amx *amx, int *params)
{
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    return syncRandState >> 16;
}

int amxGetv(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    return scriptGetGameState(buf);
}

int amxPrint(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    return 0;
}

int amxShakeCamera(__amx *amx, int *params)
{
    gameSetCameraShake((float)params[1], false);
    return 0;
}

int amxSaveGame(__amx *amx, int *params)
{
    MC_SaveGameBrowser(netGetLocalPlayerNm(0));
    return 0;
}

int amxSaveCheckPoint(__amx *amx, int *params)
{
    scePrintf(D_004614A0);
    MC_SaveCheckPoint(0, 0, 1);
    return 0;
}

void matIdent(Matrix33 *m)
{
    m->m[0] = 1.0f;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 1.0f;
    m->m[5] = 0.0f;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 1.0f;
}
