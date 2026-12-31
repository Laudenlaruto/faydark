// srs/VILightningFx: giving its material back.

#include "viraster_class.h"

class VIDictionary;

extern int sMaterialHandle_0118F2B4;

int VILightningFxClear(VIRaster &raster, VIDictionary &dictionary)
{
    if (sMaterialHandle_0118F2B4 != -1) {
        raster.ReleaseMaterial(sMaterialHandle_0118F2B4, dictionary);
        sMaterialHandle_0118F2B4 = -1;
    }
    return 0;
}
