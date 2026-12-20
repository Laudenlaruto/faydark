// PoisonRain::PoisonRain (unit main/SkillPoisonRain), on its own.
#include "poisonrain.h"

void *blockAlloc(int size);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

#ifdef NONMATCHING
// NONMATCHING: first draft, 94/176 aligned, size 0x258 vs 0x2c0: retail passes two more floats (0.65, value+0.675) to LightEffect than its declaration takes.
// A poison cloud that spreads over a radius for a while, with a green light and an optional sound.
PoisonRain::PoisonRain(int r, GameObject *owner, Point3 at, Skill *sk, AnimationHeader *anim) : GameObject(at, 0, 0)
{
    flags |= 0x421B;
    rank = r;
    skill = (PoisonRainSkill *)sk;
    f64.first = 0;
    listOnewayLink(&f64, (ListHead *)owner, owner);
    radius = (float)(skill->getValue(1, rank, &f64) * 12);
    if ((owner->flags & 0x60) != 0x20)
        start = 0;
    else
        start = 40;
    stop = start + skill->getValue(2, rank, &f64) * 0x3C;
    void *mem = blockAlloc(0xBC);
    if (mem) {
        Point3 p;
        p.x = at.x + 0.0f;
        p.y = at.y;
        p.z = at.z + 12.0f;
        new (mem) LightEffect(p, 0, 1, 0, 255.0f, 0, 100.0f, 0, 255.0f, 0, 100.0f, radius, radius * 2.0f);
    }
    f58 = skill->getValue(0, rank, &f64);
    sound = -1;
    if (anim)
        sound = soundPlaySequence(anim, this, 1.0f);
    objectAddToRunList(this);
}
#endif
