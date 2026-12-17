// init (unit main/playerSelectionStart): sets up the character selection screen: finds the ten display NPCs, derives the camera
// position and the light matrix of each from where it stands, resets their looks and creates one NPC per local player.
#include "creature.h"

struct V3 {
    float x, y, z;
};
struct Mat33 {
    float f[9];
};
struct Str256 {
    char b[0x100];
};
struct DummyEntry {
    char *name;
    char *num;
    int zero;
};

extern int nmPlayers;
extern int curPlayer;
extern int needEnforce;
extern int requestToExit;
extern int engineDisable30fps;
extern int hermiteTime;
extern int headerAlpha;
extern int bodyAlpha;
extern int flareDelta_00486D44;
extern float hermDeltaScale;
extern signed char playerSelectCount;
extern signed char playerSelectEnforce;
extern signed char playerSelectStartPlayer;
extern signed char playerSelectSuccessful;
extern signed char startExitFade;
extern char levelName[];
extern char D_00485FC8[];
extern char D_00485FD0[];
extern char D_00485FD8[];
extern char D_00485FE0[];
extern char D_004761F8[];
extern char D_004765B8[];
extern char D_004765C8[];
extern char D_004765D8[];
extern char D_004765E8[];
extern char D_004765F8[];
extern char D_00476608[];
extern char *npcLumpName;
extern char *targets[];                 // 0x27C bytes per target, the name first
extern void *targetObjs[];
extern signed char playerSelectInfo[];  // 0x29 bytes per player, the class at +0x20
extern unsigned short yaws[];
extern V3 hpos[];
extern V3 hvecs[];
extern Mat33 lightMats[];
extern char nameTags[][0x20];
extern char pnums[][8];
extern DummyEntry dummyList[];

extern "C" int strcmp(const char *, const char *);
extern "C" int sprintf(char *, const char *, ...);
void *objectFindObject(char *name);
void objectRemoveFromGrid(void *obj);
void objectAddToRunList(void *obj);
int scriptGetGameState(char *name);
void *lumpFindResource(char *lump, char *name);
void animAdd(void *state, void *h, int mode);
void changeHairStyle(int who, int d);
void changeHairColor(int who, int d);
void changeBeard(int who, int d);
void changeSkin(int who, int d);
void getHairAndSkin(int who);
void initPreSelect(signed char enforce);
void initNamePad(void);
void initLightInfo(void);
#ifdef NONMATCHING  // used by drafts only
void *npcCtor(void *self, V3 pos, short yaw, char *a, char *b, char *c, int i, float f, DummyEntry *e) asm("__3NPCG6Point3sPcN33ifPPc");
#endif

