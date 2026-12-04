// Small helpers: unicode string copies, amx natives with a call or two, math helpers.
struct __amx {
    unsigned char *base;
    char pad004[0x10];
    int start;
    int end;
    int data;
};
struct AmxTable {
    char pad000[0x20];
    short publicCount;
    short pad022;
    int publicOffset;
    char pad028[0x10];
    short variableCount;
    short pad03A;
    int variableOffset;
};
struct AmxEntry {
    int value;
    char name[0x14];
};
struct AmxRegisterHeader {
    char pad000[0x28];
    short count;
    short pad02A;
    int entriesOffset;
};
struct AmxNativeInfo {
    char *name;
    int value;
};
struct Matrix33 {
    float m[9];
};

extern "C" char *strcpy(char *dst, const char *src);
extern "C" int strcmp(const char *left, const char *right);
extern "C" unsigned int strlen(const char *s);
extern int amx_LittleEndian;

extern "C" int amx_Flags(void **amx, unsigned short *flags)
{
    *flags = 0;
    if (amx == 0)
        return 0x11;
    void *p = *amx;
    if (*(unsigned short *)((char *)p + 4) != 0xF1E0)
        return 0x11;
    *flags = *(unsigned short *)((char *)p + 8);
    return 0;
}


extern "C" int amx_Callback(void *amx, int index, int *result, int parameter)
{
    void *program = *(void **)amx;
    int offset = index * 0x18;
    int *slot = (int *)((char *)program + *(int *)((char *)program + 0x2C) + offset);
    int (*callback)(void *, int) = (int (*)(void *, int))*(unsigned int *)slot;
    *(int *)((char *)amx + 0x5C) = 0;
    *result = callback(amx, parameter);
    return *(int *)((char *)amx + 0x5C);
}

extern "C" int amx_GetPublic(void **amx, int index, char *name)
{
    AmxTable *table = (AmxTable *)*amx;
    int result = 0x14;
    if (index < table->publicCount) {
        AmxEntry *entry = (AmxEntry *)((char *)table + table->publicOffset) + index;
        strcpy(name, entry->name);
        result = 0;
    }
    return result;
}

extern "C" int amx_GetPubVar(void **amx, int index, char *name, int *value)
{
    AmxTable *table = (AmxTable *)*amx;
    int result = 0x14;
    if (index < table->variableCount) {
        AmxEntry *entry = (AmxEntry *)((char *)table + table->variableOffset) + index;
        strcpy(name, entry->name);
        *value = entry->value;
        result = 0;
    }
    return result;
}

extern "C" int amx_GetAddr(__amx *amx, int addr, int **out)
{
    unsigned char *base = amx->base;
    if ((addr >= amx->start && addr < amx->end) || addr >= amx->data)
        return 5;
    *out = (int *)(base + (*(int *)(base + 0x10) + addr));
    return 0;
}

extern "C" int amx_GetString(char *dst, int *src)
{
    unsigned char *cursor = (unsigned char *)src;
    int first = *(int *)cursor;
    int byte;
    if (first >= 0x100) {
        int value = 0;
        int shift = 3;
        do {
            if (shift == 3) {
                value = *(int *)cursor;
                cursor += 4;
            }
            byte = value >> (shift * 8);
            shift = (shift + 3) & 3;
            *dst++ = (unsigned char)byte;
        } while ((byte << 24) != 0);
        return 0;
    }
    if (first != 0) {
        do {
            *dst++ = *cursor;
            cursor += 4;
        } while (*(int *)cursor != 0);
    }
    *dst = 0;
    return 0;
}

extern "C" int amx_InitJIT()
{
    return 0x18;
}

extern "C" int amx_NameLength(void **amx, int *length)
{
    *length = *(short *)((char *)*amx + 0xA) - 4;
    return 0;
}

extern "C" int amx_NumPublics(void **amx, int *count)
{
    *count = *(short *)((char *)*amx + 0x20);
    return 0;
}

extern "C" int amx_NumPubVars(void **amx, int *count)
{
    *count = *(short *)((char *)*amx + 0x38);
    return 0;
}

extern "C" int amx_Debug() { return 0x15; }

extern "C" int amx_SetCallback(void *amx, int callback)
{
    *(int *)((char *)amx + 4) = callback;
    return 0;
}

extern "C" int amx_SetDebugHook(void *amx, int hook)
{
    *(int *)((char *)amx + 8) = hook;
    return 0;
}

extern "C" int amx_RaiseError(void *amx, int error)
{
    *(int *)((char *)amx + 0x5C) = error;
    return 0;
}

extern int amxNativeInfoData[2] __asm__("n.723");

extern "C" int *amx_NativeInfo(int code, int address)
{
    amxNativeInfoData[0] = code;
    amxNativeInfoData[1] = address;
    return amxNativeInfoData;
}

extern "C" int amx_GetUserData(void *amx, int key, int *value)
{
    int index;
    for (index = 0; index < 4; index++) {
        if (((int *)((char *)amx + 0x3C))[index] == key)
            break;
    }
    if (index >= 4)
        return 0x17;
    *value = ((int *)((char *)amx + 0x4C))[index];
    return 0;
}

static inline int amxLookupNative(AmxNativeInfo *list, int count, char *name)
{
    int i;
    for (i = 0; list[i].name != 0 && (i < count || count == -1); i++) {
        if (strcmp(name, list[i].name) == 0)
            return list[i].value;
    }
    return 0;
}

extern "C" int amx_Register(void **object, AmxNativeInfo *list, int count)
{
    AmxRegisterHeader *header = (AmxRegisterHeader *)*object;
    AmxEntry *entry = (AmxEntry *)((char *)header + header->entriesOffset);
    int error = 0;
    for (int i = 0; i < header->count; i++, entry++) {
        if (entry->value == 0) {
            int value = amxLookupNative(list, count, entry->name);
            if (value != 0)
                entry->value = value;
            else
                error = 0x13;
        }
    }
    return error;
}

extern "C" int amx_Allot(__amx *amx, int cells, int *address, void **physical)
{
    int size = cells * 4;
    int old = amx->start;
    unsigned char *base = amx->base;
    if ((unsigned int)(amx->end - old - size) < 0x40)
        return 0x10;
    *address = old;
    int current = amx->start;
    void *pointer = base + (*(int *)(base + 0x10) + current);
    amx->start = current + size;
    *physical = pointer;
    return 0;
}

extern "C" int amx_Release(__amx *amx, int address)
{
    if (address < amx->start)
        amx->start = address;
    return 0;
}

extern "C" int amx_StrLen(int *source, unsigned int *length)
{
    unsigned char *cursor;
    int offset;
    int value;
    int first = *source;
    unsigned int count;
    if (first >= 0x100) {
        count = strlen((char *)source);
        if (amx_LittleEndian != 0) {
            offset = (count >> 2) * 4;
            count -= count & 3;
            value = *(int *)(offset + (int)source);
            if (value & ((unsigned long long)(-1LL << 32) >> 8)) {
                do {
                    value <<= 8;
                    count++;
                } while (value & ((unsigned long long)(-1LL << 32) >> 8));
            }
        }
    } else {
        count = 0;
        if (first != 0) {
            cursor = (unsigned char *)source;
            do {
                cursor += 4;
                count++;
            } while (*(int *)cursor != 0);
        }
    }
    *length = count;
    return 0;
}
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
