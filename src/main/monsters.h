// Simple monster classes (main/Mermaid, main/Nightmare, main/SeaMonster): only the members decompiled so far.
#ifndef MONSTERS_H
#define MONSTERS_H

#include "creature.h"
#include "gameobject.h"
#include "webstrand.h"

class Mermaid : public Creature {
public:
    void msg_draw();
    void msg_run();
    void setState(int toState);
    Mermaid(Point3 pos, short h, char **tags);
};

class Nightmare : public Creature {
public:
    Nightmare(Point3 pos, short heading, char **tags);
    ListHead f3C0;              // 0x3C0: the creature that is put back to
    void msg_draw();
    void msg_run();
    void setState(int toState);
    int turnToFace(int what, Point3 target);
};

// The monster classes below carry `padXXX` where their own fields (from 0x3C0, sizes from the clone() allocations) are
// not laid out yet; the clone() drafts in gameobject.cpp need the sizes.
class Ghoul : public Creature {
public:
    int f3C0;                   // 0x3C0: next frame the alert call may be made
    short f3C4;                 // 0x3C4: chosen strafe direction
    int f3C8;                   // 0x3C8
    char pad3CC[0x3D0 - 0x3CC];
    void msg_draw();
    GameObject *clone();
    void setState(int newState);
#ifdef NONMATCHING
    void msg_run();
#endif
    void loseBodyPart(int part);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    Ghoul(Point3 pos, short heading, int blue, char **tags);
};

class BlackWidow : public Creature {
public:
#ifdef NONMATCHING
    int f3C0;
    int pad3C4[2];
    int f3CC;
#else
    char pad3C0[0x3D0 - sizeof(Creature)];
#endif
    Web web;                    // 0x3D0
    int pad40C;
#ifdef NONMATCHING
    BlackWidow(Point3 pos, short h, char **tags, char *name);
    void setState(int newState);
#endif
    void msg_draw();
    GameObject *clone();
    void loseBodyPart(int part);
};

class Vampire : public Creature {
public:
    Vampire(Point3, short, char **);
    void msg_draw();
    void msg_run();
    void setState(int newState);
    GameObject *clone();
};

class Ant: public Creature {
public:
    signed char variant;        // 0x3C0: draws its second texture when set
    char pad3C1[0x3C4 - 0x3C1];
    int f3C4;                   // 0x3C4
    signed char kind;           // 0x3C8: 1 and 2 are the glowing kinds
    char pad3C9[0x3CC - 0x3C9];
    int f3CC;                   // 0x3CC
    int f3D0;                   // 0x3D0
    int f3D4;                   // 0x3D4
    char pad3D8[0x3E0 - 0x3D8];
    Ant(Point3 pos, short h, char **tags, char *name, char type);
    GameObject *clone();
    void msg_draw();
    int msg_load(char *buf);
    void setState(int newState);
    void loseBodyPart(int part);
};

class AntWave : public Creature {
public:
    char pad3C0[0x3D0 - sizeof(Creature)];
    AntWave(GameObject *owner, Point3 pos, short h, int duration);
    ~AntWave();
    GameObject *clone();
    void msg_run();
    void msg_draw();
};

class Badger : public Creature {
public:
    int f3C0;                   // 0x3C0: cleared by the one-shot states
    char variant;               // 0x3C4: 1 is the small kind
    char pad3C5[0x3C8 - 0x3C5];
    Badger(Point3 pos, short heading, char **tags, int variant);
    GameObject *clone();
    void msg_draw();
    void msg_run();
    void setState(int newState);
};

struct gameLinePathState {      // 0x38 bytes: where the path a critter follows has got to
    char pad00[0x14];
    int f14;                    // 0x14: non-zero when the critter has a path
    char pad18[0x38 - 0x18];
};
void gameLineInitPathState(gameLinePathState *s, char *path, Point3 *start);

