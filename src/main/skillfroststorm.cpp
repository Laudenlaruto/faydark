// SkillFrostStorm (main/SkillFrostStorm).
#include "skill.h"


// Sets the per-rank ramps: the first set ramp by ramp, then the second.
void SkillFrostStorm::initRamps()
{
    rampLevel[0] = 1;
    rampBase[0] = 20;
    rampRate[0] = 3.999983f;
    rampLevel[1] = 1;
    rampBase[1] = 2;
    rampRate[1] = 0.336983f;
    rampLevel[2] = 1;
    rampBase[2] = 2;
    rampRate[2] = 0.333001f;
    rampLevel[3] = 1;
    rampBase[3] = 31;
    rampRate[3] = 2.046986f;
    rampLevel[4] = 1;
    rampBase[4] = 40;
    rampRate[4] = 4.999758f;
    rampLevel2[0] = 1;
    rampBase2[0] = 2;
    rampRate2[0] = 2.0f;
    rampLevel2[1] = 1;
    rampBase2[1] = 2;
    rampRate2[1] = 0.1f;
    rampLevel2[2] = 1;
    rampBase2[2] = 3;
    rampRate2[2] = 0.05f;
    rampLevel2[3] = 1;
    rampBase2[3] = 31;
    rampRate2[3] = 1.0f;
}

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
