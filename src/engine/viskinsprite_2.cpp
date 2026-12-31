// srs/VISkinSprite.

#include "viraster_class.h"
#include "viskinsprite.h"

int VISkinSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int layers)
{
    if (!(flags & 1))
        return raster.DrawPrimBuffer(primBuffer, materialPal, layers);
    return 0;
}