class Critter : public Creature {
public:
    gameLinePathState path;     // 0x3C0
    float f3F8;                 // 0x3F8: from the "turnSpeed" tag (1.0 without one)
    int f3FC;                   // 0x3FC: frames added to the wake-up time of state 1
    int f400;                   // 0x400: ... of state 0
    int f404;                   // 0x404: ... of the animation timer of states 0 and 13
    int f408;                   // 0x408: the frame at which the animation timer runs out
    _modelHeader *model;        // 0x40C
    _texture *texture;          // 0x410
    AnimationHeader *anim414;   // 0x414: the animation of states 0 and 13
    AnimationHeader *anim418;   // 0x418
    AnimationHeader *anim41C;   // 0x41C
    AnimationHeader *anim420;   // 0x420: the idle animation (state 12)
    AnimationHeader *anim424;   // 0x424
    int f3CC;                   // 0x428: set while it may attack what touches it (named like Gnome's field: see LavaMonster)
    AnimationHeader *anim42C;   // 0x42C
    AnimationHeader *anim430;   // 0x430
    int f434;                   // 0x434
    float lift;                 // 0x438: how far above the ground it is drawn (a dying critter rises)
    int f43C;                   // 0x43C
    Critter(char *name, Point3 pos, short heading, char **tags);
    GameObject *clone();
    void msg_collision(GameObject *other);
    void msg_draw();
    void setState(int newState);
    void specificInit(char *name, char *lump);
};

class FemaleDarkElf : public Creature {
public:
    signed char f3C0;           // 0x3C0: saved with the elf
    char pad3C1[3];
    int f3C4;                   // 0x3C4: saved with the elf
    char fxState[0x408 - 0x3C8];    // 0x3C8: fxWeaponState of the weapon effect
    item::description attack;   // 0x408: the effects of its attacks
    int f450;                   // 0x450: saved with the elf
    char pad454[4];
    GameObject *clone();        // first: the key function (gameobject.cpp emits the vtable, _$_ and __tf)
    int isEnemy(GameObject *other);
    void initType(bool flag);
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    void msg_draw();
    FemaleDarkElf(Point3 pos, short heading, char **tags, char *kind);
    void setState(int newState);
};

class FireBeetle : public Creature {
public:
#ifdef NONMATCHING
    char pad3C0[0x3C8 - sizeof(Creature)];
    int hovering;               // 0x3C8: (FireFly) 1 while it circles a point beside its position, 0 while it wanders
    int hoverTimer;             // 0x3CC: stunStart value at which it switches between the two
    Point3 hoverTarget;         // 0x3D0
    char pad3DC[0x3E0 - 0x3DC];
    item::description attack;   // 0x3E0
#else
    char pad3C0[0x428 - sizeof(Creature)];
#endif
    GameObject *clone();
    void msg_draw();
    void loseBodyPart(int part);
    void msg_moveCollision(GameObject **others);
#ifdef NONMATCHING
    void setState(int newState);
    void msg_run();
    FireBeetle(Point3 at, short h, char **tags, int a);
#endif
};

#ifdef NONMATCHING
class FireFly : public FireBeetle {
public:
    Light light;                // 0x428
    Point3 homePos;             // 0x458: copy of pos, taken every run
    char pad464[4];
    GameObject *clone();
    void msg_draw();
    void msg_run();
    FireFly(Point3 at, short h, char **tags);
};
#else
class FireFly : public Creature {
public:
    char pad3C0[0x428 - sizeof(Creature)];
    Light light;                // 0x428
    char pad458[0x468 - 0x458];
    GameObject *clone();
    void msg_draw();
};
#endif

class Froglock : public Creature {
public:
    int f3C0;                   // 0x3C0: saved with the creature, cleared when its state is 10
    char fxState[0x408 - 0x3C4];    // 0x3C4: fxWeaponState of the weapon effect
    item::description attack;   // 0x408: the effects of its attacks
    char f450;
    char f451;
    char f452;
    char pad453[0x458 - 0x453];
    void msg_draw();
    GameObject *clone();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void setState(int newState);
    void initAttackVariant();
    int bCrossingWater();
    Froglock(Point3 pos, short heading, char **tags, char *name);
};

class Gnome : public Creature {
public:
    int f3C0;
    int f3C4;
    ListHead list3C8;           // 0x3C8: destroyed by ~Gnome
    int f3CC;
    GameObject *clone();
    void msg_moveCollision(GameObject **others);
    void msg_collision(GameObject *other);
    void initType();
    void setState(int newState);
    void msg_run();
    void msg_draw();
#ifdef NONMATCHING
    Gnome(Point3 pos, short h, char **tags, char *name);
#endif
};

class GnomeNavigator : public Creature {
public:
    void msg_draw();
    void msg_run();
    void setState(int newState);
    GnomeNavigator(Point3 pos, short h, char **tags);
};

