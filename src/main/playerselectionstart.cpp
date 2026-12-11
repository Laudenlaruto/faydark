// main/playerSelectionStart: the character selection screen (the rest of the unit is in stubs2.cpp and friends).
#include "gameobject.h"
#include "net.h"

extern int needEnforce;
extern int nmPlayers;
extern signed char playerSelectInfo[];   // 0x29 bytes per player: name[0x20], class, a, b, d, c, e[4]
void playerInit(int index, int cls, char *name, signed char a, signed char b, signed char c, signed char d, char *e);

extern int selectMode;
extern int curPlayer;
extern int src;
extern int dst;
extern float delta;
extern const char D_00485F58[];     // "name"
extern "C" int strcmp(const char *, const char *);

struct SelectTarget {
    char *name;
    char pad[0x18];
    long long *hair[8];     // chunk masks of the hair styles
    long long *beard[8];
    long long *body[4];
    _texture *hairTex[8][8];    // per hair style and colour
    _texture *beardTex[8][8];
    _texture *bodyTex[4];
};
extern SelectTarget targets[];

// Whether the NPC is shown in the character selection: it also sets or clears the NPC's 0x200000 flag.
int playerSelectionNPCVisible(NPC *npc)
{
    if ((unsigned)(selectMode - 7) < 2)
        return 1;
    int i = 0;
    char *name = npc->findTagString((char *)D_00485F58, 0);
    while (i < 10 && strcmp(targets[i].name, name) != 0)
        i++;
    npc->flags64 &= ~0x200000LL;
    if (i == 8 && playerSelectInfo[curPlayer * 0x29 + 0x20] < 8)
        npc->flags64 |= 0x200000;
    if (delta != 0.0f && src == 7 && dst == 8 && i == 9)
        npc->flags64 |= 0x200000;
    if (i == 10)
        return 1;
    return (unsigned)(i - playerSelectInfo[curPlayer * 0x29 + 0x20] + 1) < 3;
}

extern int playerSelRunning;
extern int engineDisable30fps;
extern int gameBailFromGameLoop;
extern signed char playerSelectSuccessful;
extern char playerSelectPrevName[];
extern char playerSelectNextName[];
extern const char D_004765D8[];     // "needPlayers"
extern const char D_00485FE8[];
extern "C" char *strcpy(char *, const char *);
void playerSelectionTask();
void engineRemoveTask(void (*task)(void));
void lightPopSceneLights();
void engineSetDisplayDisable(int v);
int engineSyncVBlank();
void scriptSetGameState(char *name, int value);
extern char levelName[];

// Leaves the selection screen: back to the previous level when cancelled (cancelled != 0), else on to the next one.
void allDone(int cancelled)
{
    gameCam->Pop();
    gameCam->SetMode(1);
    playerSelRunning = 0;
    engineDisable30fps = 0;
    engineRemoveTask(playerSelectionTask);
    lightPopSceneLights();
    engineSetDisplayDisable(10);
    engineSyncVBlank();
    if (cancelled) {
        needEnforce = 0;
        if (strcmp(playerSelectPrevName, D_00485FE8) != 0) {
            levelName[0x50] = -1;
            strcpy(levelName, playerSelectPrevName);
        } else {
            gameBailFromGameLoop = 1;
        }
    } else {
        scriptSetGameState((char *)D_004765D8, 0);
        playerSelectSuccessful = 1;
        if (strcmp(playerSelectNextName, D_00485FE8) == 0) {
            gameBailFromGameLoop = 1;
        } else {
            levelName[0x50] = -1;
            strcpy(levelName, playerSelectNextName);
        }
    }
}

extern Point3 hvecs[];
extern Point3 hpos[];
extern Point3 v1, v2, p1, p2;
extern short pitch1, pitch2;

