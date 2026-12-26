// VICSpriteCust armor texture table lookup.

enum VICSpriteRace { RACE_0 };
enum VICSpriteArmorSet { SET_NONE };
enum VICSpriteTextSlot { SLOT_0 };

class VICSpriteCust {
public:
    static int Armor[][5];
    static int GetArmorSetTexture(VICSpriteRace race, VICSpriteArmorSet set, VICSpriteTextSlot slot);
};

int VICSpriteCust::GetArmorSetTexture(VICSpriteRace race, VICSpriteArmorSet set, VICSpriteTextSlot slot)
{
    if (set != SET_NONE) {
        return Armor[set][slot];
    }
    return -1;
}