class LavaMonster : public Creature {
public:
    int f3C0;                   // 0x3C0: draws its second model (the lava on its back) while set
    int f3C4;
    float f3C8;                 // 0x3C8: how bright it is drawn
    int f3CC;
    item::description attack;   // 0x3D0: the effects of its attacks
    int f418;                   // 0x418: 1 for the "lb_block" variant
    int f41C;                   // 0x41C: which death animation was picked
    GameObject *clone();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_draw();
    _texture *getTexture();
#ifdef NONMATCHING
    LavaMonster(Point3 pos, short heading, char **tags, char *name);
    _modelHeader *getModel();
    void setState(int newState);
#endif
};

class Skeleton : public Creature {
public:
    ListHead f3C0;              // 0x3C0
    ListHead f3C4;              // 0x3C4
    int f3C8;                   // 0x3C8: saved with the skeleton
    signed char f3CC;           // 0x3CC: 1 or 2, a side of the fight
    char pad3CD[0x3D0 - 0x3CD];
    int f3D0;                   // 0x3D0: saved with the skeleton
    char fxState[0x418 - 0x3D4];    // 0x3D4: fxWeaponState of the weapon effect
    item::description attack;   // 0x418: the effects of its attacks
    int f460;                   // 0x460: saved with the skeleton
    int f464;                   // 0x464
    int msg_save(char *buf);    // the key function: it keeps __tf8Skeleton in skeleton.cpp (msg_draw is in skeletondraw.cpp)
    void msg_draw();
    int msg_load(char *buf);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    int isEnemy(GameObject *other);
    void initType(bool flag);
    void msg_hurt(float damage, GameObject *from, int kind);
    GameObject *clone();
#ifdef NONMATCHING
    int bIsCircular(Skeleton *a, Skeleton *b);
    void findLeader();
    void followLeader();
#endif
    void dropItem(int which);
    void setState(int newState);
};

class Skelight : public Creature {
public:
    int f3C0;                   // 0x3C0: set while it carries its sword
    char pad3C4[0x3C8 - 0x3C4];
    char fxState[0x408 - 0x3C8];    // 0x3C8: fxWeaponState of the weapon effect
    item::description attack;   // 0x408: the effects of its attacks
    int f450;                   // 0x450: saved, and the difficulty its parameters are set with
    char pad454[0x458 - 0x454];
    void msg_draw();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void initWeapon();
#ifdef NONMATCHING
    Skelight(Point3 at, short h, char **tags, char flag, int difficulty);
#endif
    void msg_run();
    void setState(int newState);
    void dropItem(int which);
    GameObject *clone();
};

class Spider: public Creature {
public:
    int kind;                   // 0x3C0: 1 and 2 are the other two skins
    char pad3C4[0x3C8 - 0x3C4];
#ifdef NONMATCHING
    Spider(Point3 pos, short h, char **tags);
#endif
    void msg_run();
    GameObject *clone();
    void msg_draw();
    virtual void vfnD0();
    virtual void vfnD8();
    virtual void vfnE0();
    virtual float vfnE8();      // 0xE8: the speed it walks at
    virtual float vfnF0();      // 0xF0: the speed it runs at
    void setState(int newState);
};

class CdEyeball : public Creature {
public:
    short f3C0;                 // 0x3C0: from the "pitch" tag
    unsigned short f3C2;        // 0x3C2: the heading it rests at
    char pad3C4[4];
    CdEyeball(Point3 pos, short heading, char **tags);
    GameObject *clone();
    void msg_run();
    void msg_draw();
};

class Teleporter : public Creature {
public:
    Teleporter(Point3 pos, short heading, char **tags);
    GameObject *clone();
    void msg_run();
};

class Cthulu : public Creature {
public:
    int f3C0;                   // 0x3C0
    int f3C4;                   // 0x3C4
    int f3C8;                   // 0x3C8
    int f3CC;                   // 0x3CC
    Cthulu(Point3 pos, short heading, char **tags);
    void setState(int newState);
    void msg_draw();
    void msg_moveCollision(GameObject **);
};

class SeaMonster : public Creature {
public:
    int f3C0;                   // 0x3C0: set once the boss music has been started
    void msg_draw();
    void initMiniboss();
    const char *getMinibossName();
    void setState(int newState);
    void msg_run();
    SeaMonster(Point3 pos, short h, char **tags);
};

