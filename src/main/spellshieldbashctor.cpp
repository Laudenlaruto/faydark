// SpellShieldBash's constructor (unit main/SkillShieldBash), on its own for the same reasons as spellbashctor.cpp.
#include "list.h"
#include "vec.h"

void *lumpFindResource(char *lump, char *name);
extern unsigned int syncRandState;
extern char D_00479C40[];       // the bash animation

struct AnimationState;
struct AnimationHeader {
    char pad00[0x1C];
    float f1C;
    char f20;
};
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);

struct resourceMap {
    char *lump;
    char *name;
    void *anim;
};

// What a player is doing. An enum of its own, so its stores do not alias the ints around them.
enum PlayerState { PLAYER_IDLE = 2, PLAYER_CASTING = 6 };

class Creature {
public:
    char pad00[0x0C];
    unsigned int flags;         // 0x0C
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    char pad20[4];
    resourceMap *resources;     // 0x24
    char pad28[0x10];
    short heading;              // 0x38
    char pad3A[0xE6];
    AnimationState *animation;  // 0x120 (address taken below)
    char pad124[0x454];
    PlayerState state;          // 0x578 (of the player)
};

class Skill {
public:
    char pad00[0x60];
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

class SpellShieldBash : public Spell {
public:
    int f18, f1C, f20;
    Creature *target;           // 0x24
    SpellShieldBash(int rank, Creature *c, Skill *skill);
    virtual ~SpellShieldBash();
    virtual void run(Point3 p, short heading);
};

void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);

// Starts the bash animation and picks the first creature within reach that is not
// flagged 0x01000000 as the target.
SpellShieldBash::SpellShieldBash(int r, Creature *c, Skill *s) : Spell(r, c, s)
{
    c->state = PLAYER_CASTING;
    AnimationHeader *h = (AnimationHeader *)lumpFindResource(c->resources->lump, D_00479C40);
    animAddOneShot((AnimationState *)((char *)c + 0x120), h, 0.1f, 0.1f, 0x812);
    h->f1C = 0.593998f;
    h->f20 = 2;
    f18 = 0;
    f1C = 0;
    f18 = 0;
    f20 = 0;
    target = 0;
    ListHead found;
    objectGetSortedCreatureList(c->pos, c->heading, 100.0f, 90.0f, &found, 0);
    for (ListNode *n = found.first; n; n = n->next) {
        if (!(((Creature *)n->object)->flags & 0x01000000)) {
            target = (Creature *)found.first->object;
            break;
        }
    }
}
