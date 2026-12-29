// The player character (unit main/Player), as far as the code decompiled so far reads it.
#ifndef PLAYER_H
#define PLAYER_H
#include "creature.h"
#include "light.h"

struct Point3;
struct pad;

// What a player is doing. An enum of its own in retail: its stores do not alias the ints around them.
enum PlayerState {
    PLAYER_STATE_0,
    PLAYER_STATE_1,
    PLAYER_IDLE = 2,
    PLAYER_STATE_3,
    PLAYER_STATE_4,
    PLAYER_SPECIAL_ATTACK = 5,
    PLAYER_CASTING = 6,
    PLAYER_STATE_8 = 8,
    PLAYER_STATE_9,
    PLAYER_STATE_11 = 11,
#ifdef PLAYER_RUN
    PLAYER_STATE_10 = 10,       // more values in this list change the code of player.cpp
    PLAYER_STATE_15 = 15,
#endif
    PLAYER_STATE_16 = 16
};

// The charge spell of the player's special attack.
class SpellCharge : public Spell {
public:
    void hitSomething(GameObject *other);
#ifdef PLAYER_MOVE
    float getYawScale();
#endif
#ifdef SPELLCHARGE_RUN           // spellchargerun.cpp
    char pad18[0x1C - 0x18];
    int trail[10];              // 0x1C
    unsigned int startFrame;    // 0x44
    int hit;                    // 0x48: it ran into something
    Light light;                // 0x4C
    virtual ~SpellCharge();
    virtual void run(Point3 p, short heading);
#endif
};

// The Blessed spell and the regeneration skill, as far as the player reads them (skill.h has the full skill classes, but it
// redeclares Spell, which creature.h already owns).
class SpellBlessed : public Spell {
public:
    int getRegenAmount();
};
// The Holy Shield spell: takes a share of the damage the player receives out of the player's mana.
class SpellHolyShield : public Spell {
public:
    float manaAbsorbOnHit();
};
// Only declared so typeid() can name them.
class AutoProp : public GameObject {};
// The Harm Touch spell: changes the damage of the player's next hit.
class SpellHarmTouch : public Spell {
public:
    void attack(GameObject *target, int *minDamage, int *maxDamage);
};
// The Ancestral Call spell: raises the damage of the players in its aura.
class SpellAncestralCall : public Spell {
public:
    int posInAura(Point3 *p, float *boost, float *unused);
    void runEffect(class Player *p);
#ifdef SPELLANCESTRALCALL_RUN    // spellancestralcallrun.cpp
    class Player *target;       // 0x18: who called
    float time;                 // 0x1C: seconds since the call
    float duration;             // 0x20
    float radiusSq;             // 0x24
    int startFrame;             // 0x28
    int lightning[3];           // 0x2C: the bolts that come down, 0 = not yet
    char pad38[0x7C - 0x38];
    int called;                 // 0x7C: the animation is over
    int particles;              // 0x80: the particle system
    virtual ~SpellAncestralCall();
    virtual void run(Point3 p, short heading);
#endif
};
struct SkillHead {            // the start every skill object has (the vptr sits at 0x60, see skill.h)
    char pad00[4];
    int f04;                    // 0x04: bit 0 = may be used by a creature that is not under the player's control
    int f08;                    // 0x08: 3 for the skills that start at rank 1; 1 = the spell it makes is linked to the caster
    short cooldown;             // 0x0C: frames before the next cast (set in Player::f49E)
    char pad0E[0x60 - 0x0E];
    virtual int canUse(Creature *by);                                           // 0x08
    virtual Spell *makeSpell(int rank, Creature *by, Point3 *at, short heading);// 0x10
    virtual void vfn2();                                                        // 0x18
    virtual void vfn3();                                                        // 0x20
    virtual void vfn4();                                                        // 0x28
    virtual void vfn5();                                                        // 0x30
    virtual float getEnergyCost(int rank);                                      // 0x38
    virtual void vfn7();                                                        // 0x40
    virtual void vfn8();                                                        // 0x48
    virtual void initRamps();                                                   // 0x50: builds the skill's tables per rank
#ifdef PLAYER_RUN
    virtual int arrowsUsed(int a, int rank);                                    // 0x58
#else
    virtual void vfn10();                                                       // 0x58
#endif
    virtual int getPower(int rank, int difficulty);                             // 0x60
};

