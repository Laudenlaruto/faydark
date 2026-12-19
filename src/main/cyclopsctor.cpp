// Cyclops::Cyclops (main/Cyclops), on its own with the few declarations it needs: in cyclops.cpp its code changed with new
// names in gameobject.h and creature.h, which kept members of unrelated classes out of them.

struct Point3 {
    float x, y, z;
};
struct AnimData;
struct AnimationHeader;
struct AnimationState;
struct _modelHeader;

class GameObject {
public:
    struct resourceMap {
        int id;
        AnimData *anim;
    };
    char pad00[0x1C];
    float radius;               // 0x1C
    char pad20[0x24 - 0x20];
    resourceMap *resources;     // 0x24
    char c28;                   // 0x28
    char pad29[0x48 - 0x29];
    virtual ~GameObject();      // the vtable pointer is at 0x48
    unsigned int eRand();
};

class Creature : public GameObject {
public:
    char pad04C[0xA0 - 0x4C];
    long long flags64;          // 0xA0
    float turnSpeed;            // 0xA8
    char pad0AC[0xB0 - 0xAC];
    float moveSpeed;            // 0xB0
    char pad0B4[0xEC - 0xB4];
    int active;                 // 0xEC
    char pad0F0[0xF4 - 0xF0];
    int chunkSet;               // 0xF4
    int createdFrame;           // 0xF8
    char pad0FC[0x120 - 0xFC];
    char animationData[0x228 - 0x120];  // 0x120: an AnimationState
    long long activeChunks;     // 0x228
    char pad230[0x23C - 0x230];
    short state;                // 0x23C
    char pad23E[0x3C0 - 0x23E];
    Creature(Point3 pos, short heading, resourceMap *res, float hp, char **tags);
    virtual ~Creature();
    void setParameters(float a, float b, float c, float d, float e, int f);
    void setAnimEventFlags(int anim, float t0, int f0, float t1, int f1, float t2, int f2, float t3, int f3);
    void finishConstruction();
};

class Cyclops : public Creature {
public:
    int f3C0;                   // 0x3C0
    Cyclops(Point3 pos, short h, char **tags, int kind);
    virtual ~Cyclops();
};

extern int frameNm;
extern GameObject::resourceMap cyclopsResourceMap[][27];
void objectAddToSlowRunList(GameObject *o);
long long modelGetActiveChunks(_modelHeader *m, int set);
void animInitState(AnimationState *a);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);

Cyclops::Cyclops(Point3 pos, short h, char **tags, int kind)
    : Creature(pos, h, cyclopsResourceMap[kind], (float)(int)(eRand() % 14 + 4), tags)
{
    c28 = 0x37;
    turnSpeed = 1.2f;
    radius = 35.0f;
    createdFrame = frameNm;
    flags64 |= 0x8801LL << 18;
    moveSpeed = 0;
    active = 0;
    state = 0;
    f3C0 = 0;
    setParameters(7.2f, 1.3f, 5.4f, 1.0f, 1.0f, 1);
    chunkSet = 0;
    int r = eRand();
    if (r & 1)
        chunkSet |= 1;
    if (r & 2)
        chunkSet |= 2;
    if (r & 4)
        chunkSet |= 4;
    if (r & 8)
        chunkSet |= 8;
    if (r & 0x10)
        chunkSet |= 0x10;
    else
        chunkSet |= 0x20;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState((AnimationState *)animationData);
    animAdd((AnimationState *)animationData, (AnimationHeader *)resources[13].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.5f, 1, 1.5f, 2, 2.5f, 4, 0.0f, 0);
    setAnimEventFlags(5, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, 0.6f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, 0.3f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(9, 0.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x10, 0.2f, 4, 0.8f, 8, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x12, 3.5f, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
