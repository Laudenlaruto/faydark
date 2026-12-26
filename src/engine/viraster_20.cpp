// srs/VIRaster: material creation and palette queries.
#include "viraster.h"

int VIRaster::MaterialPalHasDepthSort(int i)
{
    VIRasterPal *pal = materialPals[i];
    for (int k = 0; k < pal->size; k++) {
        if (((VIRasterMaterial **)pal->entries)[k]->depthSort)
            return 1;
    }
    return 0;
}
