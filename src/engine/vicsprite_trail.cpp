// VICSprite weapon trail.
struct VIColor32F {
    float r, g, b, a;
};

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