#ifdef NONMATCHING
// 34/80 aligned, same size: the four Point3 copies and the scalings are retail's; registers (retail loads hvecs into a3, hpos
// into t1) and the order of the final stores differ. Moving the pitch/src/dst stores first gained 6 instructions.
// Sets up the camera path between the two slots: the position and the direction of each, scaled.
void initPosition(int from, int to)
{
    v1 = hvecs[from];
    v2 = hvecs[to];
    p1 = hpos[from];
    p2 = hpos[to];
    pitch2 = 0x714;
    src = from;
    dst = to;
    pitch1 = 0x714;
    v1.x *= 15.0f;
    v1.y *= 15.0f;
    v1.z *= 15.0f;
    v2.x *= 15.0f;
    v2.y *= 15.0f;
    v2.z *= 15.0f;
    p1.z += 61.0f;
    p2.z += 61.0f;
}
#endif

#ifdef NONMATCHING
// 20/67 aligned, 0xc0 vs retail 0x10c: retail keeps the byte offsets of playerSelectInfo (i*41 + 0x20/0x21/0x25) in separate
// registers (s0, s1, s3, s4), builds the -1 with `xor` + `movz` and saves s0-s6; struct and flat-char forms both give the lean loop.
// Re-applies the selection to every player once, after the lobby changed it.
void playerSelectionEnforce()
{
    if (needEnforce) {
        for (int i = 0; i < nmPlayers; i++) {
            signed char *s = playerSelectInfo + i * 0x29;
            signed char *t = (signed char *)targets + s[0x20] * 0x27C + 0x10;
            playerInit(i, t[0], (char *)s, t[9] != t[2] ? s[0x21] : -1, s[0x22], s[0x24], s[0x23], (char *)s + 0x25);
        }
        needEnforce = 0;
    }
}
#endif

struct Font;
extern Font *mediumFont;
extern int nameGridCount;
extern int nameGridW;
extern int nameGridPos;
extern float nameGridSrcX, nameGridSrcY, nameGridSrcW;
extern float nameGridDstX, nameGridDstY, nameGridDstW;
extern int otherHermiteTime;
extern const char D_00476888[];
extern const char D_004768A0[];
unsigned short *textGetString(char *name);
int fontStringSizeu(Font *font, unsigned short *s, int max);

#ifdef NONMATCHING
// 68/103 aligned, 0x18c vs retail 0x19c: retail computes the divide and the language ternary separately in each wide-button
// branch (div issued before the shared mflo tail) and the else branch's stores are scheduled differently; two-branch,
// ternary and int-temp forms tried.
// Moves the name-pad cursor to grid cell pos (-1/-2 are the two wide buttons, -3 none); snap skips the animation.
void setNewGridPosition(int pos, int snap)
{
    if (pos != nameGridPos) {
        nameGridSrcX = nameGridDstX;
        nameGridSrcY = nameGridDstY;
        nameGridSrcW = nameGridDstW;
        if (pos == -1 || pos == -2) {
            const char *s;
            int x;
            if (pos == -1) {
                s = D_00476888;
                x = (language == 0 ? 0 : 0x1D) + 0xE9;
            } else {
                s = D_004768A0;
                x = (language == 0 ? 0 : 0x1D) + 0xA3;
            }
            nameGridDstX = x;
            nameGridDstY = nameGridCount / nameGridW * 0x14 + 0x7A;
            nameGridDstW = fontStringSizeu(mediumFont, textGetString((char *)s), 1000000) + 10;
        } else {
            nameGridDstW = 20.0f;
            nameGridDstY = pos / nameGridW * 0x14 + 0x7A;
            nameGridDstX = pos % nameGridW * 0x14 + (language == 0 ? 0 : 0x1D) + 0x3D;
        }
        if (nameGridPos == -3 || snap != 0) {
            nameGridSrcX = nameGridDstX;
            nameGridSrcY = nameGridDstY;
            nameGridSrcW = nameGridDstW;
        }
        nameGridPos = pos;
        otherHermiteTime = 0;
    }
}
#endif

extern const char D_00485F60[];     // "player"
extern char hairStyleSetting[];
extern char beardSetting[];

extern char hairColorSetting[];
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

