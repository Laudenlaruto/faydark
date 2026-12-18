// DiseaseBolt (main/DiseaseBolt).
#include "creature.h"

extern char D_00486170[];       // "fx.lmp"
extern char D_00477AB8[];       // "skull.vif"
extern char D_00477AC8[];       // "skull.tex"

struct BoltOwner {              // what f54 points at: the creature that cast the bolt sits at 0xC
    char pad[0xC];
    Creature *caster;
};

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
    virtual short getDamage(int index, int rank, Point2 *at);
};

class DiseaseBolt : public GameObject {
public:
    Point2 f4C;
    BoltOwner *f54;
    int f58;
    BoltSkill *f5C;
    short f60;
    char pad62[0x78 - 0x62];
    int f78;                    // set once it has hit something
    void msg_draw();
    void msg_collision(GameObject *other);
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

#ifdef NONMATCHING
// NONMATCHING (109/135 aligned, size 0x228 vs 0x224: retail strength-reduces the attribute loop to two pointers and
// lays the early return after the isEnemy branch).
// The bolt hits anything its caster is an enemy of (or anything, without a caster) once; it poisons with disease
// (status 0x26) for the skill's damage.
void DiseaseBolt::msg_collision(GameObject *other)
{
    if (f78 == 0) {
        int fl;
        if (f54) {
            if (f54->caster->isEnemy(other) != 0)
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
        gameAttackResolver(other, f54 ? f54->caster : 0, lo, hi, 100000, 0, 0, 0, &d, false);
        f78 = 1;
    }
}
#endif
