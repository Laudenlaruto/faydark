// Goblin::msg_draw (main/Goblin), on its own with the few declarations it needs: in goblin.cpp its code changed with
// new names in creature.h (4 bytes longer), which kept members out of that header.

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

class Goblin : public Creature {
public:
    char pad3C0[0x3CC - 0x3C0];
    int f3CC;                   // 0x3CC
    char pad3D0[0x3DC - 0x3D0];
    int f3DC;                   // 0x3DC: weapon
    int f3E0;                   // 0x3E0: shield
    int f3E4;                   // 0x3E4: helmet
    char fxState[0x428 - 0x3E8];    // 0x3E8: fxWeaponState of the weapon effect
    item::description attack;   // 0x428
    void msg_draw();
};

extern GameObject::resourceMap goblinWeaponResourceMap[];    // the weapon and shield models of the goblins

void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *anim, float a, int b, int c, float d2, Matrix34 *mat);
void modelDrawAttachment(_modelHeader *m, _texture *tex, int a, _modelHeader *parent, _drawRecord *rec, unsigned long hide, int b,
                         int lod);

// Draws it (the weapon effect of its attacks first while f3DC is set), then its weapon (f3DC), shield (f3E0) and, in mode 4
// with f3E4 set, the helmet on top; each model's texture is 7 entries after it.
void Goblin::msg_draw()
{
    if (f3DC)
        fxRunWeapon(&attack, (_modelHeader *)goblinWeaponResourceMap[f3DC].anim, (fxWeaponState *)fxState, pos, heading,
                    (_modelHeader *)resources[1].anim, (AnimationState *)&animation, 0.5f, state == 6, 0, speedScale, 0);
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3DC)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[f3DC].anim, (_texture *)goblinWeaponResourceMap[f3DC + 7].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f3E0)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[f3E0].anim, (_texture *)goblinWeaponResourceMap[f3E0 + 7].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
    if (f3CC == 4 && f3E4)
        modelDrawAttachment((_modelHeader *)goblinWeaponResourceMap[1].anim, (_texture *)goblinWeaponResourceMap[8].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
}
