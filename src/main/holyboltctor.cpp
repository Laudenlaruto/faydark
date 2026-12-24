// HolyBolt::HolyBolt (unit main/SkillDismissUndead), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "light.h"
#include "particle.h"
#include "vec.h"

float icos(int a);
float isin(int a);
void objectAddToRunList(GameObject *o);
extern int frameNm;
extern char D_00486500[];       // "fx.lmp"
extern char D_00479788[];       // the cast sound

class BoltSkill {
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

#ifdef NONMATCHING
// NONMATCHING: first draft, 107/335 aligned, size 0x460 vs 0x544: retail builds the light in a stack temporary and copies it in, and keeps the search state in more saved registers (frame 448).
// The bolt homes on the nearest enemy in front of or behind its caster (or flies on along the caster's heading) and leaves
// a trail.
HolyBolt::HolyBolt(Point3 at, int h, int rank, Creature *owner, Skill *sk) : Projectile(at, owner, 0)
{
    light.mode = 0;
    light.colB = 0xAC;
    light.worldCol[0] = 0xFC;
    light.worldDirW = 0.0f;
    light.worldCol[2] = -0x20;
    light.intensity = 120.0f;
    light.colR = 0xFC;
    light.colG = 0x1F4;
    light.f10 = -0x20;
    light.worldRadius = 6.944443885e-05f;
    light.worldCol[0] = 0xAC;
    light.radius = 120.0f;
    light.worldCol[1] = 0x1F4;
    lightAdd(&light);
    heading = h;
    pos.z = 18.0f;
    f58 = Point3(icos(heading) * 350.0f, isin(heading) * 350.0f, 0.0f);
    fB8 = (GameObject *)sk;
    fBC = rank;
    flags |= 0x4001;
    f54 = frameNm + ((BoltSkill *)sk)->getRankValue(2, rank) * 60;
    objectAddToRunList(this);
    GameObject *list[32];
    objectFindInBox(Point3(pos.x - 360.0f, pos.y - 360.0f, pos.z - 360.0f),
                    Point3(pos.x + 360.0f, pos.y + 360.0f, pos.z + 360.0f), list, 32);
    int front = -1;
    short back = -1;
    float fd = 10000000.0f;
    float bd = 10000000.0f;
    for (int i = 0; list[i]; i++) {
        GameObject *o = list[i];
        if (o != this && o != owner && (o->flags & 0x20) && (fd > 350.0f || bd > 350.0f) && ((Creature *)o)->fAC == 0x10 &&
            !(o->flags & 8)) {
            float c = icos(owner->heading);
            float dx = o->pos.x - owner->pos.x;
            if (c * dx + isin(owner->heading) * (o->pos.y - owner->pos.y) > 0.0f) {
                fd = 350.0f;
                front = i;
            } else {
                back = i;
                bd = 350.0f;
            }
        }
    }
    if (front != -1)
        f64 = (int)list[front];
    else if (back != front)
        f64 = 0;
    else
        f64 = (int)list[back];
    if (f64 == 0) {
        f68 = pos + Point3(icos(owner->heading) * 12.0f * 4000.0f, isin(owner->heading) * 12.0f * 4000.0f, 36.0f);
    }
    fB4 = P_StartTrail(4, 0x2EE, 0.3219999969f, 4, 0x6B, 0x64, 0xEA, 0xAB);
    P_ExtendTrail(fB4, pos + Point3(icos(heading) * 10.0f, isin(heading) * 10.0f, 0.0f));
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486500, D_00479788), this, 1.0f);
}
#endif
