// srs/VIParticleEmitter.

extern "C" unsigned int VIHashResourceID(const char *name);

class VIMotifBlender;

class VIParticleEmitter {
public:
    int LinkMotifBlender(const char *name, VIMotifBlender &blender);
    int LinkMotifBlender(unsigned int id, VIMotifBlender &blender);
};

int VIParticleEmitter::LinkMotifBlender(const char *name, VIMotifBlender &blender)
{
    return LinkMotifBlender(VIHashResourceID(name), blender);
}
