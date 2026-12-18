// SpellAncestralCall::SpellAncestralCall (unit main/SkillAncestralCall), on its own: the skill virtuals and the spell's
// layout are declared by what is used (same arrangement as spellfireflares.cpp).
#include "list.h"
#include "item.h"

void *blockAlloc(int size);
void *lumpFindResource(char *lump, char *name);
struct AnimationHeader;
struct AnimationState;
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
int P_CreateParticleSystem();
int sprintf(char *buf, const char *fmt, ...);
extern char D_00486340[];   // "fx.lmp"
extern char D_004788D0[];
extern char D_004788E8[];
extern char D_004788F8[];
extern char D_00478908[];
extern char D_00478918[];
extern char D_00478928[];
extern char D_00478938[];
extern unsigned int syncRandState;
extern int frameNm;

struct PlayerGold {
    char pad00[0x5C1E];
    signed char animSet;        // 0x5C1E
    char pad5C1F[0x5DB0 - 0x5C1F];
};
extern PlayerGold player[];

class LightEffect {
public:
    LightEffect(Point3 pos, float a, float b, float c, float d, float e, float f, float g, float h, float i,
                float j, float k, float l, GameObject *owner = 0, int flag = 0);
    void *operator new(unsigned int size) { return blockAlloc(0xBC); }
};

class Creature {
public:
    char pad00[0xC];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x24 - 0x1C];
    char **resources;           // 0x24
    char pad28[0x120 - 0x28];
    char animation[0x28];       // 0x120
    char pad148[0x3C0 - 0x148];
    int slot;                   // 0x3C0
    char pad3C4[0x578 - 0x3C4];
    int state;                  // 0x578
    void *operator new(unsigned int size) { return blockAlloc(size); }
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
        skill = s;
        list04.first = 0;
        caster = c;
        syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
        rand = syncRandState >> 16;
    }
    virtual ~Spell();
    virtual void run(Point3 p, short heading);
    virtual void draw();
};

class SpellAncestralCall : public Spell {
public:
    Creature *target;           // 0x18
    int f1C;                    // 0x1C
    float radiusSq;             // 0x24 is the squared radius; 0x20 the damage boost
    float boost;                // 0x20
    int startFrame;             // 0x28
    int f2C[3];                 // 0x2C
    char pad38[0x7C - 0x38];
    int f7C;                    // 0x7C
    int particles;              // 0x80
    SpellAncestralCall(int rank, Creature *caster, Skill *skill);
};

#ifdef NONMATCHING
// NONMATCHING: 144/208 aligned, size 0x338 vs 0x34c: the scheduler places the Spell base stores differently and the
// light's float arguments use an extra saved register.
// Plays the call's sound and animation on the caster, lights the caster and starts the aura's particles.
SpellAncestralCall::SpellAncestralCall(int rank, Creature *caster, Skill *skill) : Spell(rank, caster, skill)
{
    char name[0x40];
    target = caster;
    f1C = 0;
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486340, D_004788D0), (GameObject *)caster, 1.0f);
    switch (player[target->slot].animSet) {
    case 0:
        sprintf(name, D_004788E8);
        break;
    case 5:
        sprintf(name, D_004788F8);
        break;
    case 2:
        sprintf(name, D_00478908);
        break;
    case 1:
        sprintf(name, D_00478918);
        break;
    case 3:
        sprintf(name, D_00478928);
        break;
    case 7:
        sprintf(name, D_00478938);
        break;
    default:
        sprintf(name, D_004788F8);
        break;
    }
    animAddOneShot((AnimationState *)target->animation, (AnimationHeader *)lumpFindResource(*target->resources, name),
                   0.1f, 0.1f, 0x22);
    if (!(this->caster->flags & 0x20000)) {
        Creature *t = target;
        Point3 off;
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 36.0f;
        Point3 p;
        p.x = t->pos.x + off.x;
        p.y = t->pos.y + off.y;
        p.z = t->pos.z + off.z;
        new LightEffect(p, 0.0f, 155.0f, 255.0f, -96.0f, 0.0f, 0.0f, 0.0f, 0.0f, 180.0f, 144.0f, 0.0f, 5.0f,
                        (GameObject *)t, 0);
        target->state = 6;
        f7C = 0;
        startFrame = frameNm;
        for (int i = 2; i >= 0; i--)
            f2C[i] = 0;
        boost = (float)this->skill->getRankValue(2, this->rank);
        radiusSq = (float)(this->skill->getRankValue(3, this->rank) * 12);
        particles = P_CreateParticleSystem();
    }
}
#endif
