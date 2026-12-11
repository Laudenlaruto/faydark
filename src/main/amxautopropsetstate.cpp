// Unit main/amxAutoPropSetState: amx natives that take an object or script name.
#include "script.h"
#include "mcconfig.h"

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

class Creature;
class GameObject {
public:
    char pad000[0xC];
    unsigned int flags;         // 0x0C: 0x20 marks a creature
    char *findTagString(char *key, int index);
};
int objectFindObject(char *name, GameObject **out, int mask);
void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

// The effect that turns one creature into another; only its constructor is called here.
class ParticleMorphEffect {
public:
    char pad000[0x5C];
    ParticleMorphEffect(Creature *from, Creature *to);
};

int amxParticleMorph(__amx *amx, int *params)
{
    struct {
        char a[0xA0];
        int *addrA;
        char padA[0xC];
        GameObject *oa;
        char padA2[0x7FC];
        char b[0xA0];
        int *addrB;
        char padB[0xC];
        GameObject *ob;
        char padB2[0x7FC];
    } l;
    Creature *from = 0;
    Creature *to = 0;
    amx_GetAddr(amx, params[1], &l.addrA);
    amx_GetString(l.a, l.addrA);
    objectFindObject(l.a, &l.oa, 0x200);
    amx_GetAddr(amx, params[2], &l.addrB);
    amx_GetString(l.b, l.addrB);
    objectFindObject(l.b, &l.ob, 0x200);
    if (l.oa != 0) {
        from = (l.oa->flags & 0x20) ? (Creature *)l.oa : 0;
    }
    if (l.ob != 0) {
        to = (l.ob->flags & 0x20) ? (Creature *)l.ob : 0;
    }
    if (from != 0) {
        if (to != 0) {
            new (blockAlloc(0x5C)) ParticleMorphEffect(from, to);
        }
    }
    return 0;
}

struct ParticleDef;
extern ParticleDef *scriptParticles[3];
void P_AddParticle(ParticleDef *def, Point3 *pos, Point3 *angle, float f);

// Starts script particle `id` (-1: the first) at an offset from a named object.
int amxAddParticleOnObject(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    float posv[4];
    float angv[4];
    Point3 *pos = (Point3 *)posv;
    Point3 *ang = (Point3 *)angv;
    pos->x = (float)params[3];
    pos->y = (float)params[4];
    pos->z = (float)params[5];
    ang->x = (float)params[6];
    ang->y = (float)params[7];
    ang->z = (float)params[8];
    amx_GetAddr(amx, params[2], &addr);
    amx_GetString(buf, addr);
    Point3 *at = (Point3 *)((char *)objectFindObject(buf) + 0x10);
    pos->x += at->x;
    pos->y += at->y;
    pos->z += at->z;
    if (params[1] == -1) {
        P_AddParticle(scriptParticles[0], pos, ang, 0.0f);
    } else {
        P_AddParticle(scriptParticles[params[1]], pos, ang, 0.0f);
    }
    return 0;
}

void P_UpdateParticleType(ParticleDef *def, int a, int b, int c, int d, int e, int f, int g, int h, float x, float y,
                          float z, int i, int j, int k, void (*fn)(void *));

// Reconfigures script particle type params[1] from the remaining parameters.
int amxSetParticle(__amx *amx, int *params)
{
    P_UpdateParticleType(scriptParticles[params[1]], params[2], params[3], params[4], params[5], params[6], params[7], params[8],
                         params[9], (float)params[10], (float)params[11], (float)params[12], params[13], params[14], params[15], 0);
    return 0;
}

extern int nmPlayers;
void inventoryGetItemIndex(int player, char *name, int *index, int *count);
void removeItemFromInventory(int player, int index, int count, int flags);

// Takes a named item out of one player's inventory (-1: every player's).
int amxRemovePlayerItem(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int index;
        int count;
    } l;
    l.index = -1;
    l.count = 0;
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.buf, l.addr);
    if (params[1] == -1) {
        for (int i = 0; i < nmPlayers; i++) {
            inventoryGetItemIndex(i, l.buf, &l.index, &l.count);
            if (l.index != -1) {
                removeItemFromInventory(i, l.index, l.count, 0);
            }
        }
    } else {
        inventoryGetItemIndex(params[1], l.buf, &l.index, &l.count);
        if (l.index != -1) {
            removeItemFromInventory(params[1], l.index, l.count, 0);
        }
    }
    return 0;
}

