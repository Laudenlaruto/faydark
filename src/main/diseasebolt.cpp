// DiseaseBolt (main/DiseaseBolt).
#include "gameobject.h"
#include "list.h"
#include "vec.h"
#include "attribute.h"
#include "insphere.h"

extern char D_00486170[];       // "fx.lmp"
extern char D_00477AB8[];       // "skull.vif"
extern char D_00477AC8[];       // "skull.tex"
extern char D_00477AA0[];       // the launch sound's name

void objectAddToRunList(GameObject *o);
void objectGetSortedCreatureList(Point3 at, short heading, float a, float b, ListHead *out, Creature *except);

struct BoltSkillPad { char pad[0x60]; };
struct BoltSkill : BoltSkillPad {   // the Skill, seen from here: only its vtable slot 0x70 is called
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual void s68();
    virtual short getDamage(int index, int rank, ListHead *list);
};

struct BoltTurnSkill : BoltSkillPad {   // the same slot, read as an int by msg_run
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void s48();
    virtual void s50();
    virtual void s58();
    virtual void s60();
    virtual void s68();
    virtual int getTurn(int index, int rank, ListHead *list);   // degrees a frame
};

class Skill;

class DiseaseBolt : public Projectile {
public:
    ListHead f54;               // the caster
    ListHead f58;               // the creature it homes in on
    BoltSkill *f5C;
    short f60;                  // the skill's rank
    Point3 f64;                 // its velocity
    int f70;                    // expiry frame
    int f74;
    bool f78;                   // set once it has hit something
    DiseaseBolt(short heading, int rank, Point3 at, GameObject *owner, Skill *skill);
    void msg_draw();
    void msg_collision(GameObject *other);
    void msg_run();
};

// A skull that flies at 350 along its heading for 300 frames, homing in on the first enemy of its caster within range.
DiseaseBolt::DiseaseBolt(short h, int rank, Point3 at, GameObject *owner, Skill *skill) : Projectile(at, owner, 0)
{
    heading = h;
    f64.z = 0;
    f64.x = icos(h) * 350.0f;
    f64.y = isin(heading) * 350.0f;
    f60 = rank;
    if (owner)
        listOnewayLink(&f54, &owner->list00, owner);
    f5C = (BoltSkill *)skill;
    f70 = frameNm + 300;
    f74 = frameNm + 10;
    f78 = 0;
    if (owner) {
        ListHead list;
        objectGetSortedCreatureList(pos, heading, 279.999878f, 60.0f, &list, 0);
        for (ListNode *n = list.first; n; n = n->next) {
            Creature *c = (Creature *)n->object;
            if (((Creature *)owner)->isEnemy(c)) {
                listOnewayLink(&f58, &c->list00, c);
                break;
            }
        }
    }
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486170, D_00477AA0), this, 1.0f);
}

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

// The bolt hits anything its caster is an enemy of (or anything, without a caster) once; it poisons with disease
// (status 0x26) for the skill's damage and hurts for up to 20% more.
void DiseaseBolt::msg_collision(GameObject *other)
{
    if (f78)
        return;
    if (f54.first) {
        if (!((Creature *)f54.first->object)->isEnemy(other))
            return;
    } else if (!(other->flags & 0x20)) {
        f78 = 1;
    }
    if (other->flags & 0x40) {
        if ((int)eRand() < 0)
            return;
    } else if ((other->flags & 0x20) && (((Creature *)other)->flags64 & 0x200)) {
        return;
    }
    short damage = f5C->getDamage(0, f60, &f4C);
    item::description d;
    setAttribute(&d, 0x26, damage, damage, 0);
    float least = damage;
    gameAttackResolver(other, f54.first ? (GameObject *)f54.first->object : 0, least, least + least * randf(this) * 0.2f, 100000, 0, 0, 0,
                       &d, false);
    f78 = 1;
}

extern char D_00477AD8[];       // the burst sound's name
extern ParticleDef diseaseParticle1, diseaseParticle2, diseaseParticle3;

