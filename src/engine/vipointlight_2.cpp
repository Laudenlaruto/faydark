// srs/VIPointLight.
#include "vidictionary.h"

class VIScene;
class VIRaster;
class VISoundDevice;
class VICollide;

class VIPointLight : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
};

int VIPointLight::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    return 0;
}