// A vehicle object seen through its vtable; none of the virtuals is defined here, so no vtable is emitted.
class VehicleObject {
public:
    char pad004[0x48];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Notify(int player);
};
struct PlayerFlags {
    int a, b, c, d;
};
struct PlayerVitals {
    int pad0, pad4, pad8;
    float health;               // 0xC
    float maxHealth;            // 0x10
};
struct PlayerSlot {
    char pad0000[0x24];
    char savedLevel[0x20];      // 0x24: the level the character was saved in
    char pad0044[0xA0 - 0x44];
    PlayerVitals vitals;       // 0xA0
    char pad00B4[0xE0 - 0xB4];
    struct {
        int pad0;
        int pad4;
        int gold;               // 0xE8
    } purse;                    // 0xE0
    char pad00EC[0x5570 - 0xEC];
    PlayerFlags *flags;         // 0x5570
    char pad5574[0x5DA0 - 0x5574];
    struct {
        unsigned short pad0;
        unsigned short zonePrevent;  // 0x5DA2: counts down after a "zone prevented" message
        char pad4[0x10 - 4];
    } tail;                     // 0x5DA0
};
extern PlayerSlot player[];
extern int activePlayer;

int amxPutPlayersInVehicle(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    VehicleObject *o = (VehicleObject *)objectFindObject(buf);
    if (o != 0) {
        if (activePlayer != -1) {
            o->Notify(activePlayer);
        }
        for (int i = 0; i < nmPlayers; i++) {
            if (i != activePlayer && !(player[i].flags->d & 8)) {
                o->Notify(i);
            }
        }
    }
    return 0;
}

extern char noMonsters;
int queryInventoryItem(char *name, int player);
void givePlayerExperience(int player, int amount);

// Clears noMonsters when a live creature is seen.
void objectIterateGrid(void (*f)(GameObject *));
void checkForMonsters(GameObject *obj)
{
    unsigned int f = obj->flags;
    if (f & 0x40)
        return;
    if ((f & 0x28) == 0x20) {
        noMonsters = 0;
    }
}

extern char DLG_FireUpShopOnExit;
extern int nmPlayersAlive;
extern int playersAlive[4];
int DLG_Active(void);
int netPlayerIsLocal(int player);
void shopStart(int player, int a, int b);

// Opens the shop for every local player, or once the dialog that is running closes.
int amxActivateShop(__amx *amx, int *params)
{
    if (DLG_Active()) {
        DLG_FireUpShopOnExit = 1;
    } else {
        for (int i = 0; i < nmPlayersAlive; i++) {
            if (netPlayerIsLocal(playersAlive[i]))
                shopStart(playersAlive[i], 0, 1);
        }
    }
    return 0;
}

extern char floorDrawEnable;
extern char objectDrawEnable;
extern int gameNoDraw;
extern unsigned char gameOver;
extern int gamePause;
extern int gameDifficulty;
void MC_SaveConfig(void);

// Ends the game: stops drawing, pauses, and records on the memory card which difficulty was beaten.
int amxSaveEndConfig(__amx *amx, int *params)
{
    floorDrawEnable = 0;
    objectDrawEnable = 0;
    gameNoDraw = 1;
    gameOver = 1;
    gamePause = 1;
    if (gameDifficulty == 1)
        MC_GameConfig.f00 |= 1;
    else if (gameDifficulty == 2)
        MC_GameConfig.f00 |= 2;
    MC_SaveConfig();
    return 0;
}

extern const char D_00483A28[]; // "fx.lmp"
extern const char D_004615A8[]; // "spel_cas_curelw.anm"
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

// Plays the cure sound on the first player and tops up every player whose health is above zero.
int amxHealPlayer(__amx *amx, int *params)
{
    soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00483A28, (char *)D_004615A8), (GameObject *)player[0].flags, 1.0f);
    for (int i = 0; i < nmPlayers; i++) {
        PlayerVitals *v = &player[i].vitals;
        if (v->health > 0.0f)
            v->health = v->maxHealth;
    }
    return 0;
}

class Spell {
public:
    char pad000[0x20];
};
class Skill;
class Creature {
public:
    void addSpell(Spell *spell);
};
class SpellHornOmenEffect : public Spell {
public:
    SpellHornOmenEffect(int a, Creature *owner, Skill *skill);
};
extern Skill *skills[];

// Puts the horn-omen effect on every player's creature.
int amxHornOmen(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++) {
        if (player[i].flags) {
            SpellHornOmenEffect *s = new (blockAlloc(sizeof(SpellHornOmenEffect))) SpellHornOmenEffect(1, (Creature *)player[i].flags, skills[29]);
            ((Creature *)player[i].flags)->addSpell(s);
        }
    }
    return 0;
}

// How many of the objects with the given name are still alive (not both 0x20 and 0x08 set).
// NONMATCHING: 18/37; retail frame is 0x2C0 (ours 0x2D0) and its loop uses movn with an s0+a2 indexed pointer.
#ifdef NONMATCHING
int amxCountLiveObjects(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        char pad[0xC];
        GameObject *list[0x80];
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    GameObject **p = l.list;
    objectFindObject(l.buf, p, 0x80);
    int count = 0;
    for (int i = 0; p[i]; i++) {
        if (((int)p[i]->flags & 0x28) != 0x28)
            count++;
    }
    return count;
}
#endif

extern "C" char *strcpy(char *dst, const char *src);

// Forgets where every player's recall spell would take them.
int amxClearRecall(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++)
        strcpy(player[i].savedLevel, "None");
    return 0;
}

