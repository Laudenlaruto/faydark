// SkillBlindingLight::cast (unit main/SkillBlindingLight).
#include "skill.h"
#include "vec.h"
#include "list.h"

void *blockAlloc(int size);
inline void *operator new(unsigned int size, void *place) throw() { return place; }

struct AnimationHeader;
void engineSetScreenColor(int r, int g, int b, int a);
void *lumpFindResource(char *lump, char *name);
class GameObject;
int soundPlaySequence(AnimationHeader *h, GameObject *at, float volume);

// The caster as far as the cast sees it: the glow colours and the isEnemy slot, the twentieth virtual.
class BlindingTarget {
public:
    char pad10[0x10];
    Point3 pos;                 // 0x10
};

class BlindingBase {
public:
    char pad00[0x48];
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int isEnemy(BlindingTarget *other);
};

class BlindingCaster : public BlindingBase {
public:
    char pad4C[0x8C - 0x4C];
    short glow[4];              // 0x8C
    short glow2[4];             // 0x94
};

struct BlindingNode {
    char pad00[0xC];
    BlindingTarget *object;     // 0x0C
};

struct BlindingList {
    BlindingNode *first;
    BlindingList() { first = 0; }
    ~BlindingList() { listDestroy((ListHead *)this); }
};

class GameObject;
void objectGetSortedCreatureList(Point3 pos, short heading, float radius, float arc, ListHead *out, Creature *who);

class BlindingLightEffect {
public:
    BlindingLightEffect(Point3 at, int rank, Creature *caster, Skill *skill);
};

// Flashes the screen and blinds whoever stands in front of the caster.
int SkillBlindingLight::cast(int rank, Creature *c, Point3 at, short heading)
{
    BlindingCaster *who = (BlindingCaster *)c;
    BlindingList list;
    who->glow2[0] = 0x56;
    who->glow2[1] = 0x80;
    who->glow2[2] = 0xFA;
    who->glow2[3] = 0x6E;
    who->glow[0] = 0x56;
    who->glow[1] = 0x80;
    who->glow[2] = 0xFA;
    who->glow[3] = 0x6E;
    engineSetScreenColor(0x80, 0x80, 0x80, 0);
    objectGetSortedCreatureList(at, heading, 360.0f, 90.0f, (ListHead *)&list, 0);
    soundPlaySequence((AnimationHeader *)lumpFindResource("fx.lmp", "spel_he_blindlight.anm"), (GameObject *)who, 1.0f);
    if (list.first != 0 && who != 0) {
        if (who->isEnemy(list.first->object)) {
            Point3 p = list.first->object->pos;
            void *mem = blockAlloc(0x54);
            if (mem)
                new (mem) BlindingLightEffect(p, rank, c, this);
        }
    }
    return 0;
}
