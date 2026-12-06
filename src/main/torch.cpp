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

struct _texture;
extern _texture *haloTexture5;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend, int mode);

extern _texture *haloTexture4;
float ef1Noise(int seed);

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