// A spell of the skill list (hotbar): its name and the skill it casts.
struct spellStruct {
    char name[0x20];            // 0x00: "newstyle" for the special attack
    short skill;                // 0x20: index into skills[]
};
class SkillRegeneration : public SkillHead {
public:
    int getRegenAmount(int level);
};
class SkillArchery : public SkillHead {
public:
    float getDamageScale(int level);
};
extern SkillRegeneration *skills[];     // skills[19] is the regeneration skill

class Player : public Creature {
public:
#ifdef PLAYER_CLONE              // playerclone.cpp: all members with their types, for the copy constructor
    struct Slot3C8 {            // 0x18 bytes
        int f00;
        int f04;
        ListHead list;          // 0x08
        Point3 f0C;
    };
    int slot;                   // 0x3C0
    char f3C4;
    Slot3C8 slots3C8[5];        // 0x3C8
    int f440;
    int f444;
    int f448;
    int f44C;
    char f450;
    char f451;
    char f452;
    char idling;                // 0x453
    char f454;
    float f458;
    float f45C;
    float f460;
    char abilityBonus[6];       // 0x464
    char f46A;
    char f46B;
    int f46C;
    char f470;
    char f471;
    char f472;
    char f473;
    char canEvade;              // 0x474
    char f475;
    char f476;
    char f477;
    int f478;
    float f47C;
    char f480;
    int f484[5];
    int spellSound;             // 0x498
    short f49C;
    short f49E;
    short f4A0;
    short f4A2;
    short f4A4;
    ListHead list4A8;
    Point2 walk;                // 0x4AC
    float f4B4;
    Light light4B8;
    Light light4F4;
    int f530;
    _modelHeader *modelHeader;  // 0x534: its models and their textures
    _modelHeader *f538;
    _modelHeader *f53C;
    _texture *f540;
    _texture *f544;
    _texture *f548;
    AnimationState anim54C;
    ListHead list574;
    int f578;
    GameObject *clone();
#else
    int slot;                   // 0x3C0: which player (index into player[])
#ifdef PLAYER_MOVE
    char f3C4;                  // 0x3C4
#else
    char pad3C4[4];
#endif
    struct Slot3C8 {            // 0x18 bytes
        char pad00[8];
        ListHead list;          // 0x08
        char pad0C[0x0C];
#ifdef PLAYER_SLOTS              // player.cpp: the five are a class of their own: ~Player tests its address
    };
    struct Slots3C8 {
        Slot3C8 slot[5];
    } slots3C8;                 // 0x3C8: ~Player destroys the list of each
#else
    } slots3C8[5];              // 0x3C8: ~Player destroys the list of each
#endif
    int f440;                   // 0x440: frameNm of the last dismount
    int f444;                   // 0x444: 2 while the player is in the middle of a special attack
    int f448;
#ifdef PLAYER_MOVE
    int f44C;                   // 0x44C
#else
    char pad44C[0x450 - 0x44C];
#endif
    unsigned char f450;         // 0x450: bit 0 = the off-hand weapon is in use
    signed char f451;           // 0x451: the attack animation that was played last (1-5)
    char f452;                  // 0x452: the idle animation is looked up by name (see resetPlayerAnimations)
    char idling;                // 0x453: an idle animation is playing
#ifdef PLAYER_MOVE               // player.cpp
    char hidden;                // 0x454: the character was not drawn this frame
    char pad455[3];
    float walkSpeed;            // 0x458: the speed of the last frame (it falls by 0.05 a frame at most)
    float walkBlend;            // 0x45C: how much of the walking animations is mixed in
    float f460;                 // 0x460
#else
    char pad454[0x464 - 0x454];
#endif
    union {
        signed char abilityBonus[4];    // 0x464: what each attribute of the character gives the creature
        struct {
            char pad464;
            signed char energyRegenBonus;   // 0x465: points of energy regeneration (from the character's gear)
            char pad466;
            signed char healthRegenBonus;   // 0x467: points of health regeneration
        };
    };
#ifdef PLAYER_MOVE
    char pad468[2];
    char f46A;                  // 0x46A
    char f46B;                  // 0x46B
    int f46C;                   // 0x46C
#else
    char pad468[0x470 - 0x468];
#endif
#ifdef PLAYER_RUN
    unsigned char f470;         // 0x470: how far the cast is: 0 not begun, 1 begun, 2 done
#else
    char f470;                 // 0x470: cleared when an action fails for lack of energy
