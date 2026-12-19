// ShockOfFrost::ShockOfFrost (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "light.h"

float icos(int a);
float isin(int a);
void objectAddToRunList(GameObject *o);
extern int frameNm;
extern char D_00486520[];       // "fx.lmp"
extern char D_00479898[];       // the cast sound

class ShockOfFrost : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    Light light;                // 0x58
    Point3 start;               // 0x88
    int rank;                   // 0x94
    short tilt;                 // 0x98
    char pad9A[0x9C - 0x9A];
    Point3 vel;                 // 0x9C
    char padA8[0xC0 - 0xA8];
    int stop;                   // 0xC0: frame it expires
    int fC4;
    Skill *skill;               // 0xC8
    int fCC;
    ShockOfFrost(Point3 at, short heading, int rank, GameObject *caster, Skill *skill);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 59/123 aligned, size 0x1d0 vs 0x1ec: retail copies the position through an extra stack temporary and stores the light fields in a different order.
// A frost bolt with a blue light that flies along its heading at 350 a second for two seconds.
ShockOfFrost::ShockOfFrost(Point3 at, short h, int r, GameObject *caster, Skill *sk) : Projectile(at, caster, 0)
{
    ListHead *link = &f54;
    link->first = 0;
    Light *l = &light;
    l->castsFloorLight = 0;
    start = at;
    l->worldRadius = 105.0f;
    l->worldDirZ = 9.070294618e-05f;
    l->worldDirW = 0.8009989858f;
    l->worldCol[1] = 0x80;
    l->worldCol[2] = 0xFF;
    l->worldCol[3] = 0x96;
    l->radius = 105.0f;
    l->intensity = 9.070294618e-05f;
    l->colR = 0;
    l->colG = 0x80;
    l->colB = 0xFF;
    l->f10 = 0x96;
    l->worldCol[0] = 0;
    l->mode = 0;
    lightAdd(l);
    if (caster)
        listOnewayLink(link, (ListHead *)caster, caster);
    rank = r;
    heading = h;
    vel = Point3(icos(heading) * 350.0f, isin(heading) * 350.0f, 0.0f);
    skill = sk;
    fC4 = 0;
    stop = frameNm + 120;
    fCC = 0;
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486520, D_00479898), this, 1.0f);
}
#endif
