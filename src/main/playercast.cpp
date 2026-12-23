// Player::castNewStyle (main/Player), on its own with stand-in declarations copied from creature.h, player.h, list.h
// and net.h (the parts it uses, the virtual functions in their vtable order): in player.cpp its code changed with new
// names in the shared headers (and with the text before it, tools/fragile.py), which kept declarations out of them.

extern "C" int strcmp(const char *, const char *);

struct _modelHeader;
struct Point3 {
    float x, y, z;
};
struct AnimationState {
    char raw[0x20];
};

struct __listNode {
    __listNode *next;       // 0x00
    __listNode *prev;       // 0x04
    __listNode *partner;    // 0x08
    void *object;           // 0x0C
};
struct ListHead;
void listDestroy(ListHead *head);
struct ListHead {
    __listNode *first;

    ListHead() { first = 0; }
    ListHead(const ListHead &other);
    ~ListHead() { listDestroy(this); }
};

class Spell {
public:
    char pad00[0x14];
    virtual ~Spell();                                   // vtable slot 0x08
    virtual void run(Point3 p, short heading);          // 0x10
    virtual void draw();                                // 0x18
};

class GameObject {
public:
    char pad00[0x0C];
    int flags;                  // 0x0C
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    char pad3A[0x48 - 0x3A];
    virtual ~GameObject();                                              // 0x08
    virtual void msg_hurt(float damage, GameObject *from, int kind);    // 0x10
    virtual void msg_trigger(int id);                                   // 0x18
    virtual void msg_run();                                             // 0x20
    virtual void msg_draw();                                            // 0x28
    virtual void msg_collision(GameObject *other);                      // 0x30
    virtual void msg_route(int restart);                                // 0x38
    virtual int msg_load(char *buf);                                    // 0x40
    virtual int msg_save(char *buf);                                    // 0x48
    virtual void msg_collisionWorld(Point3 where);                      // 0x50
    virtual void msg_moveCollision(GameObject **others);                // 0x58
    virtual void msg_alert(int kind, float radius, Point3 where, GameObject *who);  // 0x60
    virtual int msg_getPokeName(unsigned short *buf, int who);          // 0x68
    virtual void msg_poke(int who);                                     // 0x70
    virtual GameObject *clone();                                        // 0x78
    virtual _modelHeader *getModel();                                   // 0x80
};

class Creature : public GameObject {
public:
    char pad04C[0x120 - 0x4C];  // GameObject ends with its vptr at 0x48
    AnimationState animation;   // 0x120
    char pad140[0x3C0 - 0x140];
    virtual void vfn16(Point3 at);                      // 0x88
    virtual void vfn17();                               // 0x90
    virtual void vfn18();                               // 0x98
    virtual int isEnemy(GameObject *other);             // 0xA0
    virtual void vfn19b();                              // 0xA8
    virtual int turnToFace(int what, Point3 target);    // 0xB0
    virtual void setState(int state);                   // 0xB8
    virtual void vfnC0();                               // 0xC0
    virtual void vfnC8();                               // 0xC8
    void addSpell(Spell *s);
};

struct SkillHead {            // the vptr sits at 0x60
    char pad00[4];
    int f04;                    // 0x04: bit 0 = may be used by a creature that is not under the player's control
    int f08;                    // 0x08: 1 = the spell it makes is linked to the caster
    short cooldown;             // 0x0C: frames before the next cast (set in Player::f49E)
    char pad0E[0x60 - 0x0E];
    virtual int canUse(Creature *by);                                           // 0x08
    virtual Spell *makeSpell(int rank, Creature *by, Point3 *at, short heading);// 0x10
    virtual void vfn2();                                                        // 0x18
    virtual void vfn3();                                                        // 0x20
    virtual void vfn4();                                                        // 0x28
    virtual void vfn5();                                                        // 0x30
    virtual float getEnergyCost(int rank);                                      // 0x38
};
extern SkillHead *skills[];

// A spell of the skill list (hotbar): its name and the skill it casts.
struct spellStruct {
    char name[0x20];            // 0x00: "newstyle" for the special attack
    short skill;                // 0x20: index into skills[]
};

class Player : public Creature {
public:
    int slot;                   // 0x3C0: which player (index into player[])
    char pad3C4[0x49E - 0x3C4];
    short f49E;                 // 0x49E: the cooldown of the last cast
    char pad4A0[0x534 - 0x4A0];
    _modelHeader *modelHeader;  // 0x534: the character's model (attachment points)
    char pad538[0x574 - 0x538];
    ListHead list574;           // 0x574
    virtual void vfnD0();                               // 0xD0
    virtual void vfnD8();                               // 0xD8
    virtual int getSkillRank(int skill);                // 0xE0: the rank of a skill of the character
    void castNewStyle(spellStruct *spell);
};

struct PlayerGold {             // one entry of player[] (0x5DB0 bytes)
    union {
        long long align;        // 8-byte aligned
        char pad000[0xC0];
    };
    struct Energy {             // 0xC0
        signed char perLevel;
        char pad01[3];
        float current;          // 0xC4: what spells and special attacks cost
        float max;              // 0xC8
        float pool;             // 0xCC
    } energy;
    char pad0D0[0x5DB0 - 0xD0];
};
extern PlayerGold player[];

void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *a, int index, Point3 *out,
                               Point3 *dir, float scale);
void objectGetSortedCreatureList(Point3 pos, short heading, float radius, float arc, ListHead *out, Creature *who);
int iatan2(float y, float x);
void listOnewayLink(ListHead *head, ListHead *node, void *object);

// Casts a skill of the player's list: when the skill can be used, the spell is made at the middle of the weapon, turned to the
// nearest enemy in front of the player (or straight ahead), and the energy it costs is taken.
void Player::castNewStyle(spellStruct *spell)
{
    if (f49E > 0 || !spell || strcmp(spell->name, "newstyle"))
        return;
    SkillHead *skill = skills[spell->skill];
    if (!(skill->f04 & 1) && (flags & 0x20000))
        return;
    if (!skill->canUse(this))
        return;
    Point3 mid;
    Point3 a;
    Point3 b;
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 0, &a, 0, 1.0f);
    modelGetCharAttachmentPos(modelHeader, pos, heading, &animation, 1, &b, 0, 1.0f);
    mid.x = (a.x + b.x) * 0.5f;
    mid.y = (a.y + b.y) * 0.5f;
    mid.z = (a.z + b.z) * 0.5f;
    ListHead list;
    ListHead *out = &list;
    out->first = 0;
    objectGetSortedCreatureList(pos, heading, 340.0f, 20.0f, out, 0);
    Creature *target = 0;
    for (__listNode *n = list.first; n; n = n->next) {
        if (isEnemy((GameObject *)n->object)) {
            target = (Creature *)n->object;
            break;
        }
    }
    short ang = target ? 0x41C2 - iatan2(target->pos.x - pos.x, target->pos.y - pos.y) : heading;
    Spell *s = skill->makeSpell(getSkillRank(spell->skill), this, &mid, ang);
    if (s) {
        if (flags & 0x20000) {
            delete s;
        } else {
            addSpell(s);
            if (skill->f08 == 1)
                listOnewayLink(&list574, (ListHead *)((char *)s + 4), s);
        }
    }
    f49E = skill->cooldown;
    player[slot].energy.current -= skill->getEnergyCost(getSkillRank(spell->skill));
}
