// DiseaseBolt (main/DiseaseBolt).
#include "gameobject.h"
#include "list.h"
#include "vec.h"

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
    int f78;                    // set once it has hit something
    DiseaseBolt(short heading, int rank, Point3 at, GameObject *owner, Skill *skill);
    void msg_draw();
    void msg_collision(GameObject *other);
    void msg_run();
    void inSphere(Point3 *v)
    {
        do {
            v->x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v->y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v->z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
    }
    void burst(ParticleDef *def, float spread, float speed, Point3 *at, Point3 *v)
    {
        inSphere(at);
        at->x *= spread;
        at->y *= spread;
        at->z *= spread;
        *at += pos;
        inSphere(v);
        v->x *= speed;
        v->y *= speed;
        v->z *= speed;
        P_AddParticle(def, at, v, 0.0f);
    }
};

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

// A skull that flies at 350 along its heading for 300 frames, homing in on the first enemy of its caster within range.
DiseaseBolt::DiseaseBolt(short h, int rank, Point3 at, GameObject *owner, Skill *skill) : Projectile(at, owner, 0)
{
    ListHead *caster = &f54;
    ListHead *target = &f58;
    caster->first = 0;
    target->first = 0;
    heading = h;
    f64.z = 0;
    f64.x = icos(h) * 350.0f;
    f64.y = isin(heading) * 350.0f;
    f60 = rank;
    if (owner)
        listOnewayLink(caster, &owner->list00, owner);
    f5C = (BoltSkill *)skill;
    f70 = frameNm + 300;
    f74 = frameNm + 10;
    f78 = 0;
    if (owner) {
        ListHead list;
        ListHead *found = &list;
        found->first = 0;
        objectGetSortedCreatureList(pos, heading, 279.999878f, 60.0f, found, 0);
        for (ListNode *n = list.first; n; n = n->next) {
            Creature *c = (Creature *)n->object;
            if (((Creature *)owner)->isEnemy(c)) {
                listOnewayLink(target, &c->list00, c);
                break;
            }
        }
    }
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486170, D_00477AA0), this, 1.0f);
}

#ifdef NONMATCHING
// NONMATCHING (109/135 aligned, size 0x228 vs 0x224: retail strength-reduces the attribute loop to two pointers and
// lays the early return after the isEnemy branch).
// The bolt hits anything its caster is an enemy of (or anything, without a caster) once; it poisons with disease
// (status 0x26) for the skill's damage.
void DiseaseBolt::msg_collision(GameObject *other)
{
    if (f78 == 0) {
        int fl;
        if (f54.first) {
            if (((Creature *)f54.first->object)->isEnemy(other) != 0)
                fl = other->flags;
            else
                return;
        } else {
            fl = other->flags;
            if (!(fl & 0x20))
                f78 = 1;
        }
        if (fl & 0x40) {
            if ((int)eRand() < 0)
                return;
        } else if ((fl & 0x20) && (((Creature *)other)->flags64 & 0x200))
            return;
        short dmg = f5C->getDamage(0, f60, &f4C);
        item::description d;
        for (int n = 0; n < 4; n++) {
            if (d.attributes[n].type == -1 || d.attributes[n].type == 0x26) {
                d.attributes[n].type = 0x26;
                d.attributes[n].value = dmg;
                d.attributes[n].v1 = dmg;
                d.attributes[n].v2 = 0;
                break;
            }
        }
        float lo = dmg;
        float hi = lo + lo * ((int)eRand() * 0.0000152587890625f) * 0.2f;
        gameAttackResolver(other, f54.first ? (GameObject *)f54.first->object : 0, lo, hi, 100000, 0, 0, 0, &d, false);
        f78 = 1;
    }
}
#endif

#ifdef NONMATCHING
extern char D_00477AD8[];       // the burst sound's name
extern ParticleDef diseaseParticle1, diseaseParticle2, diseaseParticle3;

// NONMATCHING (415/869 aligned, size 0xc80 vs 0xd94: retail stores the scaled sphere point back to the stack before adding
// the position and keeps the three rand scales in memory; the frame layout already matches).
// The bolt's per-frame run: a trail of particles, a turn towards its target, the move, and the burst when it ends.
void DiseaseBolt::msg_run()
{
    Point3 v;
    Point3 at;
    for (int i = 0; i < 5; i++)
        burst(&diseaseParticle1, 10.0f, 16.0f, &at, &v);
    for (int i = 0; i < 5; i++)
        burst(&diseaseParticle2, 15.0f, 5.0f, &at, &v);
    for (int i = 0; i < 6; i++)
        burst(&diseaseParticle3, 15.0f, 5.0f, &at, &v);
    if (f58.first && f74 < frameNm) {
        int turn = f5C->getDamage(1, f60, &f4C) * 0xB6;
        GameObject *t = (GameObject *)f58.first->object;
        int diff = iatan2(t->pos.y - pos.y, t->pos.x - pos.x) - heading;
        int mag = diff < 0 ? -diff : diff;
        if (mag < turn)
            heading = heading + diff;
        else if (diff <= 0)
            heading = heading - turn;
        else
            heading = heading + turn;
        f64.x = icos(heading) * 350.0f;
        f64.y = isin(heading) * 350.0f;
        f64.z = 0;
    }
    int r = move(f64);
    if (r & 2) {
        if (f78)
            f70 = 0;
    }
    if (r & 1)
        f70 = 0;
    if (frameNm >= f70) {
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486170, D_00477AD8), this, 1.0f);
        addEffect(0xC, pos);
        for (int i = 0; i < 10; i++) {
            burst(&diseaseParticle1, 10.0f, 96.0f, &at, &v);
            burst(&diseaseParticle2, 15.0f, 30.0f, &at, &v);
            burst(&diseaseParticle3, 15.0f, 30.0f, &at, &v);
        }
        delete this;
    }
}
#endif