// Player 1 stays the active player while they live; otherwise the second one takes over in a two-player game.
int amxSetBestActivePlayer(__amx *amx, int *params)
{
    if (!player[0].flags || (player[0].flags->d & 8)) {
        if (nmPlayers == 2)
            activePlayer = 1;
        else
            activePlayer = 0;
    } else {
        activePlayer = 0;
    }
    return activePlayer;
}

struct VPosSub {
    char pad000[0x34C];
    float v34C;
    char pad350[0x90C - 0x350];
    float v90C;
};
struct VPosObj {
    char pad000[0xC];
    unsigned flags;
    char pad010[0x530 - 0x10];
    VPosSub *sub;
};

// The vertical position (scaled by 128) of the first living player whose body reports one above zero.
int amxGetPlayerVPosition(__amx *amx, int *params)
{
    float best = 0.0f;
    for (int i = 0; i < nmPlayers; i++) {
        VPosObj *p = (VPosObj *)player[i].flags;
        if (p && !(p->flags & 8) && p->sub) {
            if (best < p->sub->v90C)
                best = p->sub->v34C;
        }
    }
    return (int)(best * 128.0f);
}

struct VDirRef {
    char pad000[0xC];
    Point3 dir;
};
struct VDirObj {            // the player's body and its sub-object share one view
    char pad000[0xC];
    unsigned flags;
    char pad010[0x348 - 0x10];
    float v348;
    char pad34C[0x468 - 0x34C];
    Point3 v468;
    char pad474[0x530 - 0x474];
    VDirObj *sub;
    char pad534[0x910 - 0x534];
    VDirRef *ref;
};

#ifdef NONMATCHING  // 27/64 aligned: retail keeps the player pointer in v1 and the loop count in a1/a2 and schedules the three negated loads first; we allocate a0/a2/a3
// 1 when the first living player in a fast move faces the same way as its reference, -1 when they differ markedly.
int amxGetPlayerVDir(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayersAlive; i++) {
        VDirObj *p = (VDirObj *)player[playersAlive[i]].flags;
        if (p && !(p->flags & 8) && (p = p->sub) && 2.0f < p->v348) {
            Point3 v;
            v.x = -p->v468.x;
            v.y = -p->v468.y;
            v.z = -p->v468.z;
            Point3 *d = &p->ref->dir;
            float dot = v.x * d->x + v.y * d->y + v.z * d->z;
            if (0.0f < dot)
                return 1;
            if (dot < 0.707f)
                return -1;
        }
    }
    return 0;
}
#endif

struct DistObj {
    char pad000[0x10];
    Point3 pos;
};

extern "C" float sqrtf(float);

// Distance from the named object to the nearest living player, capped at 100000.
int amxClosestPlayerDist(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    DistObj *o = (DistObj *)objectFindObject(buf);
    float best = 100000.0f;
    for (int i = 0; i < nmPlayersAlive; i++) {
        DistObj *p = (DistObj *)player[playersAlive[i]].flags;
        if (p) {
            Point3 *q = &p->pos;
            Point3 *r = &o->pos;
            float dx = q->x - r->x;
            float dy = q->y - r->y;
            float dz = q->z - r->z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d < best)
                best = d;
        }
    }
    return (int)best;
}

struct _cutscene;
void cutStartScene(_cutscene *c, char *name);
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern char levelName[];
extern const char D_00483A08[]; // "%s.lmp"
extern const char D_00483A20[]; // "%s.cut"

// Starts the cutscene named by the script, from the current level's lump.
int amxCutscene(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        int *addr;
        int pad[3];
        char lump[0x50];
        char cut[0x50];
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.name, l.addr);
    sprintf(l.lump, D_00483A08, levelName + 0x51);
    sprintf(l.cut, D_00483A20, l.name);
    cutStartScene((_cutscene *)lumpFindResource(l.lump, l.cut), l.cut);
    return 0;
}

#ifdef NONMATCHING  // 32/35 aligned: retail reloads the next entry after the loop test (upstream uses volatile)
// Makes every object found under a name follow its path (sets the path-follow bit).
int amxFollowPath(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        unsigned list[0x200];
    } l;
    unsigned *list;
    unsigned *p;
    char *obj;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    list = l.list;
    objectFindObject(l.buf, (GameObject **)list, 0x200);
    if (*list != 0) {
        p = list;
        do {
            obj = (char *)*p;
            p++;
            if (*(unsigned *)(obj + 0xC) & 0x20)
                *(unsigned long long *)(obj + 0xA0) |= 0x8000000;
        } while (*p != 0);
    }
    return 0;
}
#endif

extern float D_0047FCB0;
extern float D_0047FCB4;
extern float gamePlayerLightAttenuate;