class WoodElfSoldier : public Creature {
public:
    ListHead f3C0;              // 0x3C0
    int variant;                // 0x3C4: 0 and 1 (a commander) get their own chunk set, 3 the last one
    int f3C8;                   // 0x3C8
#ifdef NONMATCHING
    WoodElfSoldier(Point3 pos, short h, char **tags, char *name);
#endif
    Point3 arrowPos;            // 0x3CC
    short arrowYaw;             // 0x3D8
    char pad3DA[0x3DC - 0x3DA];
    int arrowActive;            // 0x3DC
    static ListHead m_commanderList[10];
    void moveArrow();
    void initType();
    void addCommander();
    void deleteCommander();
#ifdef NONMATCHING
    int bNextToEdge();
    void TurnToFaceEdge();
    void setState(int newState);
#endif
    void dropItem(int which);
    void msg_trigger(int id);
    WoodElfSoldier *findCommander();
    int joinCommander();
    void leaveCommander();
    void msg_draw();
    void drawArrow();
    GameObject *clone();
};

class Scorpion : public Creature {
public:
    char pad4D[0x3C0 - sizeof(Creature)];
    signed char variant;        // 0x3C0
    Scorpion(Point3 pos, short h, char **tags);
    void setState(int newState);
    void msg_run();
    void msg_draw();
    GameObject *clone();
    void loseBodyPart(int part);
};

void modelSetShadowScale(float f);
void modelSetShadowBrightness(float f);
void modelResetOptionalParams();

class Cyclops : public Creature {
public:
    int f3C0;                   // 0x3C0: when its state 16 ends
    char pad3C4[0x3C8 - sizeof(Creature) - 4];
    Cyclops(Point3 pos, short h, char **tags, int kind);
    void msg_draw();
    void initMiniboss();
    const char *getMinibossName();
    void dropItem(int which);
    void generateDust(Point3 at);
    void setState(int newState);
    GameObject *clone();
    int msg_load(char *buf);
};

class Wraith : public Creature {
public:
    signed char fade;           // 0x3C0: how faded out it is (0x62 and over: not drawn)
    char pad3C1[3];
    int f3C4;                   // 0x3C4: a timer, set when it attacks
    ListHead list3C8;           // 0x3C8
    char pad3CC[0x3D0 - 0x3CC];
    Wraith(Point3 pos, short h, char **tags);
    static int s_wraithCount;
    static ListNode *s_rWraithList[];
    void initMiniboss();
    const char *getMinibossName();
    GameObject *clone();
    int isEnemy(GameObject *other);
    void msg_draw();
    void setState(int newState);
};

class MaleDarkElf : public Creature {
public:
    signed char f3C0;           // 0x3C0: saved with the elf
    char pad3C1[3];
    int f3C4;                   // 0x3C4: saved with the elf
    int f3C8;                   // 0x3C8: saved with the elf
    char fxState[0x410 - 0x3CC];    // 0x3CC: fxWeaponState of the weapon effect
    item::description attack;   // 0x410: the effects of its attacks
    int f458;                   // 0x458: saved with the elf, passed to initType
    char pad45C[4];
    MaleDarkElf(Point3 pos, short heading, char **tags, char *kind);
    GameObject *clone();        // first: the key function (gameobject.cpp emits the vtable, _$_ and __tf)
    int isEnemy(GameObject *other);
    void initType(bool flag);
    void setState(int newState);
    void msg_draw();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    void initMiniboss();
    const char *getMinibossName();
};

class Orc : public Creature {
public:
    char pad3C0[0x3CC - 0x3C0];
    int f3CC;                   // 0x3CC: saved with the orc
    char fxState[0x410 - 0x3D0];    // 0x3D0: fxWeaponState of the weapon effect
    item::description attack;   // 0x410: the effects of its attacks
    int f458;                   // 0x458: saved with the orc, passed to initType
    int f45C;                   // 0x45C: saved with the orc
    char pad460[0x464 - 0x460];
    int f464;                   // 0x464: cleared when it loads in state 10
    ListHead list468;           // 0x468: destroyed with the orc
    char pad46C[0x470 - 0x46C];
    resourceMap *gear;          // 0x470: the weapon and shield models
    char pad474[0x478 - 0x474];
    void msg_draw();
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    int msg_save(char *buf);
    int msg_load(char *buf);
    int isEnemy(GameObject *other);
    void initType(bool flag);
    Orc *findCommander();
    int joinCommander();
    void deleteCommander();
    void setWeapon();
    void dropItem(int which);
    void leaveCommander();
    static ListHead m_commanderList[20];
#ifdef NONMATCHING
    void addCommander();
    void setState(int newState);
    int commanderValid();
    void msg_run();
    Orc(Point3 at, short h, char **tags, char *kind, char variant);
#endif
    void initMiniboss();
    const char *getMinibossName();
    GameObject *clone();
};

