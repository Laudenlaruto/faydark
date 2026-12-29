// srs/VIGroupSprite: releasing the group's sprites.
#include "vidictionary.h"

class VIScene {
public:
    int ReleaseSprite(int id);
};

class VIRaster;
class VISoundDevice;
class VICollide;

struct VIGroupSpriteEntry {
    int sprite;                     // 0x00
    char pad4[0x20 - 4];
};

class VIGroupSprite : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    int unknown8[14];
    int count;                      // 0x40
    VIGroupSpriteEntry entries[1];  // 0x44
};

int VIGroupSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    for (int i = 0; i < count; i++)
        scene.ReleaseSprite(entries[i].sprite);
    return 0;
}
