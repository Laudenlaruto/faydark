// The state the weapon effects (main/GutChunk: fxRunWeapon and friends) keep per weapon in a player.
#ifndef FX_H
#define FX_H

#include "item.h"

struct fxWeaponState {
    char pad00[0x24];
    Point3 prevTip;             // 0x24: where the attachment point of the weapon was the frame before
};

#endif
