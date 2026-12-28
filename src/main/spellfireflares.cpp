// SpellFireFlares (unit main/SkillFireFlares), on its own: Spell's inlined base constructor and the Skill virtuals are not
// declared in the shared headers in a form that fits (same arrangement as spellundeadshield.cpp).
#include "list.h"
#include "item.h"

void blockFree(void *p);
void *blockAlloc(int size);
void soundStopSound(int id);
void soundMakePersistant(int id);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
int soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
extern char D_004862C8[];   // "fx.lmp"
extern char D_004785E8[];   // "spel_ew_flares.anm"
class GameObject;
void objectUpdateInGrid(GameObject *o);
void lightAdd(struct Light *l);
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
    float x, y, z;                 // 0x30
    ~Light();
    Light() { mode = 0; castsFloorLight = 0; }
    Light(Point3, short, short, short, short, float, float);    // lightset.h
};
void lightDeactivate(Light *l);

struct GameObjectHead {
    char pad00[0xC];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    char pad20[0x48 - 0x20];
};
class GameObject : public GameObjectHead {
public:
    struct resourceMap;
    GameObject(Point3 pos, resourceMap *res, char **tags);
    virtual ~GameObject();
};
class Creature {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
};
// The player skill, as far as a spell reads it: the vptr sits at 0x60.
class Skill {
public:
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};
void objectAddToRunList(GameObject *o);
// FireFlare, with its constructor inlined (the real one is in fireflare.cpp).
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class FireFlare : public GameObject {
public:
    Creature *caster;           // 0x4C
    int f50;
    Skill *skill;               // 0x54
    int hidden;                 // 0x58
    short angle;                // 0x5C: the flare's angle round the caster
    short f5E;
    char pad60[0x6C - 0x60];
    FireFlare(Point3 at, int a, Creature *c, Skill *s, short b) : GameObject(at, 0, 0)
    {
        flags |= 0x421D;
        caster = c;
        skill = s;
        f50 = a;
        pos = at;
        radius = 24.0f;
        angle = b;
        hidden = 0;
        f5E = 0;
        objectUpdateInGrid(this);
        objectAddToRunList(this);
    }
};
typedef FireFlare FireFlareRef;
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
    Spell(int r, Creature *c, Skill *s)
    {
        rank = r;
        caster = c;
        skill = s;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};
inline Spell::~Spell() {}

class SpellFireFlares : public Spell {
public:
    ListHead flares;            // 0x18: the FireFlares thrown so far
    Creature *f1C;
    int power;                  // 0x20
    Skill *f24;
    int f28;
    Light light;                // 0x2C
    int f68;                    // 0x68: radius of the ring
    int f6C;                    // 0x6C: how far each flare turns per frame
    int f70;                    // 0x70: how far the flares have spread (grows to f68)
    int sound;                  // 0x74
    SpellFireFlares(int rank, Creature *c, Point3 at, Skill *s);
    virtual ~SpellFireFlares();
    void run(Point3 p, short heading);
    void operator delete(void *p) { blockFree(p); }
};

#include "lightset.h"
#include "vec.h"

// A ring of flares starts at the caster and spreads.
SpellFireFlares::SpellFireFlares(int r, Creature *c, Point3 at, Skill *s) : Spell(r, c, s),
      light(at, 255, 128, 0, -16, 0.0f, 0.538999f)
{
    f1C = c;
    power = r;
    f24 = s;
    f68 = r * 2 + 65;
    f70 = 0;
    f6C = 4500 / (f68 / 12);
    f28 = frameNm + s->getRankValue(2, r) * 60;
    light.z += 0.000022f;
    lightUpdatePosition(&light);
    int count = f24->getRankValue(3, power);
    if (count > 16)
        count = 16;
    short step = 0xFFFE / count;
    for (int i = 0; i < count; i++) {
        int a = i * step;
        Point3 off;
        off.x = icos(a) * f70;
        off.y = isin(a) * f70;
        off.z = 0.0f;
        off += at;
        FireFlare *f = new (blockAlloc(sizeof(FireFlare))) FireFlare(off, power, f1C, f24, a);
        if (f)
            listOnewayLink(&flares, (ListHead *)f, f);
    }
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_004862C8, D_004785E8), caster->pos, 1.0f);
    soundMakePersistant(sound);
}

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
        radius += (int)((isin(frameNm * 3000) + isin(frameNm * 1500)) * 12.0f);
        float r = (float)radius;
        l->radius = r;
        l->worldRadius = r;
        l->worldDirZ = l->intensity = 1.0f / (r * r);
        (*(Point3 *)&l->x) = p;
        lightUpdatePosition(l);
        ListNode *n = flares.first;
        if (n) {
            do {
                count++;
                FireFlareRef *o = (FireFlareRef *)n->object;
                ListNode *next = n->next;
                o->angle += f6C;
                Point3 off;
                off.x = icos(o->angle) * (float)f70;
                off.y = isin(((FireFlareRef *)n->object)->angle) * (float)f70;
                off.z = 0.0f;
                off += *pp;
                ((GameObject *)n->object)->pos = off;
                objectUpdateInGrid((GameObject *)n->object);
                n = next;
            } while (n);
        }
        if (count == 0 && this)
            delete this;
    } else if (this)
        delete this;
}
