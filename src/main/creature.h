// Creature: the base class of monsters and players (GameObject -> Creature).
// Original translation unit: main/Creature (0x00108528-0x00113CE0).
//
// Only the parts of the layout the decompiled functions touch are named; the
// rest is padding. GCC 2 puts the vptr at the point of the first virtual
// declaration, which is why it shows up at 0x48 below.
#ifndef CREATURE_H
#define CREATURE_H

#include "item.h"
#include "list.h"
#include "lightstruct.h"

#include "animationstate.h"
#include "fx.h"
struct _modelHeader;
struct _texture;
struct _drawRecord;
struct Point2 {
    float x, y;
#if defined(SUPERORC_RUN) || defined(VAMPIRELORD_RUN) || defined(POINT2_CTOR) || defined(PLAYER_MOVE)
    Point2() {}
    Point2(float ax, float ay) { x = ax; y = ay; }
#endif
#ifdef POINT2_DTOR
    Point2() {}             // for the files that pass it by value: with a destructor it goes by reference, as in retail
    ~Point2() {}
#endif
};
class GameObject;
void blockFree(void *p);

class type_info {
public:
    const char *name;                                   // 0x00: the vptr sits behind it in this ABI
    virtual ~type_info();
    bool operator==(const type_info &) const;
    bool operator!=(const type_info &other) const { return !(*this == other); }
};

struct Point3;
class Skill;

class Spell {
public:
    signed char rank;           // 0x00: the rank of the skill that cast it
    ListHead list04;            // 0x04: ~Spell empties it
    Skill *skill;               // 0x08
    GameObject *caster;                                 // 0x0C
    char pad10[4];
    unsigned eRand();
    void operator delete(void *p) { blockFree(p); }
    virtual ~Spell();                                // vtable slot 0x08
    virtual void run(Point3 p, short heading);          // vtable slot 0x10: Creature::runSpells calls it
    virtual void draw();                                // vtable slot 0x18: Creature::draw calls it
};

struct AnimEvent {
    float time;                 // 0x00
    char flags;                 // 0x04
    char pad05[3];
};

struct AnimData {
    char pad00[0x14];
    AnimEvent events[4];        // 0x14
};

struct _worldHeader;
struct RouteBuffer;
extern _worldHeader *world;

void worldPlotRouteCantShoot(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who,
                             RouteBuffer *out, int max);
void worldPlotRouteCanShoot(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who,
                            RouteBuffer *out, int max);
void worldPlotRouteCloseTo(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who,
                           RouteBuffer *out, int max);

void *blockAlloc(int size);     // mem.h
// Placement new, as <new> declares it: objects are built in blocks from blockAlloc.
inline void *operator new(unsigned int size, void *place) throw() { return place; }

// The base of every object in the world. 0x4C bytes: the fields below, then the
// vtable pointer at 0x48 (GCC 2 puts it after the members of the first class
// with virtual functions). The member types matter beyond their size: the
// compiler-generated copy constructor (used by clone()) copies member by member,
// and its instruction schedule depends on the types (the two pointers below were
// identified that way).
class GameObject {
public:
    // An array of these, indexed by animation.
    struct resourceMap {
#ifdef PLAYER_RUN                        // playerrun.cpp: the name of an animation
        char *id;
#else
        int id;
#endif
        AnimData *anim;
    };

    ListHead list00;            // 0x00: list memberships (roles not identified yet)
    ListHead list04;            // 0x04
    ListHead list08;            // 0x08
    int flags;                  // 0x0C: bit 1 deletable, bit 5 charmable, bit 14 dying
    Point3 pos;                 // 0x10
    float radius;               // 0x1C
    float height;               // 0x20
    resourceMap *resources;     // 0x24
    char c28;                   // 0x28
    char c29;                   // 0x29
    char **tags;                // 0x2C: "key=value" strings, null-terminated (a pointer, as the clones' copy shows)
    float speedZ;               // 0x30: how fast it rises, in units a second
    char *name;                 // 0x34: the name objectCreateByName gave it (a pointer, as the clones' copy shows)
    short heading;              // 0x38
    float f3C;                  // 0x3C
    float f40;                  // 0x40
    unsigned int seed;          // 0x44: eRand() state

