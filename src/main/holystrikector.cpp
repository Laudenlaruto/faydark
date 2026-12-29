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

// A bolt that flies along its heading at 450 units a second leaving a trail; it picks out the creatures in front of it.
HolyStrike::HolyStrike(short h, int r, Point3 at, GameObject *caster, Skill *sk) : Projectile(at, caster, 0)
{
    heading = h;
    if (caster)
        listOnewayLink(&f54, (ListHead *)caster, caster);
    rank = r;
    stop = frameNm + 0xB4;
    hitFrom = frameNm + 0xF;
    skill = sk;
    dirX = icos(heading) * 450.0f;
    dirY = isin(heading) * 450.0f;
    f74 = 0;
    f78 = 0;
    trail = P_StartTrail(1, 0xFA, 0.2f, 0, 0xFA, 0xC8, 0x64, 0x80);
    P_ExtendTrail(trail, pos);
    objectGetSortedCreatureList(pos, heading, 360.0f, 75.0f, &f58,
                                (caster && (caster->flags & 0x20)) ? (Creature *)caster : 0);
    objectAddToRunList(this);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486460, D_004790D0), this, 1.0f);
}

// The particles of the unit.
#include "particle.h"
ParticleDef holystrikeParticle1(250, 200, 100, 255, 0, 0, 0, 0, 40.0f, 10.0f, -5.0f, 1, 1, 9, 0);
ParticleDef holystrikeParticle2(255, 200, 170, 128, 250, 225, 135, 0, 38.0f, 20.0f, 1.4f, 1, 2, 15, 0);
ParticleDef holystrikeParticle3(86, 126, 250, 134, 4, 63, 105, 0, 20.0f, 0.0f, 1.4f, 2, 2, 15, 0);