#endif
#ifdef PLAYER_MOVE
    unsigned char f471;                  // 0x471: jumping or falling (a big splash; the move is a quarter faster)
    unsigned char f472;                  // 0x472: a landing is still to be played
    unsigned char f473;                  // 0x473
#else
    char pad471[0x474 - 0x471];
#endif
    unsigned char canEvade;     // 0x474
#ifdef PLAYER_MOVE
#ifdef PLAYER_RUN
    unsigned char f475;         // 0x475: which of the archery skills the next shot uses (0 none)
#else
    char f475;                  // 0x475
#endif
#else
    char pad475;
#endif
    unsigned char f476;         // 0x476: 0x2F while evading
#ifdef SPELLANCESTRALCALL_RUN
    char pad477[0x498 - 0x477];
    int spellSound;             // 0x498: the sound that lasts as long as the spell, -1 = none
    char pad49C[0x49E - 0x49C];
#elif defined(PLAYER_MOVE)
    signed char f477;           // 0x477: frames since the player stood on the ground, counted down from 15
    int f478;                   // 0x478
#ifdef PLAYER_RUN
    union {                     // 0x47C; retail reads the weapon's entry again after it is set (0x1980D8), as for a field of a union
        float f47C;             // 0.33 with a bow or nothing in the hand, else 0.15
        int f47Cword;
    };
#else
    float f47C;                 // 0x47C: 0.33 with a bow or nothing in the hand, else 0.15
#endif
    unsigned char lastHit;      // 0x480: what the last move ran into (1, 2 walls or objects, 4 the ground)
    char pad481[0x498 - 0x481];
    int spellSound;             // 0x498: the sound that lasts as long as the spell, -1 = none
    char pad49C[0x49E - 0x49C];
#else
    char pad477[0x49E - 0x477];
#endif
    short f49E;                 // 0x49E: the cooldown of the last cast (castNewStyle)
#ifdef PLAYER_MOVE
    short f4A0;                 // 0x4A0
    short hue;                  // 0x4A2: each player's own angle, 15 degrees apart from the next
#else
    char pad4A0[0x4A4 - 0x4A0];
#endif
    short f4A4;                 // 0x4A4: non-zero while the player cannot use the recall key
    char pad4A6[2];
    ListHead list4A8;           // 0x4A8
#ifdef PUSHPROP_BODY                     // pushpropcollision.cpp
    float walkX, walkY;         // 0x4AC: which way he is walking
    char pad4B4[4];
#elif defined(PLAYER_MOVE)
    Point2 walkVel;             // 0x4AC: the velocity the stick asked for
    float f4B4;                 // 0x4B4
#else
    char pad4AC[0x4B8 - 0x4AC];
#endif
    Light light4B8;             // 0x4B8
    Light light4F4;             // 0x4F4
    int f530;                   // 0x530: non-zero while the player cannot use the recall key
    _modelHeader *modelHeader;  // 0x534: the character's model (attachment points)
#ifdef PLAYER_MOVE
    _modelHeader *hair;         // 0x538
    _modelHeader *beard;        // 0x53C
    _texture *bodyTexture;      // 0x540
    _texture *beardTexture;     // 0x544
    _texture *hairTexture;      // 0x548
#else
    char pad538[0x54C - 0x538];
#endif
    AnimationState anim54C;     // 0x54C (0x28 bytes)
    ListHead list574;           // 0x574
    PlayerState f578;           // 0x578: what the player is doing
    char pad57C[4];             // (blockAlloc(0x580) in playerRaisePlayer)
#endif

    void stun(int duration);                            // 0xD0 in the table
    int getSkillRank(int skill);                        // 0xE0: the rank of a skill of the character

    Player(Point3 pos, short heading, int slot, int extra);
    void castNewStyle(spellStruct *spell);
    void playerFindRandomAttackAnim(int type);
    void msg_hurt(float damage, GameObject *from, int kind);
    void playerBlockSparks(int kind);
    ~Player();
    void resurectEffect();
    int preCacheArmor();
    void msg_collision(GameObject *other);
    void dismount();
    int isEnemy(GameObject *other);
    int consumeEnergy(float cost);
    int outsideFrustum(Point3 *p);
    int clipVelocityToFrustum(Point3 *vel, int *planeMask);
    int playerIsAnimPlaying(char *name);
    void footFallSound();
    void playerNewQuickSpellToggle(struct pad *p);
    void runNewStyleSpells(struct pad *p);
    void playerEvadeHandler(struct pad *p);
    void setState(int state);
    void playerRegenerateHealth();
    void playerRegenerateEnergy();
    void playerNewQuickToggle(struct pad *p);
    void maybeDrawMultiPlayerMarkers();
    void playerRecomputeDamage(item::description *weapon, int flag);
    void playerPlayRandomIdle();
    void playerProcessEffectTimers();
    int playerAdvanceAnimation(float dt);
