// srs/VIFader.

class VIDictionary;
class VIRaster {
public:
    int ReleaseMaterial(int material, VIDictionary &dictionary);
};

class VIFader {
public:
    void Free();
    VIRaster *raster;
    VIDictionary *dictionary;
    char unknown8[0x14 - 8];
    int material;
};

void VIFader::Free()
{
    if (raster) {
        if (material >= 0)
            raster->ReleaseMaterial(material, *dictionary);
    }
    raster = 0;
    material = -1;
}
