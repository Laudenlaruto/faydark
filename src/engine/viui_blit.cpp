// VIUI::Blit.

class VIVect2I {
public:
    VIVect2I(const VIVect2I &v) : x(v.x), y(v.y) {}

    int x;
    int y;
};

enum VIAlphaBlendMode { VIALPHABLEND_NONE };
enum VIResourceType { VIRESOURCE_NONE };

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
};

class VIRaster {
public:
    void Blit(int index, unsigned int color, const VIVect2I &pos, VIAlphaBlendMode mode, float depth);
};

class VIUI {
public:
    int Blit(int id, VIVect2I pos, VIAlphaBlendMode mode, float depth, unsigned int color);

    char pad0[0x48];
    VIRaster *mRaster;
    int f4C;
    VIDictionary *mDictionary;
};

int VIUI::Blit(int id, VIVect2I pos, VIAlphaBlendMode mode, float depth, unsigned int color)
{
    int index = -1;
    VIResourceType type;

    if (!mDictionary->Find(id, type, index)) {
        return -1;
    }
    mRaster->Blit(index, color, pos, mode, depth);
    return 0;
}