#ifdef PLAYER_MOVE               // the draft in player.cpp
    int playerMove(int mode, struct pad *pd, Point3 *to);
    void drawAttachments(struct _drawRecord *rec, float halo);
    void playerItemScan(struct pad *p, int draw);
    void msg_draw();
#ifdef PLAYER_RUN
    void msg_run();             // playerrun.cpp
#endif
    void playerDrawWeaponEffects(float f);
#else
    void playerMove(int mode, struct pad *pd, Point3 *to);
#endif
#ifdef PLAYER_ITEMSCAN           // player.cpp
    void playerItemScan(struct pad *p, int draw);
#endif
    void doSlamEffect(Creature *other);
    void drinkPotion(int a, int b, int c, int d);
    void playerFindTarget(float r);
    void playerDamageHandler();
    void playerAttackEnemy(GameObject *enemy, int unused, float weight, int extraFlags);
};

// The cached armour of one player in one pose/model slot (0x58 bytes); cache_007CB770 holds 10 slots of 4 players.
struct ArmorCache {
    void *mem;                  // 0x00: the memAlloc block holding the piece: its texture, then its model
    int size;                   // 0x04: the size of the block
    short loading;             // 0x08: the data is being read (0) or has been read and waits to be set up (1)
    short loaded;               // 0x0A: the cache holds the piece named below
    char name[0x40];            // 0x0C: the piece it holds
    int modelOffset;            // 0x4C: where the model starts in the block
    int retryDelay;             // 0x50: frames to wait before asking for a piece that could not be found again
    signed char isWeapon;       // 0x54: 1 for the slots 5-9 (the weapon caches), set when the cache is initialised
    signed char texIndex;       // 0x55: the texture index (player's texIndex + 1) this cache was built for
    signed char small;          // 0x56: whether it was built for the small characters
    char pad57;
};
extern ArmorCache cache_007CB770[10][4];
extern signed char coreForceSmallCharacters;
extern ArmorCache *cacheLoadCache;     // the cache that is being loaded
extern char cacheCdDone;
extern char *eqLumpHeader;
extern char *wLumpHeader;
void cacheEquipment(char *name, ArmorCache *c, _modelHeader **model, _texture **tex);
void playerInitArmorCache(void);
int playerCheckArmorCacheRaces(void);

// A named group of equipment (or weapons) of the tables eqFind searches: its entries are told apart by number.
struct EqEntry {                // 8 bytes; an item takes two: its texture, then its model
    short id;                   // 0x00
    short size;                 // 0x02: in 2 KB units
    int offset;                 // 0x04: where the piece starts in the cache file, in 2 KB units
};
struct EqGroup {                // 0xC bytes
    EqEntry *entries;           // 0x00
    char *name;                 // 0x04
    int count;                  // 0x08
};
extern EqGroup *eqGroup;
extern int nmEqGroups;
extern EqGroup *wGroup;
extern int nmWGroups;
EqEntry *eqFind(char *name, int weapon);
int playerGetFeatRank(int p, long long featId);
void playerRecomputeAbilityModifiers(void);
void playerSetFeatRank(int p, long long featId, int rank);

// The skill tree of a class (0xE08 bytes): 64 feats in the order of PlayerGold::featRank, then 8 bytes.
struct SkillTree {
    struct Node {               // 0x38 bytes
        char name[0x20];        // 0x00: the feat's name (empty ends a class's table)
        struct Props {          // 0x20
            unsigned char f20;  // 0x20: -1 for an unused node
            unsigned char f21;  // 0x21
            signed char f22;    // 0x22
            char pad23;
            float f24;          // 0x24
            long long featId;   // 0x28
        } props;
        int f30;                // 0x30
        char pad34[4];
    } nodes[64];
    char padE00[8];
};
extern SkillTree gSkillTree[5];
void playerGlobalInit(void);

struct AnimationHeader;
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animGlobalSync(AnimationState *a);
void animAddOneShot(AnimationState *a, AnimationHeader *h, float f0, float f1, int mode);
void gameFootstepSound(Point3 at, int surface, int a, int flags);

#endif
