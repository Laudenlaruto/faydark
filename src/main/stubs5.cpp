// Small functions of 3-5 instructions: gp-relative getters/setters, tail-call thunks, libc/libstdc++ one-liners.
struct __amx;

extern int uncompCacheAlloc;
extern char textureUncompBufferLocked;
extern float desiredMusicDuckAmount;
extern void *curDlg;
extern void *dialogCreature;
extern short infoMessageTimer;
extern int queueStart;
extern int queueEnd;
extern char language;
extern int coreLoading;
extern int coreLoadingStart;
extern int drawFrameNm;
extern int halos;
extern int nmHalos;
extern int coreInterfaceFadeUpVal[4];
extern char D_00474630[];
extern char loadName[];

int DLG_Active();
int playerSelectionRunning();
int gameCheckPlayerAlive();

int textureGetCacheBufferSize() { return uncompCacheAlloc ? 0x500100 : 0; }
void texturePrepareToLockCacheBuffer() { textureUncompBufferLocked = 1; }
char *soundGetGlobalDialogFilename() { return D_00474630; }
void soundSetMusicDuckAmount(float f) { desiredMusicDuckAmount = 1.0f - f; }
int lineToY(int i) { return i * 18 + 295; }
#ifdef NONMATCHING
// retail has an `xori v1,v1,0` after loading curDlg; not reproduced (tried ?:, if, unsigned, pointer)
void *DLG_GetDialogCreature() { return curDlg ? dialogCreature : 0; }
#endif
int DLG_Active() { return curDlg != 0; }
int hudInfoMessageShowing() { return infoMessageTimer != 0; }
int commandQueueEmpty() { return queueStart == queueEnd; }
char *MC_GetLoadName() { return loadName; }
int getSummaryWidth() { return language ? 0x14E : 0x10D; }
int getSummaryGap() { return language ? 4 : 9; }

void coreStartLoading()
{
    coreLoading = 10;
    coreLoadingStart = drawFrameNm;
}

void coreInterfaceFadeUp(int i) { coreInterfaceFadeUpVal[i] = 0; }

int amxDialogRunning(__amx *amx, int *params) { return DLG_Active(); }
int amxPlayerSelRunning(__amx *amx, int *params) { return playerSelectionRunning(); }
int amxCheckPlayerAlive(__amx *amx, int *params) { return gameCheckPlayerAlive(); }

namespace map {
extern int iconListCount asm("_3map$iconListCount");
extern int revealed asm("_3map$revealed");
void init(int level);
}

void map::init(int level)
{
    iconListCount = 0;
    revealed = 0;
}

class Web {
public:
    int pad000[2];
    int drawing;                // 0x8
    int pad00C[(0x1C - 0xC) / 4];
    int f1C;                    // 0x1C
    int pad020[(0x2C - 0x20) / 4];
    int active;                 // 0x2C
    int f30;                    // 0x30
    int f34;                    // 0x34

    Web(int a, int b);
    void reset();
    int bDrawing();
    int bActive();
};
Web::Web(int a, int b)
{
    f30 = a;
    f34 = b;
    f1C = 0;
    active = 0;
    drawing = 0;
}
void Web::reset() { active = 1; }
int Web::bDrawing() { return drawing != 0; }
int Web::bActive() { return active != 0; }

class Savepoint {
public:
    char pad000[0xCC];
    int activated;              // 0xCC

    void saveActivate();
};
void Savepoint::saveActivate() { activated = 1; }

struct _modelHeader {
    char pad000[0x24];
    unsigned char n;            // 0x24
};
int modelGetNmShadowPoints(_modelHeader *h)
{
    return *(int *)((char *)h + (h->n << 4) + 4);
}

struct HaloDef;
void modelSetHalo(HaloDef *h, int n)
{
    halos = (int)h;
    nmHalos = n;
}

#ifdef NONMATCHING
// retail loads &draw into a register and then `lw 8(v1)`; GCC folds the offset into the symbol
extern int draw[];
int engineGetField() { return draw[2]; }
#endif

class Skelight {
public:
    void dropItem(int item);
};
extern long long partlist[] asm("partlist.1103");
void Skelight::dropItem(int item) { partlist[0] = 0; }

class MegatileInst {
public:
    int pad000;
    struct Tile {
        char pad000[0x56];
        unsigned char width;            // 0x56
        unsigned char height;           // 0x57
        unsigned char exitCount;        // 0x58
        char pad059[0x60 - 0x59];
        struct Exit {
            signed char zpos;           // 0x60
            unsigned char dir;          // 0x61
            unsigned char shift;        // 0x62
            char pad03[2];
        } exits[1];
    } *tile;                    // 0x4
    unsigned char rot;          // 0x8
    int getExitCount() const;
    int getExitZpos(int i) const;
    int getExitDir(int i) const;
    int getExitShift(int i) const;
    int getWidth() const;
    int getHeight() const;
};
int MegatileInst::getWidth() const
{
    if ((unsigned char)(rot & 1))
        return tile->height;
    return tile->width;
}
int MegatileInst::getHeight() const
{
    if ((unsigned char)(rot & 1))
        return tile->width;
    return tile->height;
}
int MegatileInst::getExitCount() const { return tile->exitCount; }
int MegatileInst::getExitZpos(int i) const { return tile->exits[i].zpos; }
int MegatileInst::getExitDir(int i) const { return (tile->exits[i].dir + rot) & 3; }
int MegatileInst::getExitShift(int i) const { return tile->exits[i].shift != 0; }

struct MegaRoute {
    char pad000[0x3C];
    float branch;               // 0x3C
    float curvi;                // 0x40
};
extern MegaRoute *mgrg;
float mtcGetweight2(int i, float f, const char *a, const char *b);
float mtcGetweight(int i, float f, const char *a, const char *b) { return mtcGetweight2(i, f, a, b); }
float mtcGetCurvi(int i, float f, const char *name) { return mgrg->curvi; }
float mtcGetBranchi(int i, float f, const char *name) { return mgrg->branch; }

void *blockAlloc(int n);
class GameObject {
public:
    static void *operator new(unsigned int n);
};
void *GameObject::operator new(unsigned int n) { return blockAlloc(n); }

typedef void (*pfv)();
extern pfv __new_handler[];
extern pfv __terminate_func[];
extern pfv __unexpected_func[];
pfv set_new_handler(pfv f)
{
    pfv old = __new_handler[0];
    __new_handler[0] = f;
    return old;
}
pfv set_terminate(pfv f)
{
    pfv old = __terminate_func[0];
    __terminate_func[0] = f;
    return old;
}
pfv set_unexpected(pfv f)
{
    pfv old = __unexpected_func[0];
    __unexpected_func[0] = f;
    return old;
}

extern "C" int min(int a, int b) { return a < b ? a : b; }
extern "C" int max(int a, int b) { return b < a ? a : b; }
