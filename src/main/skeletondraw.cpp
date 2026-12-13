// Skeleton::msg_draw (main/Skeleton), on its own with the few declarations it needs (like goblindraw.cpp): in skeleton.cpp
// its code changed with new names in monsters.h.

struct Point3 {
    float x, y, z;
};
struct AnimData;
struct AnimationState;
struct _modelHeader;
struct _texture;
struct _drawRecord;
struct fxWeaponState;
struct Matrix34;
struct item {
    struct description {
        char raw[0x48];
    };
};

class GameObject {
public:
    struct resourceMap {
        int id;
        AnimData *anim;
    };
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x24 - 0x1C];
    resourceMap *resources;     // 0x24
    char pad28[0x38 - 0x28];
    short heading;              // 0x38
    char pad3A[0x3C - 0x3A];
};

class Creature : public GameObject {
public:
    char pad03C[0xE0 - 0x3C];
    float speedScale;           // 0xE0
    char pad0E4[0x120 - 0xE4];
    char animation[0x23C - 0x120];  // 0x120: an AnimationState
    short state;                // 0x23C
    char pad23E[0x3C0 - 0x23E];
    _drawRecord *draw(_modelHeader *model, _texture *texture, _modelHeader *extra);
};

class Skeleton : public Creature {
public:
    char pad3C0[0x3D0 - 0x3C0];
    int f3D0;                   // 0x3D0: weapon
    char fxState[0x418 - 0x3D4];    // 0x3D4: fxWeaponState of the weapon effect
    item::description attack;   // 0x418
    int f460;                   // 0x460: shield
    int f464;                   // 0x464: has a helmet
    void msg_draw();
};

extern GameObject::resourceMap skeletonResMap[];    // the weapon, shield and helmet models of the skeletons

void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *anim, float a, int b, int c, float d2, Matrix34 *mat);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3D0 is set), then its weapon (f3D0), shield (f460) and, when f464
// is set, the helmet (entry 81) on top; each model's texture is the entry after it.
void Skeleton::msg_draw()
{
    if (f3D0)
        fxRunWeapon(&attack, (_modelHeader *)skeletonResMap[f3D0].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, 1.0f, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3D0)
        modelDrawAttachment((_modelHeader *)skeletonResMap[f3D0].anim, (_texture *)skeletonResMap[f3D0 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f460)
        modelDrawAttachment((_modelHeader *)skeletonResMap[f460].anim, (_texture *)skeletonResMap[f460 + 1].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f464)
        modelDrawAttachment((_modelHeader *)skeletonResMap[81].anim, (_texture *)skeletonResMap[82].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}
