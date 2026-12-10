// MissileWeapon's constructor (unit main/Prop), on its own: retail has Projectile's constructor inlined in it, and an
// inline definition would drop the out-of-line copy from prop.cpp.
// NOT registered (303/330 instructions identical, same size): the order of the light's float stores (radius/intensity
// vs worldRadius/worldDirZ), of the blue light's colour stores, and the stray a2 of the P_StartTrail call still differ.
#include "gameobject.h"
#include "animationstate.h"
#include "resource.h"
#include "light.h"
#include "item.h"

extern char D_00483B70[];       // "fx.lmp"
void objectAddToRunList(GameObject *o);
int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);
short P_StartTrail(int f406, int width, float seconds, int flags, int r, int g, int b, int a);
void P_ExtendTrail(int id, Point3 at);

extern char D_00462098[];       // the launch sound of kind 2
extern char D_004620B0[];       // ... of kind 1
extern char D_004620C8[];       // ... of kind 5
extern char D_004620E0[];       // ... of kind 6
extern const float D_0047FCFC;  // the light's intensity
extern const float D_0047FD00;  // life of the trail of a plain missile

inline Projectile::Projectile(Point3 at, GameObject *owner, resourceMap *res) : GameObject(at, res, 0)
{
    ListHead *list = &f4C;
    list->first = 0;
    flags |= 0x4081;
    f50 = 0;
    radius = 12.0f;
    if (owner)
        listOnewayLink(list, &owner->list00, owner);
}

#ifdef NONMATCHING
// A thrown weapon / spell missile of `kind` (0..6): the five hit slots, a light (orange; blue for kinds 5 and 6, off for
// 0 and 3), the launch sound of the kind, and for kind 0 a particle trail unless the item (desc) has one of the effects
// 0x15/0x16/0x18; a..f are the parameters fD4..fE8, shot the voice played at the start (fF0), hit the one kept for the
// impact (f1B8).
MissileWeapon::MissileWeapon(int kind, _modelHeader *model, _texture *tex, Point3 at, Point3 dir, int h,
                             Creature *owner, _vagHeader *shot, _vagHeader *hit, int a, int b, int c, int d, int e,
                             int f, item::description *desc)
    : Projectile(at, owner, 0)
{
    Hit *hp = hitSet.hits;
    for (int i = 4; i != -1; i--) {
        hp->list.first = 0;
        hp++;
    }
    f124.first = 0;
    Light *l = &light;
    l->castsFloorLight = 0;
    Point3 here = at;
    *(Point3 *)&l->x = here;
    l->f10 = -0x20;
    l->worldCol[3] = -0x20;
    l->radius = 168.0f;
    l->intensity = D_0047FCFC;
    l->worldRadius = 168.0f;
    l->worldDirZ = D_0047FCFC;
    l->worldDirW = 0;
    l->colR = 0xFF;
    l->colG = 0x9B;
    l->colB = 0;
    l->worldCol[0] = 0xFF;
    l->worldCol[1] = 0x9B;
    l->worldCol[2] = 0;
    l->mode = 0;
    lightAdd(l);
    c28 = 0x48;
    fFE = 0;
    fFC = 0;
    fFA = 0;
    fD0 = kind;
    if (kind == 5 || kind == 6) {
        light.colR = 0;
        light.colG = 0x9B;
        light.colB = 0xFF;
        light.worldCol[0] = 0;
        light.worldCol[1] = 0x9B;
        light.worldCol[2] = 0xFF;
    }
    if (fD0 == 2)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462098), this, 1.0f);
    else if (fD0 == 1)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620B0), this, 1.0f);
    else if (fD0 == 5)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620C8), this, 1.0f);
    else if (fD0 == 6)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620E0), this, 1.0f);
    if (fD0 == 0 || fD0 == 3)
        lightDeactivate(&light);
    int hasEffect = 0;
    if (desc && desc->entry && (getAttribute(desc, 0x18) || getAttribute(desc, 0x16) || getAttribute(desc, 0x15))) {
        trail = 0;
        hasEffect = 1;
    }
    if (!hasEffect && fD0 == 0 && !(levelFlags & 0x100)) {
        trail = P_StartTrail(1, 0x7A, D_0047FD00, 0x80,0x80, 0x80, 0x80, 0x20);
        P_ExtendTrail(trail, pos);
    }
    fD4 = a;
    fD8 = b;
    fDC = c;
    fE0 = d;
    fE4 = e;
    fE8 = f;
    f1AC = dir;
    fCC = 0;
    fF8 = 1;
    heading = h;
    f1BC = (int)model;
    f1C0 = (int)tex;
    f128 = (int)desc;
    flags |= 0x4001;
    fEC = frameNm + 300;
    fF4 = 0;
    objectAddToRunList(this);
    fCD = 1;
    if (shot)
        fF0 = soundPlaySound(shot, &pos, 1.0f, 1.0f, 0.0f);
    else
        fF0 = 0;
    f1B8 = (int)hit;
}
#endif