static inline void normalize(V3 &v)
{
    float inv = 1.0f / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

#ifdef NONMATCHING
// NONMATCHING draft, 153/494 aligned (0x784 vs 0x7e0; the vector maths is scheduled differently and the NPC loop keeps its
// temporaries in other registers): written from the asm and the m2c output (for each of the ten targets: look up
// the object, play its idle animation when the game state allows it, put the camera 90 units in front of it, build the light
// matrix from the look direction, then reset the looks; for a fresh selection create one NPC per player; finally reset the globals).
void init(void)
{
    V3 fwd, dirv, rgt, up, cross;
    char buf[0x100];
    int i;

    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    if (playerSelectCount == 0)
        playerSelectCount = 1;
    npcLumpName = (strcmp(levelName + 0x51, D_00485FC8) != 0) ? D_004765C8 : D_004765B8;
    for (i = 0; i < 10; i++) {
        char *o = (char *)objectFindObject(*(char **)((char *)targets + i * 0x27C));
        float yaw;
        V3 pos;
        targetObjs[i] = o;
        if (scriptGetGameState(D_004765D8) != 0) {
            sprintf(buf, D_004761F8, *(char **)((char *)targets + i * 0x27C));
            void *h = lumpFindResource(npcLumpName, buf);
            if (h != 0)
                animAdd(o + 0x120, h, 3);
        }
        yaws[i] = -0x4000 - *(unsigned short *)(o + 0x38);
        fwd.x = icos(*(short *)(o + 0x38));
        fwd.y = isin(*(short *)(o + 0x38));
        fwd.z = 0.0f;
        normalize(fwd);
        fwd.x *= 90.0f;
        fwd.y *= 90.0f;
        fwd.z *= 90.0f;
        pos.x = *(float *)(o + 0x10) + fwd.x;
        pos.y = *(float *)(o + 0x14) + fwd.y;
        pos.z = *(float *)(o + 0x18) + fwd.z;
        hpos[i] = pos;
        dirv.x = *(float *)(o + 0x10) - pos.x;
        dirv.y = *(float *)(o + 0x14) - pos.y;
        dirv.z = *(float *)(o + 0x18) - pos.z;
        normalize(dirv);
        cross.x = dirv.y * up.z - dirv.z * up.y;
        cross.y = dirv.z * up.x - dirv.x * up.z;
        cross.z = dirv.x * up.y - dirv.y * up.x;
        rgt = cross;
        normalize(rgt);
        lightMats[i].f[0] = rgt.x;
        lightMats[i].f[1] = rgt.y;
        lightMats[i].f[2] = rgt.z;
        lightMats[i].f[3] = dirv.x;
        lightMats[i].f[4] = dirv.y;
        lightMats[i].f[5] = dirv.z;
        lightMats[i].f[6] = up.x;
        lightMats[i].f[7] = up.y;
        lightMats[i].f[8] = up.z;
        if (i != 0) {
            V3 d;
            d.x = pos.x - hpos[i - 1].x;
            d.y = pos.y - hpos[i - 1].y;
            d.z = pos.z - hpos[i - 1].z;
            float inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            hvecs[i - 1].x = d.x * inv;
            hvecs[i - 1].y = d.y * inv;
            hvecs[i - 1].z = d.z * inv;
        }
        getHairAndSkin(i);
    }
    {
        V3 d;
        d.x = hpos[0].x - hpos[9].x;
        d.y = hpos[0].y - hpos[9].y;
        d.z = hpos[0].z - hpos[9].z;
        float inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        hvecs[9].x = d.x * inv;
        hvecs[9].y = d.y * inv;
        hvecs[9].z = d.z * inv;
    }
    if (scriptGetGameState(D_004765D8) != 0) {
        for (i = 0; i < 10; i++) {
            changeHairStyle(i, 0);
            changeHairColor(i, 0);
            changeBeard(i, 0);
            changeSkin(i, 0);
        }
    } else {
        for (i = 0; i < 10; i++)
            objectRemoveFromGrid(targetObjs[i]);
        for (i = 0; i < nmPlayers; i++) {
            char b1[0x100], b2[0x100], b3[0x100], nm[0x20];
            char *src;
            void *o = objectFindObject((sprintf(nm, D_004765E8, i + 1), nm));
            int cls = playerSelectInfo[i * 0x29 + 0x20];
            char *tname = *(char **)((char *)targets + cls * 0x27C);
            void *n;
            sprintf(b1, D_004765F8, tname);
            sprintf(b2, D_00476608, tname, playerSelectInfo[i * 0x29 + 0x23] + 1);
            sprintf(b3, D_004761F8, tname);
            sprintf(nameTags[i], D_00485FD0, tname);
            sprintf(pnums[i], D_00485FD8, i);
            dummyList[i].name = nameTags[i];
            dummyList[i].num = pnums[i];
            dummyList[i].zero = 0;
            n = blockAlloc(0x478);
            if (n != 0) {
                V3 p = *(V3 *)((char *)o + 0x10);
                npcCtor(n, p, *(short *)((char *)o + 0x38), npcLumpName, b1, b2, 0, 60.0f, &dummyList[i]);
            }
            *(long long *)((char *)n + 0xA0) |= 0x10000000;
            objectAddToRunList(n);
        }
    }
    if (strcmp(levelName + 0x51, D_00485FE0) == 0) {
        hermiteTime = 0;
        headerAlpha = hermiteTime;
        playerSelectInfo[playerSelectStartPlayer * 0x29 + 0x20] = 0;
        hermDeltaScale = 1.0f;
        needEnforce = playerSelectEnforce;
        curPlayer = playerSelectStartPlayer;
        flareDelta_00486D44 = hermiteTime;
        bodyAlpha = hermiteTime;
        requestToExit = 0;
        startExitFade = 0;
        playerSelectSuccessful = 0;
        initPreSelect(playerSelectEnforce);
        initNamePad();
        initLightInfo();
        engineDisable30fps = 1;
    }
}
#endif