    GameObject();                       // the subclasses' implicit constructors need one; not defined
    GameObject(Point3 pos, resourceMap *res, char **tags);

    // _vt$10GameObject, in order (8-byte entries; 0x00 is the type info)
    virtual ~GameObject();                                              // 0x08
#ifdef GAMEOBJECT_NEW                    // createbyname.cpp
    void *operator new(unsigned int size) throw() { return blockAlloc(size); }
#endif
    void operator delete(void *p) { blockFree(p); }                     // deleting destructors call blockFree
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
    // Retail's GameObject vtable ends here; Creature, Trigger and Projectile each start their own slots at 0x88.

#ifdef GENERICMOVE_INT                   // genericmove.cpp: it returns what was met; as int it changes how item::makeRandomPotion compiles
    int genericMove(Point3 delta, GameObject *other);
#else
    void genericMove(Point3 delta, GameObject *other);
#endif
    unsigned int eRand();
    char *findTagString(char *key, int index);
    int findTagInt(char *key, int def);
    float findTagFloat(char *key, int def);
    void removeTag(char *key);
    void setResource(resourceMap *map);
};


// Unit main/GutChunk; only its size and destructor are known.
#ifdef EVERYFRAME                       // everyframe.cpp
struct FxCreatureState {
    int pad00[2];
    struct Spark {
        int pad0;
        int left;
    } sparks[3];                // 0x08
#else
struct FxCreatureState {
    char pad00[0x20];
#endif
    FxCreatureState() {}
    ~FxCreatureState();
};

// The flashes draw() lays over a creature. A member of its own: the clones copy it apart from FxCreatureState
// (the two block copies take different scratch registers).
struct CreatureFlash {          // all of them fade by themselves (everyFrame)
    float burnTime;             // 0x00 (Creature 0x358): seconds it still burns (fxRunCreatureFire)
    float flashRed;             // 0x04 (0x35C): draw() fades the ambient light towards red/blue with these
    float shockTime;            // 0x08 (0x360): seconds sparks still run over it (fxRunCreatureShock)
    float flashBlue;            // 0x0C (0x364)
    float flashGlow;            // 0x10 (0x368): number of halo sprites drawn (x3)
    float charmTime;            // 0x14 (0x36C): seconds it is still charmed (SpellConvertEnemy, SpellConvertUndead): a violet glow
};

class Creature : public GameObject {
public:
    char miniboss;              // 0x4C
    int f50;                    // 0x50
#ifdef EVERYFRAME                       // everyframe.cpp
    unsigned char f54;          // 0x54
#else
    char f54;                   // 0x54
#endif
    signed char f55;            // 0x55: -1 at construction
    float resist[5];            // 0x58: how much of a blow it is spared: fire, cold, poison, disease, magic (displayResistances); 1 all of it, below 0 it hurts more
    float ambientOffset[4];     // 0x6C: added to the ambient light while drawing
    float glowColor[4];         // 0x7C: of the glow round it: red, green, blue and strength, as far as they have come (fxRunCreatureGlow)
    struct Glow {               // 0x8C: copied as one 16-byte block
        short r;                // 0x8C
        short g;                // 0x8E
        short b;                // 0x90
        short a;                // 0x92
        short r2;               // 0x94
        short g2;               // 0x96: set together with g/b (roles not identified yet)
        short b2;               // 0x98
        short pad;
    } glow;
    char glowType;              // 0x9C
    long long flags64;          // 0xA0
    float turnSpeed;            // 0xA8
    signed char species;        // 0xAC: what it is, for the weapons made against a kind: 0x10 undead, 0x12 bugs ("undeadbonus", "bugzapper" in item::create)
    unsigned char fAD;          // 0xAD
    float moveSpeed;            // 0xB0
    Point2 vel;                 // 0xB4
    short turnRate;             // 0xBC
    float damageTaken;          // 0xC0: total damage received
    float pendingDamage;        // 0xC4: of blows below one point, until they make a whole one
    short statA;                // 0xC8: set by setParameters
    short statB;                // 0xCA: at least statA + 1
    short statC;                // 0xCC
#if defined(DEMON_RUN) || defined(SKELETON_CTOR)    // demonrun.cpp, skeletonctor.cpp
    int fD0;                    // 0xD0: what comes with its blows (the monsters keep a number here)
#else
    GameObject *fD0;            // 0xD0
#endif
    int fD4;                    // 0xD4
    int fD8;                    // 0xD8

