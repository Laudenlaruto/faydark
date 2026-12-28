// srs/VILightningFx: giving its material back.

class VIDictionary;

class VIRaster {
public:
    int ReleaseMaterial(int material, VIDictionary &dictionary);
};

extern int sMaterialHandle_0118F2B4;

int VILightningFxClear(VIRaster &raster, VIDictionary &dictionary)
{
    if (sMaterialHandle_0118F2B4 != -1) {
        raster.ReleaseMaterial(sMaterialHandle_0118F2B4, dictionary);
        sMaterialHandle_0118F2B4 = -1;
    }
    return 0;
}
