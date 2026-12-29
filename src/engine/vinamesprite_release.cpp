// srs/VINameSprite: releasing the sprite's resources.
#include "vidictionary.h"

class VIScene;
class VISoundDevice;
class VICollide;

class VIRaster {
public:
    int ReleaseFont(int font, VIDictionary &dictionary);
};

class VINameSprite : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    int unknown8[14];
    int font;                       // 0x40
};

int VINameSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    if (raster) {
        if (raster->ReleaseFont(font, dictionary) < 0)
            return -1;
    }
    return 0;
}