#ifdef NONMATCHING  // 17/36 aligned: retail multiplies target right after the join (upstream makes D_0047FCB0 volatile)
// Moves the player light attenuation one step towards the target (which depends on the player count); 1 once it gets there.
int amxDecayPlayerLights(__amx *amx, int *params)
{
    float t, target, delta, cur;
    if (nmPlayersAlive == 2)
        t = params[2];
    else
        t = params[1];
    target = t * D_0047FCB0;
    delta = params[3] * D_0047FCB4;
    cur = gamePlayerLightAttenuate + delta;
    if ((delta > 0.0f && target <= cur) || (delta < 0.0f && cur <= target)) {
        gamePlayerLightAttenuate = target;
        return 1;
    }
    gamePlayerLightAttenuate = cur;
    return 0;
}
#endif

int soundMakeSequenceUnpausable(int seq);

// Plays a sequence from a lump (both names come from the script) and makes it keep playing while paused.
int amxSoundSequence(__amx *amx, int *params)
{
    struct {
        char lump[0xA0];
        char name[0xA0];
        int *addr;
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.lump, l.addr);
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.name, l.addr);
    soundMakeSequenceUnpausable(soundPlaySequence((AnimationHeader *)lumpFindResource(l.lump, l.name), 0, 1.0f));
    return 0;
}

struct DlgPacket;
struct LumpEntry {
    int pad0;
    DlgPacket *data;
};
void *lumpLoad(char *name);
LumpEntry *lumpFind(void *lump, char *name);
void DLG_StartDialog(char *name, DlgPacket *pkt, int extra1, int extra2);
extern const char D_00483A00[]; // "%s.dbin"

struct AnimationState;
void animInitState(AnimationState *a);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);
void animSetToEnd(AnimationState *a);
void animResetFramestates(AnimationState *a);
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
extern const char D_00483A10[]; // "lump"
extern const float D_0047FC98;  // 0.3f

#ifdef NONMATCHING  // 70/72 aligned: the transition call's delay slot holds move a1,v0 in retail where we fill it with the float load
// Starts the animation named by the script on a prop: replaces its state outright when the mode is -1, else blends to it.
int amxStartPropAnim(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        char obj[0xA0];
        int *addr;
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.obj, l.addr);
    GameObject *o = (GameObject *)objectFindObject(l.obj);
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.name, l.addr);
    if (params[3] == -1) {
        AnimationState *st = (AnimationState *)((char *)o + 0x54);
        animInitState(st);
        animAdd(st, (AnimationHeader *)lumpFindResource(o->findTagString((char *)D_00483A10, 0), l.name), 6);
        animSetToEnd(st);
        animResetFramestates(st);
    } else {
        AnimationHeader *h = (AnimationHeader *)lumpFindResource(o->findTagString((char *)D_00483A10, 0), l.name);
        animAddTransitionTo((AnimationState *)((char *)o + 0x54), h, D_0047FC98, params[3]);
    }
    return 0;
}
#endif

extern const float D_0047FC94;

class type_info {
public:
    const char *name;
    virtual ~type_info();
    bool operator==(const type_info &) const;
};
class Prop;
class PhProp;
class ItemProp;
class AutoProp {
public:
    char pad0[0x48];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void SetState(int state);
};

struct HitBody {
    char pad0[0x10];
    Point3 pos;                 // 0x10
    char pad1c[0x2EC - 0x1C];
    unsigned short angle;       // 0x2EC
    char pad2ee[0x2F4 - 0x2EE];
    float knock;                // 0x2F4
    char pad2f8[0x48 - 0x48];
    char *vtable() { return *(char **)((char *)this + 0x48); }
};
short iatan2(float y, float x);
struct HitThunk {
    short adj;
    short pad;
    void (*fn)(void *self, float f, int a, int b);
};

#ifdef NONMATCHING  // 103/105 aligned: only the preheader order of `li s4,sizeof(PlayerSlot)` and `move s2,s3` differs
// Knocks back (and turns) every living player within the radius of the named object.
int amxHitPlayers(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    Point3 v;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    char *target = (char *)objectFindObject(buf);
    for (int i = 0; i < nmPlayersAlive; i++) {
        Point3 *tp = (Point3 *)(target + 0x10);
        HitBody *b = (HitBody *)player[playersAlive[i]].flags;
        Point3 *bp = &b->pos;
        float dx = bp->x - tp->x;
        float dy = bp->y - tp->y;
        float dz = bp->z - tp->z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) < (float)params[2]) {
            v.x = dx;
            HitThunk *t = (HitThunk *)(b->vtable() + 0x10);
            float f = (float)params[3];
            v.y = bp->y - tp->y;
            v.z = bp->z - tp->z;
            t->fn((char *)b + t->adj, f, 0, 0);
            ((HitBody *)player[playersAlive[i]].flags)->knock = (float)params[4];
            ((HitBody *)player[playersAlive[i]].flags)->angle = iatan2(v.y, v.x);
        }
    }
    return 0;
}
#endif

extern const float D_0047FC9C;
extern const float D_0047FCA0;
int objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);

