// srs/VICSprite.

enum VICSpriteAttachSlot { VICSPRITE_ATTACH_SLOT_0 };

struct VICSpriteItem {
    int attackType;
    int projectile;
    int unknown8;
};

class VICSprite {
public:
    int ItemHasProjectile(VICSpriteAttachSlot slot);
    int GetItemAttackType(VICSpriteAttachSlot slot);
    int GetItemProjectile(VICSpriteAttachSlot slot);
    char unknown0[0x1110];
    VICSpriteItem items[1];
};

int VICSprite::GetItemAttackType(VICSpriteAttachSlot slot)
{
    return items[slot].attackType;
}

int VICSprite::GetItemProjectile(VICSpriteAttachSlot slot)
{
    return items[slot].projectile;
}

int VICSprite::ItemHasProjectile(VICSpriteAttachSlot slot)
{
    return items[slot].projectile != -1;
}