class Goblin : public Creature {
public:
    char pad3C0[0x3CC - 0x3C0];
    int f3CC;                   // 0x3CC: saved with the goblin
    char pad3D0[0x3D8 - 0x3D0];
    ListHead f3D8;              // 0x3D8: destroyed with the goblin
    int f3DC;                   // 0x3DC: saved with the goblin
    int f3E0;                   // 0x3E0: saved with the goblin
    int f3E4;                   // 0x3E4: cleared when it loads in state 10
    char fxState[0x428 - 0x3E8];    // 0x3E8: fxWeaponState of the weapon effect
    item::description attack;   // 0x428: the effects of its attacks
    char pad470[0x478 - 0x470];
#ifdef NONMATCHING
    Goblin(Point3 at, short h, char **tags, char *kind);
    void setState(int newState);
#endif
    int msg_save(char *buf);    // first: the key function (goblin.cpp emits the vtable and __tf)
    void msg_draw();
    int msg_load(char *buf);
    void msg_alert(int kind, float radius, Point3 where, GameObject *who);
    int isEnemy(GameObject *other);
    void initType(bool flag);
    void setWeapons();
    void msg_collisionWorld(Point3 where);
    void initMiniboss();
    const char *getMinibossName();
    GameObject *clone();
    void msg_moveCollision(GameObject **others);
    void dropItem(int which);
};

class SnowballSpell : public Projectile {
public:
    short roll;                // 0x54: the boulder's spin
    char pad56[0x58 - 0x56];
    Point3 dir;                 // 0x58
    int expireFrame;            // 0x64
    int life;                   // 0x68
    int f6C;                    // 0x6C
    SnowballSpell(Point3 pos, Point3 dir, int life, GameObject *owner);
    void msg_draw();
#ifdef NONMATCHING
    void msg_collision(GameObject *other);
    void msg_run();
#endif
};

class Natasla : public Creature {
public:
    Natasla(Point3, short, char **);
    void msg_draw();
    void msg_run();
    void setState(int newState);
};

class Mummy : public Creature {
public:
    int type;                   // 0x3C0: 0-5, which kind of mummy
    int weapon;                 // 0x3C4: the weapon set from the type
    char fxState[0x408 - 0x3C8];    // 0x3C8: fxWeaponState of the weapon effect
    item::description attack;   // 0x408: the effects of its attacks
    Mummy(Point3, short, char **, char *);
    void setWeapon();
    void dropWeapon();
    void runSpells(Point3);
    int msg_save(char *);
    int msg_load(char *);
    void initType(bool);
    void initMiniboss();
    const char *getMinibossName();
    void msg_draw();
};

void P_DeleteParticleSystem(int id);

// Unit main/MummyKing: a whirl of sand that spawns a mummy once.
class DustDevil : public GameObject {
public:
    float f4C;                  // 0x4C
    int startFrame;             // 0x50: frameNm to wait for
    int particles;              // 0x54: particle system
    DustDevil(Point3 pos);
    ~DustDevil() { P_DeleteParticleSystem(particles); }  // inline: ~SpawnMummy folds it in
    void msg_run();
};

// A snake of the Mummy King's: it follows up to two objects until its time (6 seconds) runs out.
class MummySnake : public GameObject {
public:
    ListHead targets[2];        // 0x4C: the objects it follows (the second one when there is one)
    short f54;                  // 0x54: heading
    short pad56;
    int endFrame;               // 0x58: frameNm to end at
    short f5C;                  // 0x5C: phase of the wave of its trail
    short pad5E;
    AnimationHeader *anim;      // 0x60
    MummySnake(Point3 pos, short heading, GameObject *a, GameObject *b, AnimationHeader *anim);
    void msg_run();
};

class SpawnMummy : public DustDevil {
public:
    char *f58;                  // 0x58: tag handed to the spawned mummy
    int spawned;                // 0x5C
    ListHead children;          // 0x60: the spawned object
    ListHead owner;             // 0x64: list node of the object whose death ends the spell
    SpawnMummy(Point3 pos, char *tag, GameObject *who);
    void msg_run();
};

// Unit main/UndeadKnight: the knight's afterimage (its base class and fields are not known yet).
class UndeadKnightClone : public Creature {
public:
    UndeadKnightClone(Point3, short, char **);
    void msg_draw();
    void setState(int newState);
};

#endif