class ReapObject {
public:
    char pad0[0x0C];
    unsigned flags;             // 0x0C
    char pad10[0x48 - 0x10];
    virtual void Reap(int how);
};

#ifdef NONMATCHING  // 83/106 aligned: retail loads the list entry in the loop's delay slot and reloads flags per path; box store order and the o->flags CSE differ
// Kills every creature or prop standing inside the huge box around the origin.
int amxReapEnemies(__amx *amx, int *params)
{
    GameObject *list[0x200];
    Point3 lo, hi;
    lo.x = D_0047FC9C;
    lo.z = D_0047FC9C;
    lo.y = D_0047FC9C;
    hi.x = D_0047FCA0;
    hi.z = D_0047FCA0;
    hi.y = D_0047FCA0;
    objectFindInBox(lo, hi, list, 0x200);
    GameObject **p = list;
    while (*p) {
        ReapObject *o = (ReapObject *)*p;
        if ((o->flags & 0x28) == 0x28 || typeid(*o) == typeid(PhProp *) || typeid(*o) == typeid(Prop *) || typeid(*o) == typeid(ItemProp *)) {
            if (!(o->flags & 0x40)) {
                if (o)
                    o->Reap(3);
            }
        }
        p++;
    }
    return 0;
}
#endif

#ifdef NONMATCHING  // 57/62 aligned: only the list-walk operand order differs (addu s1,s2,a2 in retail; ours a2,s2)
// Sets the state of every AutoProp found under the name.
int amxAutoPropSetState(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        int *addr;
        int pad[3];
        AutoProp *list[0x64];
    } l;
    int i = 0;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.name, l.addr);
    AutoProp **p = l.list;
    objectFindObject(l.name, (GameObject **)p, 0x64);
    if (*p) {
        do {
            if (typeid(*p[i]) == typeid(AutoProp))
                p[i]->SetState(params[2]);
            i++;
        } while (p[i]);
    }
    return 0;
}
#endif

void objectUpdateInGrid(GameObject *obj);
struct RideThunk {
    short adj;
    short pad;
    void (*fn)(void *self, Point3 *in, Point3 *out, unsigned short *angle);
};
struct RideObject {
    char pad0[0x10];
    Point3 pos;                 // 0x10
    char pad1c[0x38 - 0x1C];
    unsigned short facing;      // 0x38
};
struct RideSource {
    char pad0[0x48];
    char *vtable;               // 0x48
};

// Places the first object where the second's attachment point (offset by the script's x/y/z) lies, and turns it to match.
int amxEntityRideVehicle(__amx *amx, int *params)
{
    struct {
        char b[0xA0];
        char a[0x80];
        int *addr;
        int pad[3];
        Point3 in;
        int padIn;
        Point3 out;
        int padOut;
        unsigned short angle;
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.a, l.addr);
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.b, l.addr);
    RideSource *src = (RideSource *)objectFindObject(l.b);
    RideObject *dst = (RideObject *)objectFindObject(l.a);
    Point3 *in = &l.in;
    Point3 *out = &l.out;
    in->x = (float)params[3];
    in->y = (float)params[4];
    in->z = (float)params[5];
    RideThunk *t = (RideThunk *)(src->vtable + 0x98);
    t->fn((char *)src + t->adj, in, out, &l.angle);
    dst->pos = *out;
    dst->facing = l.angle + params[6];
    objectUpdateInGrid((GameObject *)dst);
    return 0;
}

#ifdef NONMATCHING  // 74/90 aligned: list-walk register allocation (same unsolved shape as amxTrigger)
// Starts the animation named by the script on every creature the object name matches.
int amxStartNPCAnim(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        char obj[0xA0];
        char lump[0xA0];
        int *addr;
        GameObject *list[0x200] __attribute__((aligned(16)));
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.obj, l.addr);
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.lump, l.addr);
    amx_GetAddr(amx, params[3], &l.addr);
    amx_GetString(l.name, l.addr);
    objectFindObject(l.obj, l.list, 0x200);
    GameObject **p = l.list;
    if (*p) {
        int i = 0;
        do {
            GameObject *o = *(GameObject **)((char *)p + i);
            i += 4;
            if (o->flags & 0x20) {
                if (params[4] == -1) {
                    AnimationState *st = (AnimationState *)((char *)o + 0x120);
                    animInitState(st);
                    animAdd(st, (AnimationHeader *)lumpFindResource(l.lump, l.name), 6);
                    animSetToEnd(st);
                    animResetFramestates(st);
                } else {
                    AnimationHeader *h = (AnimationHeader *)lumpFindResource(l.lump, l.name);
                    animAddTransitionTo((AnimationState *)((char *)o + 0x120), h, D_0047FC94, params[4]);
                }
            }
        } while (*(GameObject **)((char *)p + i));
    }
    return 0;
}
#endif

