// FireStorm (unit main/SkillFireStorm), on its own: SkillFireStorm::cast in the skill files only needs the declaration.
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "vec.h"
#include "player.h"
#include "attribute.h"

void soundStopSound(int id);

class FireStormSkill;
struct _worldHeader;
extern _worldHeader *world;
extern char D_00486248[];             // "fx.lmp"
extern const char D_004780B0[];       // "spel_ew_firestorm_hit.anm"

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

FireStorm::~FireStorm()
{
    soundStopSound(sound);
    sound = -1;
    lightDeactivate(&light);
}

void objectAddToRunList(GameObject *o);
void objectUpdateInGrid(GameObject *o);
extern int frameNm;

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

// (msg_run, which has it inline, is in firestormrun.cpp)
FireStormFlare::FireStormFlare(Point3 at, Point3 vel, int owner, Skill *s, float scale) : GameObject(at, 0, 0)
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

// The 0x70 slot of Skill's vtable is not declared in skill.h; this stands in for it.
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

void *blockAlloc(int size);
void *lumpFindResource(char *lump, char *name);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void objectAddToRunList(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);

#ifdef NONMATCHING
void *blockAlloc(int size);
void *lumpFindResource(char *lump, char *name);
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void soundMakePersistant(int id);
extern char D_00486248[];
extern char D_00478098[];

// NONMATCHING draft (not yet compared, transcribed from the m2c draft; the LightEffect arguments are in m2c order):
// a light riding on the storm, the owner linked, a flash when the owner is on the ground (flag 0x20 set and 0x40 clear).
FireStorm::FireStorm(int rank, GameObject *owner, Point3 at, Skill *skill) : GameObject(at, 0, 0)
{
    light.worldDirW = 0.5009969473f;
    light.worldCol[2] = 0;
    light.worldCol[1] = 0x80;
    light.worldCol[0] = 0xFF;
    light.worldCol[3] = -0x10;
    light.colR = 0xFF;
    light.colG = 0x80;
    light.colB = 0;
    light.f10 = -0x10;
    light.radius = light.worldRadius = 0.0f;
    light.intensity = 1.0f / 0.0f;
    light.worldDirZ = 1.0f / 0.0f;
    light.x = at.x;
    light.y = at.y;
    light.z = at.z;
    lightAdd(&light);
    flags |= 0x421B;
    if (owner)
        listOnewayLink(&f4C, &owner->list00, owner);
    f8C = rank;
    pos = at;
    f90 = (FireStormSkill *)skill;
    f9C = f90->getValue(1, f8C, (ListHead *)owner) * 0xC;
    int n;
    int base;
    if (!((owner->flags & 0x60) != 0x20)) {
        f98 = 40.49999619f;
        if (blockAlloc(0xBC)) {
            new (blockAlloc(0xBC)) LightEffect(Point3(at.x, at.y, at.z + 12.0f), 0, 1, 255.0f, 128.0f, 0, 100.0f, 255.0f, 128.0f, 0, 100.0f, (float)f9C, (float)(f9C * 2), 0, 0);
        }
        n = f90->getValue(2, f8C, (ListHead *)owner);
        base = (int)f98;
    } else {
        f98 = 0.0f;
        n = f90->getValue(2, f8C, (ListHead *)owner);
        base = frameNm;
    }
    f94 = base + n * 0x3C;
    fA0 = 0;
    lightUpdatePosition(&light);
    objectAddToRunList(this);
    sound = soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486248, D_00478098), this, 1.0f);
    soundMakePersistant(sound);
}
#endif
