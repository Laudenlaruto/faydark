// Player::msg_hurt (main/Player), on its own with the few declarations it needs: in player.cpp its code changed with new
// names in gameobject.h, creature.h and other shared headers, which kept members out of them.

class type_info {
public:
    const char *name;                                   // 0x00: the vptr sits behind it in this ABI
    virtual ~type_info();
    bool operator==(const type_info &) const;
    bool operator!=(const type_info &other) const { return !(*this == other); }
};

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct AnimData;
struct AnimationHeader;
struct AnimationState;
struct ListNode {
    ListNode *next;             // 0x00
    ListNode *prev;             // 0x04
    ListNode *partner;          // 0x08
    void *object;               // 0x0C
};
struct __listNode;
struct ListHead {
    ListNode *first;
    ListHead() { first = 0; }
};

class GameObject {
public:
    struct resourceMap {
        int id;
        AnimData *anim;
    };
    ListHead list00;            // 0x00
    char pad04[0x0C - 0x04];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x24 - 0x1C];
    resourceMap *resources;     // 0x24
    char pad28[0x38 - 0x28];
    short heading;              // 0x38
    char pad3A[0x4C - 0x3A];
};

class LinkedObject : public GameObject {
public:
    ListNode *link;             // 0x4C
};

class Spell {
public:
    char pad00[0x14];
    virtual ~Spell();
};
class SpellHolyShield : public Spell {
public:
    virtual ~SpellHolyShield();
    float manaAbsorbOnHit();
};

class Creature : public GameObject {
public:
    char pad04C[0xC0 - 0x4C];
    float damageTaken;          // 0xC0
    char pad0C4[0x120 - 0xC4];
    char animationData[0x2E8 - 0x120];  // 0x120: an AnimationState
    int hurtFlags;              // 0x2E8: kinds of damage received
    short hurtDir;              // 0x2EC: direction the last hit came from
    ListHead hurtBy;            // 0x2F0: the attacker
    char pad2F4[0x3C0 - 0x2F4];
    Spell *checkIfSpellIsRunning(const type_info &t);
};

class Player : public Creature {
public:
    int slot;                   // 0x3C0: which player (index into player[])
    char pad3C4[0x4A4 - 0x3C4];
    short f4A4;                 // 0x4A4
    char pad4A6[0x530 - 0x4A6];
    int f530;                   // 0x530
    char pad534[0x578 - 0x534];
    int f578;                   // 0x578: the player's state
    void msg_hurt(float damage, GameObject *from, int kind);
    void playerBlockSparks(int kind);
};

struct PlayerGold {
    char pad0000[0xC0];
    struct Energy {             // 0xC0
        char pad00[4];
        float current;          // 0xC4: what spells and special attacks cost
    } energy;
    char pad00C8[0x5C1E - 0xC8];
    signed char animSet;        // 0x5C1E: which group of 13 animations the player uses (the weapon style)
    char pad5C1F[0x5DB0 - 0x5C1F];
};
extern PlayerGold player[];

extern unsigned int syncRandState;
inline int syncRand()
{
    syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
    return syncRandState >> 16;
}

extern char recallOn;
extern char levelName[];
extern char interfaceOn;
extern int gameControlPaused;
extern int gameFlags[];
extern char D_00465FB8[];       // "actintro"
extern char D_00465FC8[];       // "hit_mtlplate_bludg_med.anm"
extern char D_004845F8[];       // "fx.lmp"
extern "C" int strcmp(const char *, const char *);
extern "C" int sprintf(char *dst, const char *fmt, ...);
int jumpGateJumping(void);
int netPlayerIsLocal(int player);
void engineSetScreenColor(int r, int g, int b, int a);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
float icos(int a);
float isin(int a);
int iatan2(float y, float x);
void *lumpFindResource(char *lump, char *name);
void soundPlaySequence(AnimationHeader *h, Point3 at, float volume);
void listDestroy(ListHead *head);
__listNode *listOnewayLink(ListHead *a, ListHead *b, void *obj);

inline float dotXY(Point3 *a, Point3 *b) { return a->x * b->x + a->y * b->y; }

// The player is hit: nothing happens during a recall, a jump or a pause. A blocking player (states 8 and 11) who faces the
// attacker hears the block and loses all of the damage of a physical hit (half of the spell kinds); the Holy Shield takes a
// share out of the mana; then the damage and the direction of the hit are recorded like Creature::msg_hurt does.
void Player::msg_hurt(float damage, GameObject *from, int kind)
{
    PlayerGold *g = &player[slot];
    if (recallOn || f4A4 || f530 || !strcmp(levelName + 0x51, D_00465FB8) || jumpGateJumping() || gameControlPaused)
        return;
    if (interfaceOn && netPlayerIsLocal(slot))
        engineSetScreenColor(0x40, 0, 0, 0);
    if (from && (f578 == 8 || f578 == 11) && !(kind & 0x40)) {
        int base = g->animSet * 13;
        if (syncRand() % 0x10000 < 0xAFC8)
            animAddOneShot((AnimationState *)animationData, (AnimationHeader *)resources[base + 18].anim, 0.2f, 0.2f, 0x812);
        else
            animAddOneShot((AnimationState *)animationData, (AnimationHeader *)resources[base + 17].anim, 0.1f, 0.1f, 0x812);
        float c = icos(heading);
        float s = isin(heading);
        Point3 fwd(c, s, 0.0f);
        Point3 rel(from->pos.x - pos.x, from->pos.y - pos.y, 0.0f);
        if (dotXY(&fwd, &rel) > 0.0f) {
            char name[0x40];
            sprintf(name, D_00465FC8);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, name), pos, 1.0f);
            playerBlockSparks(0);
            if (kind & 0x20000)
                damage *= 0.5f;
            else
                damage = 0.0f;
        }
    }
    Spell *shield = checkIfSpellIsRunning(typeid(SpellHolyShield));
    if (shield && g->energy.current > 0.0f) {
        float absorbed = damage * ((SpellHolyShield *)shield)->manaAbsorbOnHit();
        damage -= absorbed;
        g->energy.current -= absorbed;
        if (damage < 0.0f)
            damage = 0.0f;
        if (g->energy.current < 0.0f)
            g->energy.current = 0.0f;
    }
    hurtFlags |= kind;
    damageTaken += damage;
    if (from) {
        if (!(hurtFlags & 0x800000))
            hurtDir = 0x4000 - iatan2(pos.x - from->pos.x, pos.y - from->pos.y);
        listDestroy(&hurtBy);
        GameObject *o = from;
        if (o->flags & 0x80) {
            ListNode *n = ((LinkedObject *)o)->link;
            if (n)
                o = (GameObject *)n->object;
        }
        if (o)
            listOnewayLink(&hurtBy, &o->list00, o);
    }
    if (damageTaken > 0.0f)
        gameFlags[slot] |= 1;
}
