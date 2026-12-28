// srs/VIFloraSprite: dithering of all its materials. The classes are partial.

class VIMaterial {
public:
    void SetDither(int on);
};

class VIRaster {
public:
    int GetMaterialPalSize(int palette);
    VIMaterial *GetMaterialPalEntry(int palette, int entry);
};

class VIFloraSprite {
public:
    int SetMaterialPalDither(int on, VIRaster &raster);

    char pad0[0x44];
    int palette;                // 0x44
};

int VIFloraSprite::SetMaterialPalDither(int on, VIRaster &raster)
{
    for (int i = 0; i < raster.GetMaterialPalSize(palette); i++)
        raster.GetMaterialPalEntry(palette, i)->SetDither(on);
    return 0;
}
