// The state the weapon effects (main/GutChunk: fxRunWeapon and friends) keep per weapon in a player.
#ifndef FX_H
#define FX_H

#include "item.h"

struct fxWeaponState {
    char pad00[0x24];
    Point3 prevTip;             // 0x24: where the attachment point of the weapon was the frame before
    int f30[4];
};

struct _modelHeader;
struct AnimationState;
struct Matrix34;
void fxRunWeapon(item::description *d, _modelHeader *m, fxWeaponState *st, Point3 at, short heading, _modelHeader *m2,
                 AnimationState *a, float f0, int i0, int i1, float f1, Matrix34 *mat);

#endif
