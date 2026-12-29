// VICSprite weapon trail.
#include "vicolor.h"

class VICSprite {
public:
    char pad0[0x11C0];
    int weaponTrail;        // 0x11C0
    VIColor32F trailColor;  // 0x11C4
    int SetWeaponTrail(int on, VIColor32F &color);
};

int VICSprite::SetWeaponTrail(int on, VIColor32F &color)
{
    weaponTrail = on;
    trailColor = color;
    return 0;
}
