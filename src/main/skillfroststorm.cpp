// SkillFrostStorm (main/SkillFrostStorm).
#include "skill.h"

extern const float D_00482D70;
extern const float D_00482D74;
extern const float D_00482D78;
extern const float D_00482D7C;
extern const float D_00482D80;
extern const float D_00482D84;
extern const float D_00482D88;

#ifdef NONMATCHING
// 18/45: store and constant-load scheduling differs from the original (permuter stuck at score 535).
void SkillFrostStorm::initRamps()
{
    f18 = 20;
    f58 = 1.0f;
    f24 = D_00482D70;
    f28 = D_00482D74;
    f2C = D_00482D78;
    f30 = D_00482D7C;
    f20 = 40;
    f34 = D_00482D80;
    f4C = 2.0f;
    f44 = 2;
    f50 = D_00482D84;
    f46 = 3;
    f54 = D_00482D88;
    f3E = 1;
    f48 = 31;
    f0E = 1;
    f10 = 1;
    f1A = 2;
    f12 = 1;
    f1C = 2;
    f14 = 1;
    f1E = 31;
    f16 = 1;
    f38 = 1;
    f42 = 2;
    f3A = 1;
    f3C = 1;
}
#endif

#ifdef NONMATCHING
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

float icos(int a);
float isin(int a);
class AnimationHeader;
class GameObject;
extern char D_00486478[];
extern char D_00479218[];
void soundPlaySequence(AnimationHeader *anim, GameObject *obj, float vol);

class FrostStormSpell {
public:
    FrostStormSpell(Point3 pos, int delay, float scale, int count, GameObject *owner, Point3 dir);
};

// 104/145 aligned, size 0x21c vs 0x244: retail keeps 12.0 and 0.0 in f22/f23 (ours loads them again) and the same call/product order.
// Calls down a frost storm a few strides ahead of the caster, drifting in the direction it faces.
int SkillFrostStorm::cast(int rank, Creature *c, Point3 at, short heading)
{
    int level = getRank(rank, 20);
    float cx = icos(heading) * 3.0f;
    float sy = isin(heading) * 3.0f * 12.0f;
    Point3 off;
    off.x = cx * 12.0f;
    off.y = sy;
    off.z = 0.0f;
    Point3 pos;
    pos.x = at.x + off.x;
    pos.y = at.y + off.y;
    pos.z = at.z;
    int count = getRankValue(0, level);
    int scale = getRankValue(1, level) * 12;
    int delay = getRankValue(2, level) * 60;
    float speed = (float)getRankValue(3, level);
    Point3 dir;
    dir.x = icos(heading) * speed;
    dir.y = isin(heading) * speed;
    dir.z = 0.0f;
    void *mem = blockAlloc(0xAC);
    if (mem)
        new (mem) FrostStormSpell(pos, delay, (float)scale, count, (GameObject *)c, dir);
    soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486478, D_00479218), (GameObject *)c, 1.0f);
    return 0;
}
#endif
