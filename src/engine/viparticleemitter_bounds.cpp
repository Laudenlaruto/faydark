// VIParticleEmitter: the space that its particles can reach. The class is partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

#define PI 3.14159265f

static inline float Least(float a, float b) { return a <? b; }

class VIParticleEmitter {
public:
    void RecomputeStaticBBox();

    int unknown0[50];
    float life;                 // 0x0C8
    float lifeSpread;           // 0x0CC
    float speed;                // 0x0D0
    float speedSpread;          // 0x0D4
    int unknownD8[3];
    float width;                // 0x0E4
    float widthSpread;          // 0x0E8
    float height;               // 0x0EC
    float heightSpread;         // 0x0F0
    int unknownF4[139];
    VIVect3 f320;               // 0x320
    VIVect3 f32C;               // 0x32C
    VIVect3 f338;               // 0x338
    VIVect3 f344;               // 0x344
    VIVect3 direction;          // 0x350
    VIVect3 f35C;               // 0x35C
    int f368;                   // 0x368
    int f36C;                   // 0x36C
    int f370;                   // 0x370
    int f374;                   // 0x374
    int f378;                   // 0x378
    int unknown37C[6];
    VIBBox bounds;              // 0x394
};

static inline void Raise(VIVect3 &v, float by) { v.x += by; v.y += by; v.z += by; }
static inline void Lower(VIVect3 &v, float by) { v.x -= by; v.y -= by; v.z -= by; }

void VIParticleEmitter::RecomputeStaticBBox()
{
    bounds.min.Set(0.0f, 0.0f, 0.0f);
    bounds.max.Set(0.0f, 0.0f, 0.0f);
    float longest = life + __builtin_fabsf(lifeSpread);
    float fastest = speed + __builtin_fabsf(speedSpread);
    float size = (height + __builtin_fabsf(heightSpread) >? width + __builtin_fabsf(widthSpread)) * 0.5f;
    VIMatrix44 rotation;
    VIVect3 from;
    VIVect3 way;
    VIVect3 oldFrom;
    VIVect3 oldWay;
    float range = longest * fastest;
    float signs[4] = { -1.0f, -0.33f, 0.33f, 1.0f };
    for (int i = 0; i < 12; i++) {
        way = direction;
        way *= range;
        from.x = 0.0f;
        from.y = 0.0f;
        from.z = 0.0f;
        if (f378) {
            oldWay = way;
            switch (i % 3) {
            case 0:
                rotation.RotateHPR(VIVect3(Least(PI, f35C.x) * signs[i & 3], 0.0f, 0.0f));
                break;
            case 1:
                rotation.RotateHPR(VIVect3(0.0f, Least(PI, f35C.y) * signs[i & 3], 0.0f));
                break;
            case 2:
                rotation.RotateHPR(VIVect3(0.0f, 0.0f, Least(PI, f35C.z) * signs[i & 3]));
                break;
            }
            rotation.Mul(oldWay, way);
        }
        if (f374 | f370) {
            oldFrom = from;
            oldFrom += f338;
            oldWay = way;
            switch ((i + 4) % 3) {
            case 0:
                rotation.RotateHPR(VIVect3(Least(PI, f344.x) * signs[i & 3], 0.0f, 0.0f));
                break;
            case 1:
                rotation.RotateHPR(VIVect3(0.0f, Least(PI, f344.y) * signs[i & 3], 0.0f));
                break;
            case 2:
                rotation.RotateHPR(VIVect3(0.0f, 0.0f, Least(PI, f344.z) * signs[i & 3]));
                break;
            }
            rotation.Mul(oldFrom, from);
            rotation.Mul(oldWay, way);
        }
        if (f36C | f368) {
            oldFrom = from;
            oldFrom += f320;
            oldWay = way;
            switch ((i + 8) % 3) {
            case 0:
                rotation.RotateHPR(VIVect3(Least(PI, f32C.x) * signs[i & 3], 0.0f, 0.0f));
                break;
            case 1:
                rotation.RotateHPR(VIVect3(0.0f, Least(PI, f32C.y) * signs[i & 3], 0.0f));
                break;
            case 2:
                rotation.RotateHPR(VIVect3(0.0f, 0.0f, Least(PI, f32C.z) * signs[i & 3]));
                break;
            }
            rotation.Mul(oldFrom, from);
            rotation.Mul(oldWay, way);
        }
        VIVect3 end = from + way;
        bounds.min.x = bounds.min.x <? end.x;
        bounds.min.y = bounds.min.y <? end.y;
        bounds.min.z = bounds.min.z <? end.z;
        bounds.max.x = end.x >? bounds.max.x;
        bounds.max.y = end.y >? bounds.max.y;
        bounds.max.z = end.z >? bounds.max.z;
        bounds.min.x = bounds.min.x <? from.x;
        bounds.min.y = bounds.min.y <? from.y;
        bounds.min.z = bounds.min.z <? from.z;
        bounds.max.x = from.x >? bounds.max.x;
        bounds.max.y = from.y >? bounds.max.y;
        bounds.max.z = from.z >? bounds.max.z;
    }
    Lower(bounds.min, size);
    Raise(bounds.max, size);
}
