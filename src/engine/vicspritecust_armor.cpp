// VICSpriteCust armor texture table lookup.

enum VICSpriteRace { RACE_0 };
enum VICSpriteArmorSet { SET_NONE };
enum VICSpriteTextSlot { SLOT_0 };

struct VIColor32 {
    unsigned char r, g, b, a;
    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
};

class VICSpriteCust {
public:
    static VIColor32 Tints[15];
    static int Armor[][5];
    static int GetArmorSetTexture(VICSpriteRace race, VICSpriteArmorSet set, VICSpriteTextSlot slot);
};

VIColor32 VICSpriteCust::Tints[15];

int VICSpriteCust::GetArmorSetTexture(VICSpriteRace race, VICSpriteArmorSet set, VICSpriteTextSlot slot)
{
    if (set != SET_NONE) {
        return Armor[set][slot];
    }
    return -1;
}
