// RainOfFireSpell's constructor (main/RainOfFire), on its own.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "lightset.h"
#include "list.h"
#include "vec.h"

void *blockAlloc(int size);
void objectAddToRunList(GameObject *o);

class RainOfFireSpell : public GameObject {
public:
    int f4C;                    // 0x4C: the frame it begins to go out
    int f50;                    // 0x50: the frame it begins
    float f54;                  // 0x54: its radius
    float f58;                  // 0x58: what the radius is multiplied by every frame
    int f5C;                    // 0x5C: damage
    Point3 f60;                 // 0x60: its way in a frame
    ListHead f6C;               // 0x6C: who cast it
    Light light;                // 0x70
    int sound;                  // 0xAC
    RainOfFireSpell(Point3 pos, int delay, float scale, int damage, GameObject *owner, Point3 dir, AnimationHeader *snd);
    GameObject *clone();
    void msg_run();
};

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

// NONMATCHING: uctions, same size, with min.s and max.s through the helpers above. In the inlined LightEffect constructor the
// constants 255, 128, 100 and 0.65 are loaded in another order.
// The cloud darkens what is below it. A player's begins later than a monster's, with a light that flares up and sinks.
RainOfFireSpell::RainOfFireSpell(Point3 pos, int delay, float scale, int damage, GameObject *owner, Point3 dir, AnimationHeader *snd)
    : GameObject(pos, 0, 0),
      light(pos, -0x60, -0x60, -0x60, 0, maxF(79.0f, minF(300.0f, scale * 1.715958f)), 0.0f)
{
    flags |= 3;
    f54 = scale;
    if ((owner->flags & 0x60) == 0x20) {
        f50 = (int)(frameNm + 40.499996f);
        f4C = f50 + delay;
        new (blockAlloc(sizeof(LightEffect))) LightEffect(pos + Point3(0.0f, 0.0f, 12.0f), 255.0f, 128.0f, 0.0f, 100.0f, 255.0f, 128.0f, 0.0f, 100.0f, f54 + f54, 0.0f, 0.65f,
                                                          1.3333334f, 0, 1);
    } else {
        f50 = 0;
        f4C = frameNm + delay;
    }
    radius = 0.0f;
    f58 = 1.0f;
    f5C = damage;
    f60 = dir * 0.016666666f;
    sound = -1;
    if (snd)
        sound = soundPlaySequence(snd, this, 1.0f);
    listOnewayLink(&f6C, (ListHead *)owner, owner);
    objectAddToRunList(this);
}
#endif
