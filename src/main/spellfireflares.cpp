// SpellFireFlares (unit main/SkillFireFlares), on its own: Spell's inlined base constructor and the Skill virtuals are not
// declared in the shared headers in a form that fits (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
void soundStopSound(int id);
extern unsigned int syncRandState;

struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short f10;                  // 0x10
    unsigned short worldCol[4]; // 0x12
    char pad1A[0x1C - 0x1A];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    Point3 pos;                 // 0x30
    ~Light();
    Light() {}
};
void lightDeactivate(Light *l);

struct GameObjectHead {
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x48 - 0x1C];
};
class GameObject : public GameObjectHead {
public:
    virtual ~GameObject();
};
class FireFlareRef : public GameObject {
public:
    char pad4C[0x5C - 0x4C];
    short angle;                // 0x5C: the flare's angle round the caster
};
void objectUpdateInGrid(GameObject *o);
void lightUpdatePosition(Light *l);
float icos(int a);
float isin(int a);
extern int frameNm;

class Creature;
class Skill;

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellFireFlares : public Spell {
public:
    ListHead flares;            // 0x18: the FireFlares thrown so far
    int f1C;
    int power;                  // 0x20
    GameObject *f24;
    int f28;
    Light light;                // 0x2C
    int f68;                    // 0x68: radius of the ring
    short f6C;                  // 0x6C: how far each flare turns per frame
    int f70;                    // 0x70: how far the flares have spread (grows to f68)
    int sound;                  // 0x74
    virtual ~SpellFireFlares();
    void run(Point3 p, short heading);
    void operator delete(void *p) { blockFree(p); }
};

SpellFireFlares::~SpellFireFlares()
{
    ListNode *next;
    for (ListNode *n = flares.first; n; n = next) {
        GameObject *o = (GameObject *)n->object;
        next = n->next;
        if (o)
            delete o;
    }
    soundStopSound(sound);
    sound = -1;
    lightDeactivate(&light);
}

#ifdef NONMATCHING
// NONMATCHING: 131/146 aligned, size 0x240 vs 0x250 (where &off is hoisted, loop alignment nops)
// The flares circle the point the spell was cast at, spreading out and pulsing, until the spell runs out.
void SpellFireFlares::run(Point3 p, short heading)
{
    Point3 *pp = &p;
    if (frameNm < f28) {
        int spread = f70;
        if (spread < f68) {
            f70 = spread + 2;
            spread = f70;
        }
        Light *l = &light;
        int radius = f68 + spread;
        int count = 0;
        Point3 off;
        Point3 *po = &off;
        radius += (int)((isin(frameNm * 3000) + isin(frameNm * 1500)) * 12.0f);
        float r = (float)radius;
        l->radius = r;
        l->worldRadius = r;
        l->worldDirZ = l->intensity = 1.0f / (r * r);
        l->pos = p;
        lightUpdatePosition(l);
        ListNode *n = flares.first;
        if (n) {
            do {
                count++;
                FireFlareRef *o = (FireFlareRef *)n->object;
                ListNode *next = n->next;
                o->angle += f6C;
                po->x = icos(o->angle) * (float)f70;
                po->y = isin(((FireFlareRef *)n->object)->angle) * (float)f70;
                po->z = 0.0f;
                po->x += pp->x;
                po->y += pp->y;
                po->z += pp->z;
                ((GameObject *)n->object)->pos = *po;
                objectUpdateInGrid((GameObject *)n->object);
                n = next;
            } while (n);
        }
        if (count == 0 && this)
            delete this;
    } else if (this)
        delete this;
}
#endif