// Starts the dialog named by the script, loading its packet from the current level's lump.
int amxStartDialog(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        char dbin[0x80];
        int *addr;
        int pad[3];
        char lump[0x50];
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.name, l.addr);
    sprintf(l.dbin, D_00483A00, l.name);
    sprintf(l.lump, D_00483A08, levelName + 0x51);
    LumpEntry *e = lumpFind(lumpLoad(l.lump), l.dbin);
    DLG_StartDialog(l.name, e->data, params[2], params[3]);
    return 0;
}

extern char netNetworkMode;
extern const char D_00483A18[]; // "noZone3"
unsigned short *textGetString(char *key);
int netGetLocalPlayerNm(int idx);
void hudSetInfoMessage(unsigned short *msg, int time, int who, char flag);

// In a network game: 1 (with a message for the local player) while the active player's zone-prevent timer is running, else arms the timer.
static inline int zonePreventBody(void)
{
    if (netNetworkMode && activePlayer != -1) {
        if (player[activePlayer].tail.zonePrevent != 0) {
            if (netPlayerIsLocal(activePlayer))
                hudSetInfoMessage(textGetString((char *)D_00483A18), 180, netGetLocalPlayerNm(0), 0);
            return 1;
        }
        player[activePlayer].tail.zonePrevent = 900;
    }
    return 0;
}

int checkZonePrevent(void)
{
    return zonePreventBody();
}

extern char scriptInPostAction;
void gameNetKick(int keep);
void doNewWorld(char *name);

// Starts the world named by the script unless the zone-prevent timer is running (always allowed from a post action).
int amxNewWorld(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        int *addr;
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.name, l.addr);
    if (!scriptInPostAction) {
        if (zonePreventBody())
            return 0;
    }
    gameNetKick(0);
    doNewWorld(l.name);
    return 0;
}

struct VSlot {              // a virtual table entry: this adjustment, then the function
    short adj;
    short pad;
    void (*fn)(void *self, int arg);
};

// Like amxNewWorld, but loads the named world with no orientation (marker byte -1).
int amxSimpleNewWorld(__amx *amx, int *params)
{
    struct {
        char name[0xA0];
        int *addr;
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.name, l.addr);
    if (!scriptInPostAction) {
        if (zonePreventBody())
            return 0;
    }
    gameNetKick(0);
    levelName[0x50] = -1;
    strcpy(levelName, l.name);
    return 0;
}

#ifdef NONMATCHING  // 20/44 aligned: retail walks the list by byte index (s2 + s1) with p kept in a saved register; we get a pointer walk
// Calls the trigger virtual (slot 3 of the table at 0x48) of every object found under a name.
int amxTrigger(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        char *list[0x64];
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    char **p = l.list;
    objectFindObject(l.buf, (GameObject **)p, 0x64);
    unsigned i = 0;
    while (p[i]) {
        char *o = p[i++];
        VSlot *s = (VSlot *)(*(char **)(o + 0x48) + 0x18);
        s->fn(o + s->adj, params[2]);
    }
    return 0;
}
#endif

struct VSlotI {
    short adj;
    short pad;
    int (*fn)(void *self, void *arg);
};
struct TypeName {
    char *name;
};
TypeName *typeTrigger(void) __asm__("__tf7Trigger");
void objectFindObjectByClass(char *name, GameObject **out, int max);

#ifdef NONMATCHING  // 27/62 aligned: retail walks the list by byte index with the base in s4 and the entry in s0 (same as amxTrigger)
// 1 when the named object is inside the zone of any enabled trigger.
int amxObjectInPlayerTrigger(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        char *list[0x32];
    } l;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    void *obj = objectFindObject(l.buf);
    if (obj == 0)
        return 0;
    char **p = l.list;
    objectFindObjectByClass(typeTrigger()->name, (GameObject **)p, 0x32);
    unsigned i = 0;
    while (p[i]) {
        char *t = p[i++];
        if (*(int *)(t + 0x68) != -1) {
            VSlotI *s = (VSlotI *)(*(char **)(t + 0x48) + 0x88);
            if (s->fn(t + s->adj, obj))
                return 1;
        }
    }
    return 0;
}
#endif

class LightEffect : public GameObject {
public:
    LightEffect(Point3 pos, float a, float b, float c, float d, float e, float f, float g, float h, float i,
                float j, float k, float l, GameObject *owner = 0, int flag = 0);
};
extern const float D_0047FCA8;

#ifdef NONMATCHING  // 54/63 aligned: argument loads/stores are scheduled differently (retail stores 1.0f before loading D_0047FCA8, multiplies last)
// Spawns a light effect at a position given by the script (colours, radii and duration are script cells).
int amxLightEffect(__amx *amx, int *params)
{
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    Point3 pos;
    Point3 *pp = &pos;
    pp->x = addr[0];
    pp->y = addr[1];
    pp->z = addr[2];
    new (blockAlloc(0xBC)) LightEffect(pos, params[3], params[4], params[5], params[6], params[7], params[8], params[9],
                                       params[10], params[11], params[12], 1.0f, params[2] * D_0047FCA8);
    return 0;
}
#endif

