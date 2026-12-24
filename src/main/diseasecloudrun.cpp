// DiseaseCloud::msg_run (unit main/DiseaseCloud).
#include "gameobject.h"
#include "attribute.h"

// The three particle definitions live elsewhere.
struct ParticleDef;
extern ParticleDef diseasecorpseParticle1;
extern ParticleDef diseasecorpseParticle2;
extern ParticleDef diseasecorpseParticle3;
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float t);
extern int frameNm;
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);

class DiseaseCloud : public GameObject {
public:
    ListHead f4C;               // 0x4C: the one who released it
    int amount;                 // 0x50 (not read here)
    int endFrame;               // 0x54
    int f58;                    // 0x58: the size it grows to, and ten times the puffs of each kind
    float f5C;                  // 0x5C: the radius, growing to f58
    int f60;                    // 0x60: the strength of the disease
    void msg_run();
};

static inline void randomUnit(GameObject *o, Point3 &v)
{
    do {
        v.x = 2.0f * ((float)(int)o->eRand() * 0.0000152587890625f) - 1.0f;
        v.y = 2.0f * ((float)(int)o->eRand() * 0.0000152587890625f) - 1.0f;
        v.z = 2.0f * ((float)(int)o->eRand() * 0.0000152587890625f) - 1.0f;
    } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
}

static inline void scale3(Point3 &v, float s)
{
    v.x *= s;
    v.y *= s;
    v.z *= s;
}

static inline void add3(Point3 &v, const Point3 &o)
{
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
}

// Each frame the cloud grows and gives off three kinds of puffs; every 30 frames it infects those in
// reach other than its owner (players spare players).
// Near miss: 550/556, same size. The loop condition and the body's first load of
// *p share one register here (a0); retail tests in v0 and reloads.
#ifdef NONMATCHING
void DiseaseCloud::msg_run()
{
    if (frameNm < endFrame) {
        Point3 vel;
        Point3 at;
        if (f5C < (float)f58)
            f5C += 0.5f;
        for (int i = 0; i < f58 / 10; i++) {
            randomUnit(this, at);
            scale3(at, f5C);
            add3(at, pos);
            randomUnit(this, vel);
            scale3(vel, 6.0f);
            P_AddParticle(&diseasecorpseParticle1, &at, &vel, 0.0f);
        }
        for (int j = 0; j < f58 / 10; j++) {
            randomUnit(this, at);
            scale3(at, f5C);
            add3(at, pos);
            randomUnit(this, vel);
            scale3(vel, 6.0f);
            P_AddParticle(&diseasecorpseParticle2, &at, &vel, 0.0f);
        }
        for (int k = 0; k < f58 / 10; k++) {
            randomUnit(this, at);
            scale3(at, f5C);
            add3(at, pos);
            randomUnit(this, vel);
            scale3(vel, 12.0f);
            P_AddParticle(&diseasecorpseParticle3, &at, &vel, 0.0f);
        }
        if (frameNm % 30 == 0) {
            GameObject *list[64];
            float r = (int)f5C;
            Point3 lo, hi;
            Point3 *plo = &lo, *phi = &hi;
            float x = pos.x, y = pos.y, z = pos.z;
            float lx = x - r;
            float ly = y - r;
            float lz = z - r;
            float hx = x + r;
            float hy = y + r;
            float hz = z + r;
            plo->x = lx;
            plo->y = ly;
            plo->z = lz;
            phi->x = hx;
            phi->y = hy;
            phi->z = hz;
            GameObject **p = list;
            objectFindInBox(lo, hi, p, 64);
            for (GameObject *e; (e = *p) != 0; p++) {
                if (f4C.first) {
                    GameObject *owner = (GameObject *)f4C.first->object;
                    if (owner != e && !((owner->flags & 0x40) && (e->flags & 0x40))) {
                        item::description desc;
                        setAttribute(&desc, 0x26, f60, f60, 0);
                        gameAttackResolver(e, 0, 0.0f, 0.0f, 100000, 0, 0, 0x1000040, &desc, false);
                    }
                }
            }
        }
    } else {
        delete this;
    }
}
#endif
