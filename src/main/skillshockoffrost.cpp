// SkillShockOfFrost (main/SkillShockOfFrost).
#include "skill.h"
#include "vec.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

class GameObject;
class ShockOfFrost {
public:
    ShockOfFrost(Point3 at, short heading, int rank, GameObject *caster, Skill *skill);
};

// Starts a shock of frost at `at`, facing `heading`.
int SkillShockOfFrost::cast(int rank, Creature *c, Point3 at, short heading)
{
    new (blockAlloc(0xD0)) ShockOfFrost(at, heading, rank, (GameObject *)c, this);
    return 0;
}

extern const char D_004798E0[];
extern const char D_004798F8[];

void SkillShockOfFrost::getRankDescription(unsigned short *buf, int level)
{
    int x = getRankValue(0, level);
    int y = getRankValue(1, level);
    int z = getRankValue(2, level);
    float t;
    if (y != 0) {
        unsigned short *s = textGetString((char *)D_004798E0);
        float fx = (float)x;
        float r1;
        float fz;
        float fy;
        float r2;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        fz = (float)z;
        fy = (float)y;
        t = fz + fz * 0.2f;
        r2 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, fy, fz, r2, 0, 0, 0);
    } else {
        unsigned short *s = textGetString((char *)D_004798F8);
        float fx = (float)x;
        float r1;
        t = fx + fx * 0.2f;
        r1 = (float)(int)(t >= 0.0f ? t + 0.5f : t - 0.5f);
        usprintf(buf, s, fx, r1, 0, 0, 0, 0, 0, 0);
    }
}