void playerPlaySound(int who, int sound);

// Plays the item pickup sound for the active player (or the other one when they are down).
int amxPlayGotItemSound(__amx *amx, int *params)
{
    int who = activePlayer;
    if (who < 0)
        activePlayer = 0;
    else if (who >= 2)
        activePlayer = 1;
    if (nmPlayers >= 2 && player[who].vitals.health <= 0)
        who = (activePlayer ^ 1) != 0;
    playerPlaySound(who, 9);
    return 0;
}

struct ScriptArgs {         // the running script object, as far as its argument list goes
    char pad000[0x2C];
    char **argv;                // 0x2C: null-terminated "name=value" strings
};
extern ScriptArgs *currentRunningObject;
extern "C" int strncmp(const char *a, const char *b, unsigned int n);
extern const char D_00483A40[]; // "level="
void gameNetKick(int keep);
extern "C" unsigned int strlen(const char *s);
extern "C" char *strcat(char *dst, const char *src);
extern "C" int atoi(const char *s);
extern const char D_004615C0[]; // "orientation="
extern const char D_00483A48[]; // " - "
extern const char D_004615D0[]; // "NO ORIENTATION"

// Names the next world and picks its starting orientation from the script's "orientation=" argument (-1 when there is none).
void doNewWorld(char *name)
{
    char text[0x70];
    int found = 0;
    strcpy(text, name);
    strcpy(levelName, name);
    if (currentRunningObject) {
        char **p = currentRunningObject->argv;
        while (*p) {
            if (strncmp(*p, D_004615C0, 12) == 0) {
                found = 1;
                levelName[0x50] = atoi(*p + 12);
            }
            p++;
        }
    }
    if (!found) {
        if (strlen(text))
            strcat(text, D_00483A48);
        strcat(text, D_004615D0);
        levelName[0x50] = -1;
    }
}

void doNewWorld(char *name);

// Loads the world named by the script's "level=" argument.
int amxNewWorldParameter(__amx *amx, int *params)
{
    char **p = currentRunningObject->argv;
    while (*p) {
        if (strncmp(*p, D_00483A40, 6) == 0) {
            gameNetKick(0);
            doNewWorld(*p + 6);
            return 0;
        }
        p++;
    }
    return 0;
}

// 1 when no live creature is left in the world.
int amxCheckIfAnyMonstersRemain(__amx *amx, int *params)
{
    noMonsters = 1;
    objectIterateGrid(checkForMonsters);
    return noMonsters == 0;
}

// How many of a named item the players hold between them.
int amxPlayerHasItem(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
    } l;
    int i = 0;
    int total = 0;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    for (; i < nmPlayers; i++) {
        total += queryInventoryItem(l.buf, i);
    }
    return total;
}

int amxGivePlayerExp(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++) {
        givePlayerExperience(i, params[1]);
    }
    return 0;
}

static inline PlayerSlot *PlayerPurse(int i) { return &player[i]; }

// Splits gold evenly between the players.
int amxGivePlayerGold(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++) {
        int *p = &PlayerPurse(i)->purse.pad0;
        p[2] += params[1] / nmPlayers;
    }
    return 0;
}

int amxTakePlayerGold(__amx *amx, int *params)
{
    for (int i = 0; i < nmPlayers; i++) {
        int *p = &PlayerPurse(i)->purse.pad0;
        p[2] -= params[1] / nmPlayers;
        if (p[2] < 0) {
            p[2] = 0;
        }
    }
    return 0;
}

// Turns collision off (non-zero) or on for a named object.
int amxSetNoCollide(__amx *amx, int *params)
{
    char buf[0xA0];
    int *addr;
    amx_GetAddr(amx, params[1], &addr);
    amx_GetString(buf, addr);
    GameObject *o = (GameObject *)objectFindObject(buf);
    if (params[2] != 0) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
    return 0;
}

struct VtEntry {
    short delta;
    short index;
    void (*fn)(void *, int);
};
struct VtObject {
    char pad000[0x48];
    VtEntry *vt;                // 0x48
};

// Sends message 3 to every object matching a name.
int amxDeleteObjects(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        VtObject *arr[25];
    } l;
    VtObject **arrp;
    int i;
    VtObject *obj;
    VtEntry *t;
    i = 0;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    arrp = l.arr;
    objectFindObject(l.buf, (GameObject **)arrp, 0x19);
    // Near miss (41/43): retail tests the first entry in v0, we use v1.
    if (*(void **)((char *)arrp) != 0) {
        for (;;) {
            obj = *(VtObject **)((char *)arrp + (i << 2));
            t = obj->vt + 1;
            t->fn((char *)obj + t->delta, 3);
            i++;
            if (*(void **)((char *)arrp + (i << 2)) == 0)
                break;
        }
    }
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

// Registers every native of the table with the script (-1: the table is zero-terminated).
void amxRegisterNatives(__amx *amx)
{
    amx_Register(amx, nativeList, -1);
}