// Leaves a trail of particles, turns to its target as fast as the skill's rank lets it, and flies on. It bursts when it hits the
// ground, has hit somebody and flies into something else, or when its time is over.
void DiseaseBolt::msg_run()
{
    Point3 v, at;
    for (int i = 0; i < 5; i++) {
        inSphere(this, &at);
        at *= 10.0f;
        at += pos;
        inSphere(this, &v);
        v *= 16.0f;
        P_AddParticle(&diseaseParticle1, &at, &v, 0.0f);
    }
    for (int i = 0; i < 5; i++) {
        inSphere(this, &at);
        at *= 15.0f;
        at += pos;
        inSphere(this, &v);
        v *= 5.0f;
        P_AddParticle(&diseaseParticle2, &at, &v, 0.0f);
    }
    for (int i = 0; i < 6; i++) {
        inSphere(this, &at);
        at *= 15.0f;
        at += pos;
        inSphere(this, &v);
        v *= 5.0f;
        P_AddParticle(&diseaseParticle3, &at, &v, 0.0f);
    }
    if (f58.first && f74 < frameNm) {
        int most = ((BoltTurnSkill *)f5C)->getTurn(1, f60, &f4C) * 0xB6;
        GameObject *target = (GameObject *)f58.first->object;
        int turn = iatan2(target->pos.y - pos.y, target->pos.x - pos.x) - heading;
        if ((turn < 0 ? -turn : turn) < most)
            heading += turn;
        else if (turn > 0)
            heading += most;
        else
            heading -= most;
        f64.x = icos(heading) * 350.0f;
        f64.y = isin(heading) * 350.0f;
        f64.z = 0.0f;
    }
    int bumped = move(f64);
    if ((bumped & 2) && f78)
        f70 = 0;
    if (bumped & 1)
        f70 = 0;
    if (frameNm < f70)
        return;

    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486170, D_00477AD8), this, 1.0f);
    addEffect(0xC, pos);
    for (int i = 0; i < 10; i++) {
        inSphere(this, &at);
        at *= 10.0f;
        at += pos;
        inSphere(this, &v);
        v *= 96.0f;
        P_AddParticle(&diseaseParticle1, &at, &v, 0.0f);
        inSphere(this, &at);
        at *= 15.0f;
        at += pos;
        inSphere(this, &v);
        v *= 30.0f;
        P_AddParticle(&diseaseParticle2, &at, &v, 0.0f);
        inSphere(this, &at);
        at *= 15.0f;
        at += pos;
        inSphere(this, &v);
        v *= 30.0f;
        P_AddParticle(&diseaseParticle3, &at, &v, 0.0f);
    }
    delete this;
}

// A green-lit skull, turned a quarter and a bit from the bolt's heading.
void DiseaseBolt::msg_draw()
{
    Matrix34 m;
    matMakeTransYawScale(&m, pos, heading + 0x40E4, 1.0f);
    short color[4];
    color[0] = 7;
    color[1] = 0x11;
    color[2] = 7;
    color[3] = 0;
    lightSetAmbientColor(color);
    _modelHeader *vif = (_modelHeader *)lumpFindResource(D_00486170, D_00477AB8);
    _texture *tex = (_texture *)lumpFindResource(D_00486170, D_00477AC8);
    modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
    lightResetOptionalParams();
}

// The particles of the unit.
#include "particle.h"
ParticleDef diseaseParticle1(110, 100, 23, 241, 8, 40, 16, 5, 35.0f, 16.0f, 0.0f, 0, 0, 6, 0);
ParticleDef diseaseParticle2(78, 80, 30, 50, 78, 66, 30, 5, 28.0f, 50.0f, -2.0f, 2, 0, 9, 0);
ParticleDef diseaseParticle3(0, 0, 0, 72, 36, 25, 20, 125, 12.0f, 1.0f, 0.0f, 2, 0, 9, 0);
