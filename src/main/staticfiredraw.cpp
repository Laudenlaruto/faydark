// StaticFire::msg_draw (main/StaticFire), on its own.
#define STATICFIRE_DRAW         // its declaration in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "vec.h"

extern "C" char *strstr(const char *a, const char *b);
int gamePositionVisible(Point3 *at, float range);
extern char levelName[];        // (the short name of the level at 0x51)
extern _texture *haloTexture2, *haloTexture7, *haloTexture8;
extern char D_00486138[];       // "kel"

// One puff of its smoke; the numbers are sixteenths of a unit from the fire.
struct Smokelet {
    short x, y;
    short age;                  // its height, and with that how old it is
    short f06, f08;
};

#ifdef NONMATCHING
// By the EE's own instructions, like minF in spellharmtouchrun.cpp: retail has the constant first.
static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// 273 of 293 instructions in place, with min.s and max.s through the helpers above. Retail does not keep 70 and 102 in registers across the loop
// (ours does: two more saved registers, 0xE0 instead of 0xD0 bytes of stack) and loads 0.996985 earlier.
// The glow of the fire, and its smoke: from its colour at the bottom to that of the fire's light, in the frost of Kelethin paler near the ground.
void StaticFire::msg_draw()
{
    int i = f7A;
    bool kelethin = strstr(levelName + 0x51, D_00486138) != 0;
    if (gamePositionVisible(&pos, 941.0f) && f6E && f7C && !f6D)
        P_FaceSprite(pos + Point3(0.0f, 0.0f, 12.0f), 26.0f, (f60 * 59.0f + 12000.0f) * f64, 185, 104, 81, 110, haloTexture2, 0, 6);
    while (i != f78) {
        Smokelet *s = &((Smokelet *)f4A4)[i];
        Point3 at(pos.x + s->x * 0.0625f, pos.y + s->y * 0.0625f, pos.z + s->age * 0.0625f);
        if (gamePositionVisible(&at, 941.0f)) {
            float old = s->age * f5C;
            if (old > 1.0f)
                old = 1.0f;
            float fade = old;
            if (f6F) {
                old = fade + fade;
                if (old > 1.0f)
                    old = 1.0f;
            }
            float r, g, b;
            if (f7C && f6E) {
                float r0 = old * -46.0f;
                float g0 = old * -43.0f;
                float b0 = old * -42.0f;
                float part = 1.0f - minF(1.0f, s->age * 0.0625f / (f60 * f64));
                r0 += (188.0f - (r0 + 56.0f)) * part;
                g0 += (83.0f - (g0 + 56.0f)) * part;
                b0 += (69.0f - (b0 + 56.0f)) * part;
                r = r0 + 56.0f;
                g = g0 + 56.0f;
                b = b0 + 56.0f;
            } else {
                r = (old * -46.0f + 56.0f) * 0.5f;
                g = (old * -43.0f + 56.0f) * 0.5f;
                b = (old * -42.0f + 56.0f) * 0.5f;
            }
            bool dim = false;
            if (kelethin) {
                float part = maxF(0.0f, minF(1.0f, (at.z - -480.0f) * 0.0020876825f));
                r = (r - 70.0f) * part + 70.0f;
                g = (g - 102.0f) * part + 102.0f;
                b = (b - 107.0f) * part + 107.0f;
                if (part < 0.99698496f)
                    dim = true;
            }
            int turn = ((int)this + frameNm) * 179 % 65536;
            if (i & 1)
                turn = -turn;
            P_FaceSprite(at, 5.0f, (f68 - 4800.0f) * old + 4800.0f, (int)r, (int)g, (int)b, (int)(fade * -171.0f + 171.0f),
                         dim ? haloTexture8 : haloTexture7, turn, 1);
        }
        i++;
        if (i == f76)
            i = 0;
    }
}
#endif