void objectRemoveFromGrid(GameObject *obj);
void objectUpdateInGrid(GameObject *obj);

#ifdef NONMATCHING  // 53/61 aligned: retail keeps the list entry in v0 and the scratch in v1; we copy it v0 -> v1
// Moves every object found under the first name onto the position (and 0x38 field) of the object named second.
int amxMoveMonster(__amx *amx, int *params)
{
    struct {
        char a[0xA0];
        char b[0xA0];
        int *addr;
        int pad[3];
        GameObject *list[0x200];
    } l;
    GameObject **p;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.a, l.addr);
    GameObject **first = l.list;
    objectFindObject(l.a, first, 0x200);
    amx_GetAddr(amx, params[2], &l.addr);
    amx_GetString(l.b, l.addr);
    char *dst = (char *)objectFindObject(l.b);
    if (dst != 0) {
        if (*first != 0) {
            p = l.list;
            do {
                *(Point3 *)((char *)*p + 0x10) = *(Point3 *)(dst + 0x10);
                *(unsigned short *)((char *)*p + 0x38) = *(unsigned short *)(dst + 0x38);
                objectUpdateInGrid(*p);
                p++;
            } while (*p != 0);
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING  // 29/33 aligned: retail reloads *p for the call argument (upstream uses volatile)
// Takes every object found under a name out of the collision grid and hides it (flag 8 of byte 0x23A).
int amxHideMonster(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        GameObject *list[0x200];
    } l;
    GameObject **p;
    char *obj;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    p = l.list;
    objectFindObject(l.buf, p, 0x200);
loop:
    if (*p != 0) {
        objectRemoveFromGrid(*p);
        obj = (char *)*p;
        p++;
        if (*(unsigned *)(obj + 0xC) & 0x20)
            obj[0x23A] |= 8;
        goto loop;
    }
    return 0;
}

#endif

#ifdef NONMATCHING  // 33/37 aligned: same reload
// The reverse: puts the objects found under a name back in the grid and clears the hidden flag.
int amxShowMonster(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        GameObject *list[0x200];
    } l;
    GameObject **p;
    char *obj;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    p = l.list;
    objectFindObject(l.buf, p, 0x200);
    while (*p != 0) {
        objectUpdateInGrid(*p);
        obj = (char *)*p;
        p++;
        if (*(unsigned *)(obj + 0xC) & 0x20)
            obj[0x23A] &= ~8;
    }
    return 0;
}
#endif

struct Vec3i {
    int a, b, c;
};

#ifdef NONMATCHING  // 40/43 aligned: retail reloads the next entry after the loop test (upstream uses volatile)
// Stops every object found under a name following a path: clears the path-follow bit and copies its position to its target.
int amxStopFollowingPath(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        unsigned list[0x200];
    } l;
    unsigned *list;
    unsigned *p;
    char *obj;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    list = l.list;
    objectFindObject(l.buf, (GameObject **)list, 0x200);
    if (*list != 0) {
        p = list;
        do {
            obj = (char *)*p;
            p++;
            if (*(unsigned *)(obj + 0xC) & 0x20) {
                *(unsigned long long *)(obj + 0xA0) &= ~0x8000000;
                *(Vec3i *)(obj + 0x308) = *(Vec3i *)(obj + 0x10);
            }
        } while (*p != 0);
    }
    return 0;
}

// Makes every object found under a name friendly.
int amxFriendly(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        unsigned list[0x200];
    } l;
    unsigned *list;
    unsigned *p;
    char *obj;
    unsigned f;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    list = l.list;
    objectFindObject(l.buf, (GameObject **)list, 0x200);
    if (*list != 0) {
        p = list;
        do {
            obj = (char *)*p;
            p++;
            f = *(unsigned *)(obj + 0xC);
            if (f & 0x20) {
                *(unsigned long long *)(obj + 0xA0) |= 0x4000000;
                *(unsigned *)(obj + 0xC) = f | 0x1000000;
            }
        } while (*p != 0);
    }
    return 0;
}

// Makes every object found under a name unfriendly again.
int amxUnFriendly(__amx *amx, int *params)
{
    struct {
        char buf[0xA0];
        int *addr;
        int pad[3];
        unsigned list[0x200];
    } l;
    unsigned *list;
    unsigned *p;
    char *obj;
    unsigned f;
    amx_GetAddr(amx, params[1], &l.addr);
    amx_GetString(l.buf, l.addr);
    list = l.list;
    objectFindObject(l.buf, (GameObject **)list, 0x200);
    if (*list != 0) {
        p = list;
        do {
            obj = (char *)*p;
            p++;
            f = *(unsigned *)(obj + 0xC);
            if (f & 0x20) {
                *(unsigned *)(obj + 0xC) = f & 0xFEFFFFFF;
                *(unsigned long long *)(obj + 0xA0) &= 0xFFFFFFFFFBFFFFFFull;
            }
        } while (*p != 0);
    }
    return 0;
}
#endif
