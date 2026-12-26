// srs/VIRFont: releasing a font's material and surface.

class VIDictionary;

class VIRaster {
public:
    int ReleaseMaterial(int material, VIDictionary &dictionary);
    int ReleaseSurface(int surface, VIDictionary &dictionary);
};

class VIRFont {
public:
    int ReleaseResources(VIRaster &raster, VIDictionary &dictionary);

    char pad0[0xC];
    int surface;                    // 0x0C
    int material;                   // 0x10
};

int VIRFont::ReleaseResources(VIRaster &raster, VIDictionary &dictionary)
{
    if (raster.ReleaseMaterial(material, dictionary) < 0)
        return -1;
    if (raster.ReleaseSurface(surface, dictionary) < 0)
        return -1;
    return 0;
}
