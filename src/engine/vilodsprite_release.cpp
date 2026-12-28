// VILODSprite: Release. The classes are partial.

class VIRaster;
class VISoundDevice;
class VICollide;

class VIResource {
public:
    int users;                  // 0x00
    unsigned int id;            // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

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
    if (users) {
        if (dictionary.Remove(*this) < 0)
            return -1;
    }
    for (int i = 0; i < levelCount; i++)
        scene.ReleaseSprite(levels[i].sprite);
    return 0;
}
