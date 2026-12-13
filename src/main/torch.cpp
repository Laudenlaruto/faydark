// Unit main/Torch.
#include "gameobject.h"
#include "creature.h"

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

Lamp::Lamp(Point3 pos) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->radius = 240.0f;
    l->intensity = 1.736111e-05f;
    l->worldRadius = 240.0f;
    l->worldDirZ = 1.736111e-05f;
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

#ifdef NONMATCHING
// Draft (76/83 aligned: retail loads the sdata constant after the 240.0 immediate; the literal version is 83/83 but
// shifts the data layout, as the constant is a separate sdata entry in retail).
extern const float D_00481980;

Candle::Candle(Point3 pos, int kind) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->worldRadius = 240.0f;
    l->worldDirZ = D_00481980;
    l->worldDirW = 1.0f;
    l->radius = 240.0f;
    l->intensity = D_00481980;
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
    f90 = kind;
    light.worldCol[0] = 0x33;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f88 = 0;
    f8C = 0;
    f8D = 0;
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

extern _texture *haloTexture2;

#ifdef NONMATCHING
extern const float D_0048198C;

// Draft: guarded until checked against the layout.
Lantern::Lantern(Point3 pos) : GameObject(pos, 0, 0)
{
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 p = pos;
    *(Point3 *)&light.x = p;
    l->worldRadius = 240.0f;
    l->worldDirZ = D_0048198C;
    l->worldDirW = 1.0f;
    l->radius = 240.0f;
    l->intensity = D_0048198C;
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
    flags |= 0x10001;
    f88 = pos;
    light.worldCol[0] = 0x33;
    c28 = -16;
    light.worldCol[1] = 0x27;
    light.worldCol[2] = 0x12;
    f94 = 0;
    f95 = 0;
    light.worldCol[3] = 0;
    objectAddToRunList(this);
}
#endif

#ifdef NONMATCHING
// Identical under match.py, guarded: building it shifts the data layout (float literals).
// A flickering halo (two looks depending on the state in f8A); the first time it is drawn the torch also goes on the
// run list.
void Torch::msg_draw()
{
    Point3 p;
    p.x = pos.x;
    p.y = pos.y;
    p.z = pos.z - 6.0f;
    float n = ef1Noise((int)this * 0x19660D + frameNm * 16 + 0x7EFE41);
    int v = (int)(n * 22.0f);
    if ((unsigned)(f8A - 3) < 2)
        p.z += 12.0f;
    f89 = 0;
    if (!f88) {
        objectAddToRunList(this);
        f88 = 1;
    }
    if ((unsigned)(f8A - 2) < 2)
        P_FaceSprite(pos, 26.0f, (float)((v << 6) + 0x4E20), 0x7C, 0x51, 0x3E, 0x7D, haloTexture2, 0, 0);
    else
        P_FaceSprite(p, 25.0f, (float)((v << 6) + 0x36AC), 0xFA, 0x96, 0, 0x28, haloTexture2, 0, 2);
}
#endif

#ifdef NONMATCHING
// Draft (54/79 aligned: retail hoists the attribute constants out of the loop).
// A creature touching the burning torch (f8A not 2 or 3) is burned every 12th frame.
void Torch::msg_collision(GameObject *other)
{
    if ((other->flags & 0x40) && (signed char)f8A != 2 && (signed char)f8A != 3) {
        if (frameNm % 12 == 0) {
            item::description d;
            int n = 0;
            item::attribute *a = d.attributes;
            do {
                if (a->type == -1 || (n++, a->type == 0x15)) {
                    a->type = 0x15;
                    a->v2 = 0;
                    a->v1 = 1;
                    a->value = 1;
                    break;
                }
                a++;
            } while (n < 4);
            gameAttackResolver(other, this, 0.0f, 0.0f, 10000000, 0, 0, 0x100C040, &d, false);
        }
    }
}
#endif
