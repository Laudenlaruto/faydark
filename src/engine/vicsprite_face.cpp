// VICSpriteCust::GetFaceResourceID.

enum VICSpriteRace { VICSpriteRace0 };

class VICSpriteCust {
public:
    static int GetFaceResourceID(int face, int variant, VICSpriteRace kind);

    static int Race[][8];
};

#ifdef NONMATCHING
// table index codegen differs
int VICSpriteCust::GetFaceResourceID(int face, int variant, VICSpriteRace kind)
{
    int index = face * 2 + int(kind) * 8;
    if (variant)
        index++;
    return Race[0][index];
}
#endif
