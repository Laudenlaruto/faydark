// SpellCyclone's constructor (unit main/SkillCyclone), on its own for the same reasons as spellconvertenemyctor.cpp.
#include "list.h"
#include "vec.h"

class GameObject;
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
struct AnimationState;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);
void playerPlaySound(int player, int sound);
void objectGetListInRadius(Point3 at, short r, float range, ListHead *out);
extern int frameNm;
extern unsigned int syncRandState;
extern char D_00486210[];       // "fx.lmp"
extern char D_00477F50[];       // "cyclone1.anm"
extern char D_00477F60[];       // "spel_bw_cyclone.anm"

struct Light {
    Light *next;
    Light *prev;
    char mode;                  // 0x08
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;
    short colB;
    short f10;
    unsigned short worldCol[4]; // 0x12
    char pad1A[2];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C
    float x, y, z;
};
void lightAdd(Light *l);

struct CycloneAnim {
    char pad00[4];
    float f04;                  // length
    char pad08[0x0C];
    float f14;                  // speed
    int f18;                    // loop flag
};

class Creature {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[8];
    char **lump;                // 0x24
    char pad28[0x10];
    short heading;              // 0x38
    char pad3A[0xE6];
    AnimationState *anim;       // 0x120 (embedded in the real class)
    char pad124[0x29C];
    int player;                 // 0x3C0
    char pad3C4[0x1B4];
    int state;                  // 0x578
};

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

class Spell {
public:
    char rank;                  // 0x00
    ListHead list04;
    Skill *skill;               // 0x08
    Creature *caster;           // 0x0C
    int rand;                   // 0x10
    Spell(int r, Skill *s, Creature *c)
    {
        rank = r;
        list04.first = 0;
        skill = s;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
    short eRand();
};
inline Spell::~Spell() {}

class SpellCyclone : public Spell {
public:
    ListHead victims;           // 0x18
    Light light;                // 0x1C
    Point3 f4C;                 // where it was cast
    int f58;                    // frame the cast began
    int f5C;
    int f60;
    short f64;
    short f66;
    float f68;                  // lifetime in seconds
    Point3 f6C;
    CycloneAnim *f78;
    SpellCyclone(int rank, Creature *c, Skill *skill);
    virtual ~SpellCyclone();
    virtual void run(Point3 p, short heading);
};

#ifdef NONMATCHING
// NONMATCHING draft of the constructor (transcribed from the m2c draft): a brown light on the caster, the cyclone
// animation played on it for getRankValue(1) seconds, and (unless the caster is flagged 0x20000) every creature in a
// 480-unit radius is linked as a victim.
SpellCyclone::SpellCyclone(int r, Creature *c, Skill *s) : Spell(r, s, c)
{
    f4C = c->pos;
    light.mode = 0;
    light.worldRadius = 36.0f;
    light.worldDirZ = 0.0007716048858f;
    light.radius = 36.0f;
    light.intensity = 0.0007716048858f;
    light.worldCol[0] = 0x9E;
    light.colR = 0x9E;
    light.worldCol[1] = 0x6F;
    light.colG = 0x6F;
    light.worldCol[2] = 0x43;
    light.colB = 0x43;
    light.worldDirW = 0;
    light.f10 = 0;
    light.worldCol[3] = 0;
    light.castsFloorLight = 0;
    lightAdd(&light);
    c->state = 6;
    f58 = frameNm;
    f78 = (CycloneAnim *)lumpFindResource(*c->lump, D_00477F50);
    f68 = f78->f04 * 0.01666666567f * skill->getRankValue(1, rank);
    f78->f18 = 1;
    f78->f14 = 0.04999999702f;
    animAdd(c->anim, (AnimationHeader *)f78, 0x23);
    f5C = 0;
    f60 = 0;
    f64 = eRand();
    f66 = eRand();
    f6C = c->pos;
    if (!(caster->flags & 0x20000)) {
        ListHead found;
        playerPlaySound(c->player, 10);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486210, D_00477F60), (GameObject *)c, 1.0f);
        found.first = 0;
        objectGetListInRadius(c->pos, c->heading, 480.0f, &found);
        for (ListNode *n = found.first; n; n = n->next)
            listOnewayLink(&victims, (ListHead *)n->object, n->object);
        listDestroy(&found);
    }
}
#endif
