// NPC::msg_draw (main/NPC), on its own.
#define NPC_DRAW                // its declaration in creature.h
#include "gameobject.h"
#include "creature.h"
#include "math3d.h"
#include "net.h"
#include "monsters.h"
#include "vec.h"

void modelGetCharAttachmentPos(_modelHeader *m, Point3 pos, short heading, AnimationState *a, int which, Point3 *at, Point3 *dir, float speed);
extern "C" int sprintf(char *dst, const char *fmt, ...);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int strcasecmp(const char *a, const char *b);
extern "C" char *strstr(const char *a, const char *b);
int playerSelectionRunning();
int playerSelectionNPCVisible(NPC *n);
long long playerSelectionGetNPCActiveChunks(NPC *n);
void playerSelectionNPCDraw(NPC *n, _modelHeader *m, _drawRecord *record);
int scriptStart(char *name);
void _textureDrawColor(_texture *t, int x, int y, int layer, unsigned int color);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b, int lod);
float ef1Noise(int seed);
extern Point3 worldCameraPos;
extern Matrix44 worldViewMatrix;
extern Camera *gameCam;
extern char cutMode;
extern _texture *haloTexture2;
extern char D_00472070[];       // "exclamation"
extern char D_00472080[];       // "exclamationShort"
extern char D_00472098[];       // "icons.lmp"
extern char D_004720A8[];       // "exclaim.tex"
extern char D_004720B8[];       // "we_king.lmp"
extern char D_004720C8[];       // "superorc.lmp"
extern char D_004720D8[];       // "cleever.vif"
extern char D_004720E8[];       // "cleever.tex"
extern char D_004720F8[];       // "pelyshor.lmp"
extern char D_00472108[];       // "thehorn.vif"
extern char D_00472118[];       // "thehorn.tex"
extern char D_00485830[];       // "low%s"
extern char D_00485838[];       // "firlow"
extern char D_00485840[];       // "select"

static inline bool cameraFollows() { return gameCam->f34 == 1; }

inline float distance(const Point3 &a, const Point3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// Someone to talk to: from far with the simple model, with an exclamation mark over him while he has something to say; the king's eye glows, and two of
// them hold something.
void NPC::msg_draw()
{
    Point3 way = pos - worldCameraPos;
    Point3 front(worldViewMatrix.m[2], worldViewMatrix.m[6], worldViewMatrix.m[10]);
    _modelHeader *body = model;
    _texture *skin = texture;
    if (dot(way, front) > 0.0f)
        return;
    if (playerSelectionRunning() && !playerSelectionNPCVisible(this))
        return;
    float range = 240.0f;
    if (cutMode)
        range = 300.0f;
    if (distance(pos, worldCameraPos) > range) {
        if (f42A < 0) {
            char name[80];
            sprintf(name, D_00485830, modelName);
            body = (_modelHeader *)lumpFindResource(lumpName, name);
            sprintf(name, D_00485830, textureName);
            skin = (_texture *)lumpFindResource(lumpName, name);
            activeChunks = modelGetActiveChunks(body, chunkSet);
        }
        if (gameCam && cameraFollows() && findTagString(D_00472070, 0) && scriptStart(findTagString(D_00472070, 0)) == 1) {
            Point3 over(pos.x, pos.y, pos.z + 72.0f);
            if (findTagString(D_00472080, 0))
                over.z = pos.z + 48.0f;
            Point3 screen;
            float w = matTransform(&screen, &worldViewMatrix, &over);
            screen *= 1.0f / w;
            _texture *mark = (_texture *)lumpFindResource(D_00472098, D_004720A8);
            int y = (int)screen.y + 166;
            int x = (int)(screen.x * 0.5f) + 293;
            _textureDrawColor(mark, x, y, 5, ((int)(isin(frameNm << 10) * 16.0f + 112.0f) << 24) | 0x808080);
        }
    } else {
        activeChunks = modelGetActiveChunks(model, chunkSet);
    }
    if (!cutMode && !strcasecmp(f42C, D_00485838)) {
        char name[80];
        sprintf(name, D_00485830, modelName);
        body = (_modelHeader *)lumpFindResource(lumpName, name);
        sprintf(name, D_00485830, textureName);
        skin = (_texture *)lumpFindResource(lumpName, name);
        activeChunks = modelGetActiveChunks(body, chunkSet);
    }
    if (strstr(lumpName, D_00485840))
        activeChunks = playerSelectionGetNPCActiveChunks(this);
    _drawRecord *record = draw(body, skin, 0);
    if (!strcmp(lumpName, D_004720B8)) {
        int size = (int)(ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41) * 500.0f);
        Point3 at, dir;
        modelGetCharAttachmentPos(body, pos, heading, &animation, 0, &at, &dir, speedScale);
        P_FaceSprite(at, 5.0f, size + 4000, 84, 101, 46, 94, haloTexture2, 0, 2);
    }
    if (strstr(lumpName, D_00485840))
        playerSelectionNPCDraw(this, body, record);
    if (!strcmp(lumpName, D_004720C8)) {
        char name[80];
        sprintf(name, D_004720D8);
        _modelHeader *thing = (_modelHeader *)lumpFindResource(lumpName, name);
        sprintf(name, D_004720E8);
        _texture *look = (_texture *)lumpFindResource(lumpName, name);
        modelDrawAttachment(thing, look, 0, body, record, -1, -1, 0);
    }
    if (!strcmp(lumpName, D_004720F8)) {
        char name[80];
        sprintf(name, D_00472108);
        _modelHeader *thing = (_modelHeader *)lumpFindResource(lumpName, name);
        sprintf(name, D_00472118);
        _texture *look = (_texture *)lumpFindResource(lumpName, name);
        modelDrawAttachment(thing, look, 0, body, record, -1, -1, 0);
    }
}
