// RainOfFireSpell::msg_run (main/RainOfFire), on its own.
#include "gameobject.h"
#include "creature.h"
#include "attribute.h"
#include "insphere.h"
#include "light.h"
#include "list.h"
#include "particle.h"
#include "vec.h"

void soundStopSound(int id);
extern ParticleDef rainoffireCloud, rainoffireDrops;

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
    GameObject *clone();
    void msg_run();
};

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

#ifdef NONMATCHING
// The smaller of two, by the EE's own instruction like in spellharmtouchrun.cpp.
static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// The cloud moves on. While it is there fire falls from it, and once a second it hurts the enemies of its caster within its radius. In the end
// it shrinks away.
void RainOfFireSpell::msg_run()
{
    int i;
    if (frameNm > f50) {
        pos += f60;
        Point3 p = pos;
        f54 *= f58;
        *(Point3 *)&light.x = p;
        lightUpdatePosition(&light);
        lightSetRadius(&light, light.radius * f58);
        if (f58 == 1.0f) {
            for (i = 0; i < 5; i++) {
                Point3 at, v;
                int a = eRand();
                float far = randf(this) * minF(65.0f, f54 * 1.179976f);
                v = randomPoint(this) * 10.0f;
                at.x = pos.x + icos(a) * far;
                at.y = pos.y + isin(a) * far;
                at.z = pos.z + 113.0f;
                P_AddParticle(&rainoffireCloud, &at, &v, 0.0f);
            }
            for (i = 0; i < 5; i++) {
                short a = eRand();
                float far = randf(this);
                Point3 at(icos(a) * (far * f54), isin(a) * (far * f54), 0.0f);
                at.z = 89.0f - randf(this) * 20.0f;
                Point3 v(0.0f, 0.0f, 0.0f);
                at.x += p.x;
                at.y += p.y;
                at.z += p.z;
                P_AddParticle(&rainoffireDrops, &at, &v, 0.0f);
            }
        }
        if (frameNm % 60 == 0) {
            GameObject *found[64];
            Point3 lo(pos.x - f54, pos.y - f54, pos.z - f54);
            Point3 hi(pos.x + f54, pos.y + f54, pos.z + f54);
            objectFindInBox(lo, hi, found, 64);
            Creature *caster = 0;
            if (f6C.first)
                caster = (Creature *)f6C.first->object;
            for (i = 0; found[i]; i++) {
                if (caster->isEnemy(found[i])) {
                    item::description d;
                    setAttribute(&d, 0x15, f5C, f5C, 0);
                    gameAttackResolver(found[i], f6C.first ? (GameObject *)f6C.first->object : 0, f5C, f5C, 100000, 0, 0, 0xC000, &d, false);
                }
            }
        }
        if (frameNm > f4C) {
            soundStopSound(sound);
            sound = -1;
            f58 = 0.95f;
            if (f54 < 12.0f)
                delete this;
        }
    }
}
#endif
