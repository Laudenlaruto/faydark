// srs/VIRaster: material creation and palette queries.
#include "viraster.h"

struct VIRasterPalList {
    int count;
    VIRasterMaterial **items;
    VIRasterMaterial *&operator[](int i) const { return items[i]; }
};

int VIRaster::MaterialPalHasDepthSort(int i)
{
    const VIRasterPalList &list = *(VIRasterPalList *)&materialPals[i]->size;
    for (int k = 0; k < list.count; k++) {
        if (!list[k]->depthSort)
            return 1;
    }
    return 0;
}
