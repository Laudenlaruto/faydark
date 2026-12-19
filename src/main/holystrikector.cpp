// HolyStrike::HolyStrike (unit main/SkillHolyStrike), on its own: the HolyStrike object is declared only as far as
// its constructor and msg_draw use it (position 0x10, heading 0x38, flight direction in the xy plane at 0x6C/0x70).
#include "gameobject.h"
#include "creature.h"
#include "list.h"

float icos(int a);
float isin(int a);
short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
void P_ExtendTrail(int id, Point3 p);
void objectGetSortedCreatureList(Point3 at, short heading, float angle, float range, ListHead *out, Creature *skip);
void objectAddToRunList(GameObject *o);
extern int frameNm;
extern char D_00486460[];       // "fx.lmp"
extern char D_004790D0[];       // "spel_he_hstrike.anm"

class HolyStrike : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    ListHead f58;               // 0x58: the creatures it may hit
    short rank;                 // 0x5C
    int stop;                   // 0x60: frame it expires
    int hitFrom;                // 0x64: frame it starts to hurt
    Skill *skill;               // 0x68
    float dirX;                 // 0x6C
    float dirY;                 // 0x70
    int f74;
    int f78;
    int trail;                  // 0x7C
    HolyStrike(short heading, int rank, Point3 at, GameObject *caster, Skill *skill);
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 76/126 aligned, size 0x1E0 vs 0x1F8; retail keeps &f58 and &pos in saved registers from the start
// (frame 0xA0 vs our 0x90) and orders the early member stores differently.
// A bolt that flies along its heading at 450 units a second leaving a trail; it picks out the creatures in front of it.
HolyStrike::HolyStrike(short h, int r, Point3 at, GameObject *caster, Skill *sk) : Projectile(at, caster, 0)
{
    f54.first = 0;
    heading = h;
    f58.first = 0;
    if (caster)
        listOnewayLink(&f54, (ListHead *)caster, caster);
    hitFrom = frameNm + 0xF;
    stop = frameNm + 0xB4;
    rank = r;
    skill = sk;
    dirX = icos(heading) * 450.0f;
    dirY = isin(heading) * 450.0f;
    f74 = 0;
    f78 = 0;
    trail = P_StartTrail(1, 0xFA, 0.2f, 0, 0xFA, 0xC8, 0x64, 0x80);
    P_ExtendTrail(trail, pos);
    Creature *c = 0;
    if (caster && (caster->flags & 0x20))
        c = (Creature *)caster;
    objectGetSortedCreatureList(pos, heading, 360.0f, 75.0f, &f58, c);
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486460, D_004790D0), this, 1.0f);
}
#endif
