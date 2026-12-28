// VICSpriteCust::GetFaceResourceID.

enum VICSpriteRace { VICSpriteRace0 };

class VICSpriteCust {
public:
    static int GetFaceResourceID(int face, int variant, VICSpriteRace kind);

    static int Race[][4][2];
};

int VICSpriteCust::GetFaceResourceID(int face, int variant, VICSpriteRace kind)
{
    return Race[kind][face][variant != 0];
}
