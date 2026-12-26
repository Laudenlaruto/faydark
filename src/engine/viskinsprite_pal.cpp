// srs/VISkinSprite: changing the material palette.

class VIDictionary;

class VIRaster {
public:
    int ReleaseMaterialPal(int index, VIDictionary &dictionary);
    int ShareMaterialPal(int index);
};

class VISkinSprite {
public:
    int SetMaterialPal(int pal, VIRaster &raster, VIDictionary &dictionary);

    char pad0[0x48];
    int materialPal;                // 0x48
};

int VISkinSprite::SetMaterialPal(int pal, VIRaster &raster, VIDictionary &dictionary)
{
    if (raster.ReleaseMaterialPal(materialPal, dictionary) < 0)
        return -1;
    materialPal = pal;
    return raster.ShareMaterialPal(pal) < 0 ? -1 : 0;
}