    float statD;                // 0xDC
    float speedScale;           // 0xE0
    float bodyOffset;           // 0xE4: its body is drawn this far ahead of `pos` along its heading
    short statE;                // 0xE8
    bool active;                // 0xEC: within activation range
    bool wasActive;             // 0xF0
    int chunkSet;               // 0xF4
    int createdFrame;           // 0xF8: frameNm when the creature was constructed (Generator)
    int glowFrame;              // 0xFC: frameNm of the last glow trigger (draw compares it with frameNm)
    int f100;                   // 0x100

    Point3 routeTarget;         // 0x104: x and y are -1 when unset
    Point3 wanderTarget;        // 0x110
    short turnVel;              // 0x11C
    AnimationState8 animation;   // 0x120 (~Creature destroys its AnimationState base: flag 0, not a member's 2)
    long long activeChunks;     // 0x228
    float hitPoints;            // 0x230
    float maxHitPoints;         // 0x234
    signed char quiet;          // 0x238: no dust particles when set
    signed char frameSlot;      // 0x239: per-creature frame phase for throttled checks
    char processing;            // 0x23A
    short state;                // 0x23C

    ListHead enemies;           // 0x240
    struct RoutePoint {
        int x, y;
    } route[16];                // 0x244
    int routeIndex;             // 0x2C4
    int routeRetryFrame;        // 0x2C8: persue2 re-plans the route when the frame counter passes it
    int routeCount;             // 0x2CC
    Point3 lastPos;             // 0x2D0: where the creature last made progress (steerAndRouteToPosition)
    int lastMoveFrame;          // 0x2DC: frame of that progress
    bool routeSideFlag;         // 0x2E0: set when the straight path was blocked at the last stuck check
    int stuckCheckFrame;        // 0x2E4: next frame at which being stuck is re-evaluated
    int hurtFlags;              // 0x2E8: kinds of damage received
    short hurtDir;              // 0x2EC: direction the last hit came from
    ListHead hurtBy;            // 0x2F0: the attacker
    float slideSpeed;           // 0x2F4: knockback speed left, decays by 2 per call of slideBack
    Point3 steer;               // 0x2F8: wall/object avoidance vector (zero when none)
    int steerSide;              // 0x304: side the creature is sliding round an obstacle (1 = left, 2 = right, 0 = none)
    Point3 home;                // 0x308
    float homeRadius;           // 0x314
    short charmTimer;           // 0x318
    short stateTimer;           // 0x31A
    short confuseTimer;         // 0x31C
    short startHeading;         // 0x31E: heading at construction
    signed char slowPct;        // 0x320
    int stunEnd;                // 0x324
    int stunStart;              // 0x328
    int lastHurtFrame;          // 0x32C
    Point2 vel2;                // 0x330: velocity (x, y), copied as one 8-byte block
    FxCreatureState fx;         // 0x338: destroyed by ~Creature
    CreatureFlash flash;        // 0x358
    short f370, f372, f374, f376;
    ListHead spells;            // 0x378: ~Creature deletes these objects
    int hasDialog;              // 0x37C
    int timers[16];             // 0x380: status effect timers (frames left, 0 = off); 12 does not count down

    virtual void vfn16(Point3 at);                      // 0x88 (runNewStyleSpells calls it with the middle of the weapon)
    virtual void vfn17();                               // 0x90
#ifdef EVERYFRAME                       // everyframe.cpp
    virtual char *vfn18();                              // 0x98: its name for the boss meter
#else
    virtual void vfn18();                               // 0x98
#endif
    virtual int isEnemy(GameObject *other);             // 0xA0: 0 no, 1 or 2 (2: the other is a player-side object)
    virtual void vfn19b();                              // 0xA8
    virtual int turnToFace(int what, Point3 target);    // 0xB0
    virtual void setState(int state);                   // 0xB8
    virtual void vfnC0();                               // 0xC0: called after the load of a dead creature
    virtual void vfnC8();                               // 0xC8: called after the load of the common fields