#ifdef NONMATCHING
// 142/209 aligned, 0x2f8 vs retail 0x344: the target layout is right (models at 0x1C/0x3C/0x5C, textures at 0x6C/0x16C/0x26C)
// but retail keeps i*0x9F (hair, beard) and i*0x27C (body parts) in separate registers and puts the colour in s4, not s5;
// struct-member and flat-int indexing both give the leaner form.
// Draws the NPC's hair, beard and body attachments in the style and colours chosen for it.
void playerSelectionNPCDraw(NPC *npc, _modelHeader *model, _drawRecord *rec)
{
    int i = 0;
    char *name = npc->findTagString((char *)D_00485F58, 0);
    while (i < 10 && strcmp(targets[i].name, name) != 0)
        i++;
    int beard, color, hair;
    if (npc->findTagString((char *)D_00485F60, 0)) {
        hair = playerSelectInfo[npc->findTagInt((char *)D_00485F60, 0) * 0x29 + 0x21];
        color = playerSelectInfo[npc->findTagInt((char *)D_00485F60, 0) * 0x29 + 0x22];
        beard = playerSelectInfo[npc->findTagInt((char *)D_00485F60, 0) * 0x29 + 0x24];
    } else {
        hair = hairStyleSetting[i];
        color = hairColorSetting[i];
        beard = beardSetting[i];
    }
    int *w = (int *)targets;
    int k = i * 0x9F;
    if (w[k + 0x1A])
        modelDrawAttachment((_modelHeader *)w[k + 0x1A], (_texture *)w[k + 0x9E], 1, model, rec, -1, -1, 0);
    if (hair != -1 && w[k + 7 + hair])
        modelDrawAttachment((_modelHeader *)w[k + 7 + hair], (_texture *)w[k + 0x1B + hair * 8 + color], 1, model, rec, -1, -1, 0);
    k = i * 0x9F;
    if (beard != -1 && w[k + 15 + beard])
        modelDrawAttachment((_modelHeader *)w[k + 15 + beard], (_texture *)w[k + 0x5B + beard * 8 + color], 1, model, rec, -1, -1, 0);
    if (w[k + 23])
        modelDrawAttachment((_modelHeader *)w[k + 23], (_texture *)w[k + 0x9B], 1, model, rec, -1, -1, 0);
    if (w[k + 25])
        modelDrawAttachment((_modelHeader *)w[k + 25], (_texture *)w[k + 0x9D], 1, model, rec, -1, -1, 0);
    if (w[k + 24])
        modelDrawAttachment((_modelHeader *)w[k + 24], (_texture *)w[k + 0x9C], 1, model, rec, -1, -1, 0);
}
#endif

#ifdef NONMATCHING
// 141/151 aligned, 4 bytes short: retail adds the 0x60 to the target's byte offset (i*0x27C) first and indexes `targets` with
// that sum for the last three chunks, ours addresses them off one element pointer.
// The chunks the NPC's character model needs loaded, as a mask: -1 minus the chunks of its hair, beard and body parts.
long long playerSelectionGetNPCActiveChunks(NPC *npc)
{
    int i = 0;
    long long mask = -1;
    char *name = npc->findTagString((char *)D_00485F58, 0);
    while (i < 10 && strcmp(targets[i].name, name) != 0)
        i++;
    int hair, beard;
    if (npc->findTagString((char *)D_00485F60, 0)) {
        hair = playerSelectInfo[npc->findTagInt((char *)D_00485F60, 0) * 0x29 + 0x21];
        npc->findTagInt((char *)D_00485F60, 0);
        beard = playerSelectInfo[npc->findTagInt((char *)D_00485F60, 0) * 0x29 + 0x24];
    } else {
        hair = hairStyleSetting[i];
        beard = beardSetting[i];
    }
    if (hair != -1 && targets[i].hair[hair])
        mask &= ~*targets[i].hair[hair];
    if (beard != -1 && targets[i].beard[beard])
        mask &= ~*targets[i].beard[beard];
    if (targets[i].body[0])
        mask &= ~*targets[i].body[0];
    long long **p = &targets[i].body[1];
    if (p[1])
        mask &= ~*p[1];
    if (p[0])
        mask &= ~*p[0];
    if (p[2])
        mask &= ~*p[2];
    return mask;
}
#endif

