// FireStorm::msg_run (unit main/SkillFireStorm), on its own: retail builds the flares inline here, while firestorm.cpp has the
// constructor's out-of-line copy.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "vec.h"
#include "attribute.h"
#include "insphere.h"

struct _worldHeader;
extern _worldHeader *world;
extern int frameNm;
extern char D_00486248[];             // "fx.lmp"
extern const char D_004780B0[];       // "spel_ew_firestorm_hit.anm"
void *blockAlloc(int size);
void *lumpFindResource(char *lump, char *name);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void objectAddToRunList(GameObject *o);
void objectUpdateInGrid(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);

class FireStormSkill {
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
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual int getValue(int index, int rank, ListHead *owner);   // vtable slot 0x70
};

class FireStorm : public GameObject {
public:
    ListHead f4C;
    Light light;                // 0x50
    int f8C;                    // rank
    FireStormSkill *f90;
    int f94;                    // frame the storm ends
    int f98;                    // frames before the first strike
    int f9C;
    float fA0;                  // 0xA0: how far it has grown
    int sound;                  // 0xA4
    FireStorm(int rank, GameObject *owner, Point3 at, Skill *skill);
    ~FireStorm();
    void msg_run();
};

class FireStormFlare : public GameObject {
public:
    int f4C;
    float f50;
    Skill *skill;               // 0x54
    int f58;
    short f5C;
    short f5E;
    Point3 f60;
    int f6C;                    // frame the flare dies
    FireStormFlare(Point3 at, Point3 vel, int owner, Skill *skill, float scale);
};

inline FireStormFlare::FireStormFlare(Point3 at, Point3 vel, int owner, Skill *s, float scale) : GameObject(at, 0, 0)
{
    skill = s;
    flags |= 0x421D;
    f4C = owner;
    pos = at;
    f58 = 0;
    f5C = 0;
    f6C = frameNm + 0x78;
    f60 = vel;
    radius = scale * 12.0f;
    f50 = scale;
    objectUpdateInGrid(this);
    objectAddToRunList(this);
}

void P_Line(Point3 from, Point3 to, unsigned char r0, unsigned char g0, unsigned char b0, unsigned char a0, unsigned char r1,
            unsigned char g1, unsigned char b1, unsigned char a1, float w);

// Draws the square an area effect searches; switched off. Inferred from the stack frame like the one in
// spelllightningweaponsrun.cpp, and listed in tools/fakematch_exceptions.txt.
static const int debugAreas = 0;

static inline float random01(GameObject *o) { return (int)o->eRand() * 0.0000152587890625f; }

// The radius of a light, for the characters and for the world, and the falloff that goes with it.
static inline void setRadius(Light *l, float r)
{
    l->radius = r;
    l->worldRadius = r;
    float falloff = 1.0f / (r * r);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// The light grows with the storm, flickers, and fades in the last second. Every quarter of a second a flare falls from above to a random
// point of the ground, and twice a second the enemies in reach are burnt.
void FireStorm::msg_run()
{
    if (f98 < frameNm) {
        if (frameNm < f94 && f4C.first) {
            int left = f94 - frameNm;
            if (fA0 < f9C && frameNm - (f94 - f90->getValue(2, f8C, &f4C) * 60) > 30)
                fA0 += 1.0f;
            float r = fA0;
            if (left > 60) {
                Light *l = &light;
                float wide = r * 2.0f;
                float wobble = (isin(frameNm * 3000) + isin(frameNm * 1500));
                wobble *= fA0 / f9C * 12.0f;
                wide += (int)wobble;
                setRadius(l, wide);
            } else
                setRadius(&light, r * 2.0f * (left * 0.016666667f));
            if (frameNm % 15 == 0) {
                Point3 from, to, dir;
                inSphere(this, &from);
                from *= f9C;
                from.z = 240.02235f;
                from += pos;
                inSphere(this, &to);
                to *= f9C;
                to += pos;
                to.z = worldFindHeight(world, to, 12.0f);
                dir = to - from;
                dir *= 1.0f / sqrtf(dot(dir, dir));
                dir *= 15.000689f;
                float scale = (f4C.first && (((GameObject *)f4C.first->object)->flags & 0x40) ? f8C * 0.05f : f8C * 0.02f) * 0.5f + 0.3f;
                new (blockAlloc(sizeof(FireStormFlare))) FireStormFlare(from, dir, f8C, (Skill *)f90, scale);
            }
            if (frameNm % 30 == 0) {
                float r = f9C;
                if (debugAreas) {
                    P_Line(Point3(pos.x - r, pos.y - r, pos.z), Point3(pos.x + r, pos.y - r, pos.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                    P_Line(Point3(pos.x + r, pos.y - r, pos.z), Point3(pos.x + r, pos.y + r, pos.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                    P_Line(Point3(pos.x + r, pos.y + r, pos.z), Point3(pos.x - r, pos.y + r, pos.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                    P_Line(Point3(pos.x - r, pos.y + r, pos.z), Point3(pos.x - r, pos.y - r, pos.z), 255, 255, 255, 255, 255, 255, 255, 255, 0.0f);
                }
                GameObject *found[64];
                Point3 lo(pos.x - r, pos.y - r, pos.z - r);
                Point3 hi(pos.x + r, pos.y + r, pos.z + r);
                objectFindInBox(lo, hi, found, 64);
                Creature *owner = (Creature *)f4C.first->object;
                int any = 0;
                for (int i = 0; found[i]; i++) {
                    GameObject *o = found[i];
                    if (owner->isEnemy(o)) {
                        int value = f90->getValue(0, f8C, &f4C) / 2;
                        item::description weapon;
                        int most = value + (int)((float)value * random01(this) * 0.2f);
                        setAttribute(&weapon, 21, value, most, 0);
                        gameAttackResolver(o, owner, 0.0f, 0.0f, 100000, 0, 0, 0x40, &weapon, false);
                        any = 1;
                    }
                }
                if (any)
                    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486248, (char *)D_004780B0), this, 1.0f);
            }
        } else
            delete this;
    }
}
