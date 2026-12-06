// Unit main/Torch.
#include "gameobject.h"

// Reads whether it is lit (f8A) and sets the flag that goes with it: 0x200 when lit, 1 when not.
int Torch::msg_load(char *buf)
{
    char *start = buf;
    buf += 4;
    int v = *(int *)(buf - 4);
    f8A = v;
    flags &= ~0x201;
    if ((v << 24) != 0)
        flags |= 0x200;
    else
        flags |= 1;
    return buf - start;
}

void objectAddToRunList(GameObject *o);

Candle2::Candle2(Point3 pos) : GameObject(pos, 0, 0)
{
    c28 = -16;
    flags |= 1;
    f4C = 0;
    f4D = 0;
    objectAddToRunList(this);
}

void lightAdd(Light *l);

// Matches (78/78) once `Lamp(Point3 pos);` is declared in Lamp, but the declaration changes Player::castNewStyle (header
// fragility, like Lantern::msg_run below): enable it together with moving castNewStyle out of reach of the headers.
#if 0
Lamp::Lamp(Point3 pos) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 1.736110971e-05f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 1.736110971e-05f;
    l->worldDirW = 1.0f;
    l->colR = 200;
    l->colG = 150;
    l->colB = 50;
    l->worldCol[0] = 200;
    l->worldCol[1] = 150;
    l->worldCol[2] = 50;
    l->f10 = 0;
    l->worldCol[3] = 0;
    l->mode = 0;
    lightAdd(l);
    light.castsFloorLight = 1;
    flags |= 1;
    c28 = -16;
    light.worldCol[0] = 0x33;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f88 = 0;
    f89 = 0;
    light.worldCol[3] = 0;
    objectAddToRunList(this);
}
#endif

struct _texture;
extern _texture *haloTexture5;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);

extern _texture *haloTexture4;
float ef1Noise(int seed);

extern char levelName[];
extern char D_004857D8[];
char *strstr(const char *s, const char *sub);
void objectRemoveFromRunList(GameObject *o);

// Matches (53/53) once `void msg_run();` is declared in Lantern and f95 is a plain `char`, but that declaration changes
// Player::castNewStyle (header fragility, cause 2 of docs/matching-notes.md: 24 bytes differ, any position in the class).
// Enable it together with moving castNewStyle out of reach of the headers.
#if 0
// Flickers the radius of its light; in the levels the string names, the light is not used for world lighting. Leaves the
// run list once its counter passes 30.
void Lantern::msg_run()
{
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    float r = (float)((int)(n * 22.0f) + 0xA0);
    Light *l = &light;
    l->radius = r;
    l->worldRadius = r;
    float inv = 1.0f / (r * r);
    l->intensity = inv;
    l->worldDirZ = inv;
    if (strstr(levelName + 0x51, D_004857D8))
        light.worldRadius = 0;
    if (f95 > 30) {
        objectRemoveFromRunList(this);
        f94 = 0;
    }
    f95++;
}
#endif

// An orange halo that flickers; the first time it is drawn the lantern also goes on the run list.
void Lantern::msg_draw()
{
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    P_FaceSprite(f88, 10.0f, (float)(((int)(n * 22.0f) << 5) + 0x65E4), 0xFA, 0x96, 0, 0x28, haloTexture4, 0, 2);
    f95 = 0;
    if (!f94) {
        objectAddToRunList(this);
        f94 = 1;
    }
}

// A halo sprite; the first time it is drawn the lamp also goes on the run list.
void Lamp::msg_draw()
{
    P_FaceSprite(pos, 13.0f, 7963.0f, 0x80, 0x64, 0x5A, 0x73, haloTexture5, 0, 2);
    f89 = 0;
    if (!f88) {
        objectAddToRunList(this);
        f88 = 1;
    }
}