extern char *npcLumpName;
extern const char D_00476608[], D_00476798[], D_004767A8[], D_004767B8[], D_004767C8[];
extern const char D_004767E0[], D_004767F0[], D_00476808[], D_00476818[], D_00476828[], D_00476838[];
extern const char D_00485FF0[], D_00485FF8[];
void *lumpFindResource(char *lump, char *name);
void getVifAndTex(char *a, char *b, _modelHeader **model, _texture **tex);
extern "C" int sprintf(char *buf, const char *fmt, ...);

#ifdef NONMATCHING
// Draft: retail spills `who` and who*4 to the stack and recomputes the target address from them at every step (frame 0xe0).
// Looks up the lump resources (skins, hair and beard models with their colour textures, body parts) of one selectable character.
void getHairAndSkin(int who)
{
    char buf[0x80];
    char *t = (char *)&targets[who];
    SelectTarget *s = &targets[who];
    int n, c, h;
    t[0x18] = 0;
    while (1) {
        sprintf(buf, D_00476608, s->name, t[0x18] + 1);
        if (!lumpFindResource(npcLumpName, buf))
            break;
        t[0x18]++;
    }
    h = 0;
    while (1) {
        n = h + 1;
        sprintf(buf, D_00476798, s->name, n);
        s->hair[h] = (long long *)lumpFindResource(npcLumpName, buf);
        if (!s->hair[h])
            break;
        c = 0;
        while (1) {
            sprintf(buf, D_004767A8, s->name, n, 'a' + c);
            s->hairTex[h][c] = (_texture *)lumpFindResource(npcLumpName, buf);
            if (!s->hairTex[h][c])
                break;
            c++;
        }
        if (!c)
            break;
        t[0x1A] = c;
        h = n;
    }
    t[0x19] = h;
    if (t[0x12])
        t[0x19] = n;
    h = 0;
    while (1) {
        n = h + 1;
        sprintf(buf, D_004767B8, s->name, n);
        s->beard[h] = (long long *)lumpFindResource(npcLumpName, buf);
        if (!s->beard[h])
            break;
        c = 0;
        while (1) {
            sprintf(buf, D_004767C8, s->name, n, 'a' + c);
            s->beardTex[h][c] = (_texture *)lumpFindResource(npcLumpName, buf);
            if (!s->beardTex[h][c])
                break;
            c++;
        }
        h = n;
        if (!c)
            break;
    }
    t[0x1B] = n;
    if (t[0x11] == 4) {
        getVifAndTex(s->name, (char *)D_004767E0, (_modelHeader **)&s->body[0], &s->bodyTex[0]);
        getVifAndTex(s->name, (char *)D_004767F0, (_modelHeader **)&s->body[1], &s->bodyTex[1]);
        getVifAndTex(s->name, (char *)D_00476808, (_modelHeader **)&s->body[2], &s->bodyTex[2]);
    } else {
        getVifAndTex(s->name, (char *)D_00476818, (_modelHeader **)&s->body[0], &s->bodyTex[0]);
        getVifAndTex(s->name, (char *)D_00476828, (_modelHeader **)&s->body[1], &s->bodyTex[1]);
        getVifAndTex(s->name, (char *)D_00476838, (_modelHeader **)&s->body[2], &s->bodyTex[2]);
    }
    sprintf(buf, D_00485FF0, *(char **)(t + 0x14));
    s->body[3] = (long long *)lumpFindResource(npcLumpName, buf);
    sprintf(buf, D_00485FF8, *(char **)(t + 0x14));
    s->bodyTex[3] = (_texture *)lumpFindResource(npcLumpName, buf);
}
#endif
