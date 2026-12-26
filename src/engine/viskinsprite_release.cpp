// srs/VISkinSprite: releasing the sprite's resources.

class VIResource {
public:
    int id;                         // 0x00
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VIScene;
class VISoundDevice;
class VICollide;

class VIRaster {
public:
    int ReleasePrimBuffer(int index, VIDictionary &dictionary);
    int ReleaseMaterialPal(int index, VIDictionary &dictionary);
};

class VISkinSprite : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    char pad4[0x44 - 4];
    int primBuffer;                 // 0x44
    int materialPal;                // 0x48
};

int VISkinSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    if (raster) {
        raster->ReleasePrimBuffer(primBuffer, dictionary);
        raster->ReleaseMaterialPal(materialPal, dictionary);
    }
    return 0;
}
