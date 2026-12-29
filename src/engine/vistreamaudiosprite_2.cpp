// srs/VIStreamAudioSprite.
#include "vidictionary.h"

class VIScene;
class VIRaster;
class VISoundDevice;
class VICollide;

class VIStreamAudioSprite : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
};

int VIStreamAudioSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    return 0;
}
