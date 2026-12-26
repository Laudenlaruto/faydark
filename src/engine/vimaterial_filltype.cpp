// VIMaterial::SetLayerFillType.

enum VIMaterialFillType { VI_FILL_0, VI_FILL_1 };

struct VIMaterialLayer {
    int f0;
    unsigned int mFlags;
    char pad8[0x90 - 8];
};

class VIMaterial {
public:
    int SetLayerFillType(int layer, VIMaterialFillType type);

    char pad0[0x20];
    int mDirty;
    char pad24[0x30 - 0x24];
    VIMaterialLayer mLayers[1];
};

#ifdef NONMATCHING
// not yet matching: the layer address is formed differently
int VIMaterial::SetLayerFillType(int layer, VIMaterialFillType type)
{
    VIMaterialLayer &entry = mLayers[layer];
    if (type == VI_FILL_1)
        entry.mFlags |= 0x20;
    else
        entry.mFlags &= ~0x20;
    mDirty = 1;
    return 0;
}
#endif
