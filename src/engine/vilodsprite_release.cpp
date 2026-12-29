// VILODSprite: Release. The classes are partial.
#include "vidictionary.h"

class VIRaster;
class VISoundDevice;
class VICollide;

class VIScene {
public:
    int ReleaseSprite(int sprite);
};

class VILODSprite : public VIResource {
public:
    struct Level {
        int sprite;             // 0x00
        float distance;
    };

    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    char pad8[68 - 8];
    int levelCount;             // 0x44
    int f48;
    Level levels[4];            // 0x4C
};

int VILODSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id) {
        if (dictionary.Remove(*this) < 0)
            return -1;
    }
    for (int i = 0; i < levelCount; i++)
        scene.ReleaseSprite(levels[i].sprite);
    return 0;
}
