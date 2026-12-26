// VICSpriteCust: static lookup tables.
enum VICSpriteArmorSet { VICSPRITE_ARMOR_0 };

class VICSpriteCust {
public:
    static int Hair[];
    static int Helm[];
    static int GetHairTexture(int i);
    static int GetHelm(VICSpriteArmorSet set);
};

int VICSpriteCust::GetHairTexture(int i)
{
    return Hair[i];
}

int VICSpriteCust::GetHelm(VICSpriteArmorSet set)
{
    return Helm[set];
}
