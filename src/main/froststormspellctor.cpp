// FrostStormSpell's constructor (main/FrostStorm), on its own.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "lightset.h"
#include "list.h"
#include "vec.h"

void *blockAlloc(int size);
void objectAddToRunList(GameObject *o);

// (the same as in gutchunk.cpp; the constructors here have it inline)
inline LightEffect::LightEffect(Point3 pos, float r, float g, float b, float a, float r2, float g2, float b2, float a2, float radius,
                                float radius2, float sortKey, float seconds, GameObject *owner, int flag)
    : GameObject(pos, 0, 0),
      light(pos, (int)r, (int)g, (int)b, (int)a, radius, sortKey)
{
    flags |= 3;
    if (owner)
        listOnewayLink(&f88, (ListHead *)owner, owner);
    f8C = r;
    f90 = g;
    f94 = b;
    f98 = a;
    fAC = radius;
    int frames = 1;
    int wanted = (int)(seconds * 60.0f);
    if (wanted > 0)
        frames = wanted;
    fB4 = frameNm + frames;
    float inv = 1.0f / frames;
    f9C = (r2 - r) * inv;
    fA0 = (g2 - g) * inv;
    fA4 = (b2 - b) * inv;
    fA8 = (a2 - a) * inv;
    fB0 = (radius2 - radius) * inv;
    objectAddToRunList(this);
    fB8 = flag;
}

#ifdef NONMATCHING
// By the EE's own instructions, like minF in spellharmtouchrun.cpp.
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

// 246 of 255 instructions in place, same size and frame, with min.s and max.s through the helpers above (constant first, as retail has them). In the
// inlined LightEffect constructor retail keeps 128 and 255 in registers across the call and loads 0.65 after it; ours keeps 128 and 0.65.
// The cloud of cold. A player's begins later than a monster's, with a blue light that flares up and sinks.
FrostStormSpell::FrostStormSpell(Point3 pos, int delay, float scale, int damage, GameObject *owner, Point3 dir)
    : GameObject(pos, 0, 0),
      light(pos, 0, 128, 255, 150, maxF(79.0f, minF(300.0f, scale * 1.715958f)), 0.7f)
{
    flags |= 1;
    f54 = scale;
    if ((owner->flags & 0x60) == 0x20) {
        f50 = (int)(frameNm + 40.499996f);
        f4C = f50 + delay;
        new (blockAlloc(sizeof(LightEffect))) LightEffect(pos + Point3(0.0f, 0.0f, 12.0f), 0.0f, 128.0f, 255.0f, 100.0f, 0.0f, 128.0f, 255.0f, 100.0f,
                                                          f54 + f54, 0.0f, 0.65f, 1.3333334f, 0, 1);
    } else {
        f50 = 0;
        f4C = frameNm + delay;
    }
    radius = 0.0f;
    f58 = 1.0f;
    f5C = damage;
    f60 = dir * 0.016666666f;
    listOnewayLink(&f6C, (ListHead *)owner, owner);
    objectAddToRunList(this);
}
#endif