    Creature();
    ~Creature();
    Creature(Point3 pos, short heading, resourceMap *res, float hp, char **tags);
    GameObject *firstEnemy() { return (GameObject *)enemies.first->object; }
    void initMiniboss();
    void msg_hurt(float damage, GameObject *from, int kind);
    GameObject *clone();
    const char *getMinibossName();
#ifdef PLAYER_MOVE               // player.cpp: it returns what was met
    int move(Point3 delta);
#else
    void move(Point3 delta);
#endif
    int bExitStatePersueIdle();
    void charm(int duration);
    virtual void stun(int duration);            // vtable slot 0xD0
    virtual void confuse(int duration);         // 0xD8
    virtual int getSkillRank(int skill);        // 0xE0
    void death();
    int enemyInZone(float radius, short zone);
    int objectInZone(GameObject *o, float radius, short zone);
    int pointInZone(Point3 p, float minR, float maxR, short dir, short zone);
    int turnToFaceEnemy();
    int setStateProcessing(int *state);
    int bFarFromHome();
    Point3 getCurrentRoutePoint();
    void resetRouting();
    void msg_route(int restart);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    void msg_collisionWorld(Point3 where);
    void msg_collision(GameObject *other);
    void msg_moveCollision(GameObject **others);
    void setAnimEventFlags(int anim, float t0, int f0, float t1, int f1, float t2, int f2, float t3, int f3);
    void setAnimEventFlagsResMap(resourceMap *map, int anim, float t0, int f0, float t1, int f1, float t2,
                                 int f2, float t3, int f3);
    int steerAndRouteToPosition(Point3 target);
    int steerAndRouteToEnemy();
    int smartWander();
    Point3 getSmartRandomDestination(int range);
    void updateEnemy();
    void persue2(GameObject *target, float unused, float reach, float shootRadius);
    void msg_trigger(int id);
    void setActiveChunks();
    void addSpell(Spell *spell);
    void runSpells(Point3 p);
    int objectActivationCheck(int range);
    Spell *checkIfSpellIsRunning(const type_info &t);
    void terminateSpell(const type_info &t);
    void runStandardGlow();
    int creatureAdvanceAnimation(float dt);
    GameObject *ISeeDeadPeople(float radius);
    void msg_poke(int who);
    int msg_getPokeName(unsigned short *buf, int who);
    float pathIsClear(Point3 from, short ang, float dist);
    int enemyInZone2(float minR, float maxR, short dir, short zone, float lead, int los);
    int objectIsCrowded(GameObject *o, float zoneRadius, float step, int strict);
    _drawRecord *draw(_modelHeader *model, _texture *texture, _modelHeader *extra);
    void plotRoute(Point3 target, float closeRadius, float shootRadius, int mode);
    int produceMeleeDamage(float reach, int minDamage, int maxDamage, int kind, int flagsArg,
                           item::description *weapon);
    void produceGeneralDamage(float minR, float maxR, short dir, short zone, int minDamage, int maxDamage, int kind,
                             int flagsArg, item::description *weapon);
    GameObject *alternateEnemyInZone(float minR, float maxR, short dir, short zone);
    float pathIsClearForRadius(Point3 from, float lateral, short ang, float radius);
    int steerToPosition(Point3 target);
    int msg_load(char *buf);
    int msg_save(char *buf);
    void slideBack(float dt);
    void newDamageHandler(_modelHeader *model);
    int everyFrame(_modelHeader *model);
    int move2(Point3 delta);
    void flee2(GameObject *from);
    short findClearPath(Point3 from, short ang, char dir, float scale);
    int findEnemyLeadPosition(float speed, Point3 *out);
    short creatureFindLeadYaw(GameObject *target, float speed);
    void finishConstruction();
    void setParameters(float hpScale, float p1, float p2, float p3, float p4, int rollHp);
    int getNextRoutePoint(Point3 *out, Point3 target, float closeRadius, float shootRadius, int mode);
    void creatureSlamEffect(Creature *other, int anim);
    void dropTreasure(Point3 pos, int angle, float p0, float p1, float p2, float p3, float p4, float p5, char *kind);
};

// An object that stands for another one: with flag 0x80 its 0x4C field is the node of the real target.
class LinkedObject : public GameObject {
public:
    ListNode *link;             // 0x4C
};


#include "webstrand.h"

// Monster subclasses; only declared so typeid() can name them.
class AntQueen : public Creature {
public:
    char f3C0;
    int f3C4;                   // 0x3C4: cleared as the one-shot states start
    char f3C8;
    int f3CC;                   // 0x3CC
    int f3D0;                   // 0x3D0: frame at which the next evade is due
    float f3D4;                 // 0x3D4: speed of the turn lean
    float f3D8;                 // 0x3D8: the turn lean, following the turn velocity like a spring
    short f3DC;                 // 0x3DC: how far its drawing is turned
    AntQueen(Point3 pos, short h, char **tags);
    GameObject *clone();
    void msg_draw();
    void addTurnAnimation();
    void subTurnAnimation();
    void msg_trigger(int id);
    void msg_hurt(float damage, GameObject *from, int kind);
    void loseBodyPart(int part);
    Point3 findEvadeDestination();
    void setState(int newState);
#ifdef ANTQUEEN_RUN  // antqueenrun.cpp
    void msg_run();
#endif
};
class Arenabeast : public Creature {
public:
    int f3C0;                   // 0x3C0: the state it was last asked to go to
    int f3C4;                   // 0x3C4
#ifdef ARENABEAST_RUN
    int f3C8;                   // 0x3C8
#else
    ListHead *f3C8;             // 0x3C8
#endif
    int f3CC;                   // 0x3CC
    Arenabeast(Point3 pos, short h, char **tags);
    void msg_draw();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
    void setState(int newState);
    void msg_moveCollision(GameObject **others);
#ifdef ARENABEAST_RUN  // arenabeastrun.cpp
    void msg_run();
#endif
};
class CloudGiant : public Creature {
public:
#ifdef CLOUDGIANT_RUN            // cloudgiantrun.cpp
    int f3C0;                   // 0x3C0: when it may cast again
    char f3C4;                  // 0x3C4: it breathes
    int f3C8;                   // 0x3C8: until when
    int f3CC;
    int phase;                  // 0x3D0
    int angry;                  // 0x3D4: picks the other set of animations in some states
    int showCloud;              // 0x3D8: drawn with its second model (the cloud under it) while set
    fxWeaponState cloudState;   // 0x3DC
    item::description d420;     // 0x420
    fxWeaponState swordState;   // 0x468
    item::description attack;   // 0x4A8: the effects of its attacks
    int f4F0;                   // 0x4F0: its lightning flies
    Point3 f4F4;                // 0x4F4: from here
    Point3 f500;                // 0x500: to here
    Point3 f50C;                // 0x50C: its way in a frame
    int f518;                   // 0x518: the lightning
    int sound;                  // 0x51C: the sequence playing (-1 when none)
#else
    char pad3C0[0x3C4 - 0x3C0];
    char f3C4;                  // 0x3C4
    char pad3C5[3];
    int f3C8;                   // 0x3C8
    char pad3CC[4];
    int phase;                  // 0x3D0
    int angry;                  // 0x3D4: picks the other set of animations in some states
    int showCloud;              // 0x3D8: drawn with its second model (the cloud under it) while set
    char pad3DC[0x420 - 0x3DC];
    item::description d420;     // 0x420
    char pad468[0x4A8 - 0x468];
    item::description attack;   // 0x4A8: the effects of its attacks
    char pad4F0[0x518 - 0x4F0];
    int f518;                   // 0x518
    int sound;                  // 0x51C: the sequence playing (-1 when none)
#endif
    CloudGiant(Point3 pos, short h, char **tags, char *name);
    void setState(int toState);
    void msg_draw();
    void msg_trigger(int id);
    void msg_hurt(float damage, GameObject *from, int kind);
    int msg_load(char *buf);
    int msg_save(char *buf);
#ifdef CLOUDGIANT_RUN
    void msg_run();
#endif
};
class Innoruuk : public Creature {
public:
    void updateEnemy();
    int hasHammer;              // 0x3C0: while set, its second model is drawn on it
    int dropsHammer;            // 0x3C4: the running animation makes him lose it
    int shocking;               // 0x3C8: shock lines run over him
    int f3CC;                   // 0x3CC
    int hammerGlows;            // 0x3D0
    int f3D4;                   // 0x3D4
    int invulnerable;           // 0x3D8: its tag; the boss meter follows him while this is zero
    ListHead droppedHammer;     // 0x3DC: the Prop that lies on the floor
    int nextBall;               // 0x3E0: no ball of hate before this frame
    int summonFrame;            // 0x3E4: he calls the hammer back after this frame
    int deathFrame;             // 0x3E8: the frame it died in
    int ringRadius;             // 0x3EC: of the ring of his death
#ifdef INNORUUK_RUN
    int trail;                  // 0x3F0
    int f3F4;
#else
    char pad3F0[0x3F8 - 0x3F0];
#endif
    Light light;                // 0x3F8
#ifdef INNORUUK_RUN
    float lightReach;           // 0x434: how far the light of his hammer reaches
    fxWeaponState hammer;       // 0x438
#else
    int lightReach;             // 0x434
    char pad438[0x478 - 0x438];
#endif
    item::description attack;   // 0x478: its pad18 is the ambient light offset of the second model
    int voice;                  // 0x4C0: the sound it plays
    void msg_draw();
    void msg_trigger(int id);
    void msg_hurt(float damage, GameObject *from, int kind);
    void deathEffect(GameObject *o, _modelHeader *model, AnimationState *anim, Point3 at, short heading, float scale,
                     float push);
    Innoruuk(Point3 pos, short h, char **tags);
    void setState(int newState);
#ifdef INNORUUK_RUN  // innoruukrun.cpp
    void msg_run();
#endif
};
struct Matrix34;
class Minion : public Creature {
public:
    ListHead f3C0;              // 0x3C0
    int hasWeapon;              // 0x3C4: draws attachment 0xAC of its model (resource 21, its texture 22)
    ListHead f3C8;              // 0x3C8
    int f3CC;                   // 0x3CC: the state of the last one-shot
    int f3D0;                   // 0x3D0
    int f3D4;                   // 0x3D4
#ifdef MINION_RUN
    int f3D8;                   // 0x3D8: a frame
#else
    float f3D8;                 // 0x3D8
#endif
    Minion(Point3 pos, short heading, char **tags);
    void setState(int s);
    void msg_draw();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
    void getSoulAttachMatrix(Matrix34 *out);    // the matrix of the attachment point that carries its soul
#ifdef MINION_RUN  // minionrun.cpp
    void msg_run();
#endif
};
class SuperOrc : public Creature {
public:
    float f3C0;                  // 0x3C0
    bool f3C4;                  // 0x3C4
    int f3C8;                   // 0x3C8
    fxWeaponState fxState;      // 0x3CC: the weapon effect
    item::description attack;   // 0x410
    SuperOrc(Point3 pos, short h, char **tags);
    GameObject *clone();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
    void msg_draw();
    void setState(int newState);
    void superorcSlamEffect(Creature *other, int anim);
#ifdef SUPERORC_RUN  // superorcrun.cpp
    void msg_run();
#endif
};
class MummyKing : public Creature {
public:
    MummyKing(Point3 pos, short heading, char **tags);
    int bSpawnSnake();
    int bSpawnMummy();
    void msg_draw();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
    void setState(int newState);
    int weapon;                 // 0x3C0: the resource of its attachment, 0 when it has none
    char pad3C4[0x408 - 0x3C4];
    item::description attack;   // 0x408
    int f450;                   // 0x450
    ListHead f454[4];           // 0x454
    ListHead f464;              // 0x464
    int f468;                   // 0x468
    int f46C;                   // 0x46C
    ListHead f470[4];           // 0x470
#ifdef MUMMYKING_RUN             // mummykingrun.cpp
    int f480;                   // 0x480: the frame from when it may vanish again
    int f484;                   // 0x484: it has vanished (state 17)
    char f488;                  // 0x488: its next blow is cold, else fire
    void msg_run();
#endif
};
class SpiderQueen : public Creature {
public:
    bool f3C0;
    int mode;                   // 0x3C4: 0x10 and 0x11 are the modes it cannot grab in
    Web web;                    // 0x3C8
    int f404[8];
    SpiderQueen(Point3 pos, short h, char **tags);
#if defined(NONMATCHING) && !defined(SPIDERQUEEN_STATE)
    void setState(int newState);
#endif
    GameObject *clone();
    void msg_draw();
    void msg_trigger(int id);
    int canGrab();
    void msg_hurt(float damage, GameObject *from, int kind);
#ifdef SPIDERQUEEN_RUN  // spiderqueenrun.cpp
    void msg_run();
#endif
#ifdef SPIDERQUEEN_STATE         // spiderqueenstate.cpp
    void setState(int newState);
#endif
};
class Nightmare;
class UndeadKnight : public Creature {
public:
    ListHead horse;             // 0x3C0: the Nightmare it rides (setHorse)
    ListHead f3C4;              // 0x3C4
    int hasWeapon;              // 0x3C8: draws attachment 0xB4 of its model
    fxWeaponState fxState;      // 0x3CC: the weapon effect
    item::description attack;   // 0x410
    int hasShield;            // 0x458: draws attachment 0xC4
    void setHorse(Nightmare *horse);
    UndeadKnight(Point3, short, char **);
    void setState(int newState);
    GameObject *clone();
#ifdef UNDEADKNIGHT_RUN          // undeadknightrun.cpp
    void msg_run();
#endif
    void msg_draw();
    void msg_hurt(float damage, GameObject *from, int kind);
    void msg_trigger(int id);
};
class VampireLord : public Creature {
public:
    bool f3C0;                  // 0x3C0
    bool hasCustomModel;        // 0x3C4
    bool f3C8;                  // 0x3C8
    bool f3CC;                  // 0x3CC
    int f3D0;                   // 0x3D0
    int f3D4;                   // 0x3D4
    int f3D8;                   // 0x3D8
    int f3DC;                   // 0x3DC
    float f3E0;                  // 0x3E0
    Point3 f3E4;                // 0x3E4
    bool enraged;               // 0x3F0: set once it went into state 0x15
    bool f3F4;                  // 0x3F4
    int f3F8;                   // 0x3F8
    bool f3FC;                  // 0x3FC
    int f400;                   // 0x400
    ListHead f404;              // 0x404
    fxWeaponState fxState;      // 0x408: the weapon effect
    item::description attack;   // 0x448
    _modelHeader *getModel();
    void msg_draw();
    VampireLord(Point3 at, short h, char **tags);
    void setState(int newState);
#if defined(NONMATCHING) || defined(VAMPIRELORD_RUN)     // vampirelordtrigger.cpp
    void msg_trigger(int id);
#endif
    void msg_hurt(float damage, GameObject *from, int kind);
    void convertToBat();
    void convertToLord();
    GameObject *clone();
#ifdef VAMPIRELORD_RUN  // vampirelordrun.cpp
    void msg_run();
#endif
};

int isBoss(GameObject *o);
inline float sqrtf(float x) { return __builtin_sqrtf(x); }
inline float fabsf(float x) { return __builtin_fabsf(x); }
inline Point3 pointSub(const Point3 &a, const Point3 &b)
{
    Point3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
inline float dist2D(const Point3 *a, const Point3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    return sqrtf(dx * dx + dy * dy);
}
inline float distSq(const Point3 *a, const Point3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}
#if defined(SKELETON_RUN) || defined(IATAN2_SHORT)
short iatan2(float y, float x);     // as iatan2.cpp defines it
#else
int iatan2(float y, float x);
#endif
float icos(int a);
float isin(int a);
float ef1Noise(int seed);
extern int frameNm;
void lightSetPrimaryDirectional(Point3 dir, short *color);
void lightSetSecondaryDirectional(Point3 dir, short *color);
void setDirLight(short az, short el, short r, short g, short b, float flicker, bool secondary);
float worldHitscan(_worldHeader *w, Point3 from, Point3 to, float radius, int mask);
Point3 objectFindEmptySpot(Point3 near, int radius, int step, char *found);
float worldHitscanWithObjects(_worldHeader *w, Point3 from, Point3 to, float radius, GameObject *who,
                              GameObject **hit, int mask, int flags);

void creatureGetParams();
int objectActiveProcessing(GameObject *o, int wasActive, int range);void animResetFramestates(AnimationState *a);
void sleepMonster(GameObject *o);
void wakeMonster(GameObject *o);
void objectIterateRunLists(void (*f)(GameObject *));

namespace creature {
    void sleepMonsters();
    void wakeMonsters();
    int numInRegion(Point3 p, float r);
}
int scriptStart(char *name);
void animSetToEnd(AnimationState *a);
void objectAddToDeleteList(GameObject *o);

long long modelGetActiveChunks(_modelHeader *m, int set);
int DLG_SetMutex();

extern int nmPlayers;
extern char netNetworkMode;
int netPlayerIsConnected(int i);

void modelGetBoundingBox(_modelHeader *m, long what, int *minX, int *minY, int *minZ, int *maxX, int *maxY,
                         int *maxZ);int gameAttackResolver(GameObject *victim, GameObject *attacker, float minDamage, float maxDamage, int kind,
                       int a, int b, int flagsArg, item::description *weapon, bool c);
struct ParticleDef;
extern ParticleDef fxDust;
extern ParticleDef slamParticle asm("slamParticle_004E20D0");  // static in the unit; its initialiser is not decompiled yet
struct Matrix33;
#ifndef MATRIX34_DEFINED
#define MATRIX34_DEFINED
struct Matrix34 {
    float m[12];
};
#endif
struct FxCreatureState;
struct _drawRecord;
extern _texture *haloTexture1;
extern _texture *haloTexture2;
extern _texture *haloTexture7;
extern _texture *haloTexture8;
void P_FaceSprite(Point3 at, float size, float spin, int r, int g, int b, int a, _texture *tex, short blend,
                  int mode);
void fxRunCreatureGlow(GameObject *o, _modelHeader *m, AnimationState *a, Point3 at, short heading,
                       FxCreatureState *state, float f0, float f1, float f2, short *c0, short *c1, int mode,
                       float scale, int flags);
void lightSetAmbientOffset(short *offset);
void lightSetColorScale(float r, float g, float b);
void lightSetAmbientColor(short *color);
void lightResetOptionalParams();
void matMakeTransYawScale(Matrix34 *m, Point3 at, short yaw, float scale);
_drawRecord *modelDrawShadow(_modelHeader *m, int a, Matrix34 *mat, AnimationState *st, char c);
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
              unsigned long flags, _drawRecord *rec, int b);
extern "C" int sscanf(const char *s, const char *fmt, ...);
int gameIsPaused();
int modelGetNmShadowPoints(_modelHeader *m);
void modelGetShadowPos(_modelHeader *m, AnimationState *a, Point3 at, short heading, int index, Point3 *out,
                       float *outF, Matrix33 *outM, float scale);
extern int levelFlags;
void addEffect(int kind, Point3 at);
void P_AddParticle(ParticleDef *def, Point3 *at, Point3 *vel, float life);
Point3 wallAndObjectSteering(Creature *c, float reach, float side, GameObject *ignore);
const char *objectSaveGetFromStringPool(int id);
int objectSaveAddToStringPool(const char *s);
void objectRemoveFromRunList(GameObject *o);
void animInitState(AnimationState *a);
void animAdd(AnimationState *a, struct AnimationHeader *h, int mode);void RandomTeleportSpell(GameObject *obj, Point3 *lookAt, float dist);
void objectUpdateInGrid(GameObject *o);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
float worldFindStandHeight(_worldHeader *w, Point3 p, float radius);
int worldPerturbWater(_worldHeader *w, Point3 at, float radius, float strength);
int worldCheckForWater(_worldHeader *w, Point3 at, float radius, float *depth);
int objectMoveWithWorldCollision(Point3 *pos, Point3 delta, float radius, int mode, Point3 *hit);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
int soundPlaySequence(struct AnimationHeader *h, GameObject *at, float volume);     // returns the sequence's id
void *lumpFindResource(char *lump, char *name);
extern "C" int sprintf(char *buf, const char *fmt, ...);
void animSetToEndFullyBlended(AnimationState *a);

#endif
