// srs/VIFader.
#include "vifader.h"

class VIDictionary;
class VIRaster {
public:
    int ReleaseMaterial(int material, VIDictionary &dictionary);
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
