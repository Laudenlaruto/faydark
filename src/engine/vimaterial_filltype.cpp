// srs/VIMaterial: switches of a layer. The class is partial.

enum VIMaterialFillType { VI_FILL_0, VI_FILL_1 };

struct VIMaterialLayer {
    int texture;                // 0x00
    unsigned int flags;         // 0x04
    long f8[17];                // 0x08: 64-bit, as the addresses of a layer's fields show
};

class VIMaterial {
public:
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerMagFilter(int layer, int linear);
    int SetLayerUVSet(int layer, int set);
    int GetLayerWrapMode(int layer);

    char pad0[0x20];
    int dirty;                  // 0x20
    char pad24[0x30 - 0x24];
    VIMaterialLayer layers[3];  // 0x30
};

int VIMaterial::SetLayerFillType(int layer, VIMaterialFillType type)
{
    if (type == VI_FILL_1)
        layers[layer].flags |= 0x20;
    else
        layers[layer].flags &= ~0x20;
    dirty = 1;
    return 0;
}

int VIMaterial::SetLayerMagFilter(int layer, int linear)
{
    if (linear)
        layers[layer].flags &= ~8;
    else
        layers[layer].flags |= 8;
    dirty = 1;
    return 0;
}

int VIMaterial::SetLayerUVSet(int layer, int set)
{
    layers[layer].flags &= ~0x10;
    if (set)
        layers[layer].flags |= ~0x10;       // retail's own mistake: sets every bit but this one
    dirty = 1;
    return 0;
}

int VIMaterial::GetLayerWrapMode(int layer)
{
    switch (layers[layer].flags & 6) {
    case 0:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        return 3;
    }
    return 0;
}
