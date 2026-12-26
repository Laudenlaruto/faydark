// VICSprite::SetArmorSet.

class VIScene;

enum VICSpriteArmorSlot { VICSpriteArmorSlot0 };
enum VICSpriteArmorSet { VICSpriteArmorSet0 };
enum VICSpriteTint { VICSpriteTint0 };

class VICSprite {
public:
    int SetArmorSet(VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene);
    int SetArmorSlot(VICSpriteArmorSlot slot, VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene);
};

int VICSprite::SetArmorSet(VICSpriteArmorSet set, VICSpriteTint tint, VIScene &scene)
{
    for (int slot = 0; slot < 6; slot++)
        SetArmorSlot((VICSpriteArmorSlot)slot, set, tint, scene);
    return 0;
}
