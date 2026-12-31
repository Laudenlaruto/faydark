// VIParticleDefinition: a kind of particles with its material in the renderer (srs/VIParticleDefinition).
#ifndef VIPARTICLEDEFINITION_H
#define VIPARTICLEDEFINITION_H

#include "viparticle.h"
#include "vidictionary.h"

class VIRaster;

class VIParticleDefinition : public VIParticleDefinitionEx, public VIResource {
public:
    VIParticleDefinition();
    ~VIParticleDefinition();
    int Create(VIRaster &newRaster);
    int Destroy(VIRaster &fromRaster, VIDictionary &dictionary);
    void SetBlendMode(BLENDMODE mode);
    void SetZWrite(bool write);
    void SetZTest(bool test);
    int Texture() const;
    void SetTexture(int newTexture, VIRaster &newRaster, VIDictionary &dictionary);
    void SetTextureConfiguration(int configuration);

    VIRaster *raster;           // 0x304
    int material;               // 0x308: -1 for none
    int texture;                // 0x30C: -1 for none
};

#endif
