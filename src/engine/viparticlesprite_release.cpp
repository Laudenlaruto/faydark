// srs/VIParticleSprite: releasing the sprite's resources.

class VIResource {
public:
    int id;                         // 0x00
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VISoundDevice;
class VICollide;
class VIRaster;

class VIParticleSystem {
public:
    int ReleaseParticleDefinition(int definition, VIDictionary &dictionary);
};

class VIScene {
public:
    VIParticleSystem *GetParticleSystem() { return &particles; }

    char pad0[0x548];
    VIParticleSystem particles;     // 0x548
};

class VIParticleSprite : public VIResource {
public:
    int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);

    char pad4[0x40 - 4];
    int definition;                 // 0x40
};

int VIParticleSprite::Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide)
{
    if (id && dictionary.Remove(*this) < 0)
        return -1;
    VIParticleSystem *system = scene.GetParticleSystem();
    if (system && definition != -1)
        system->ReleaseParticleDefinition(definition, dictionary);
    return 0;
}
