// srs/VIParticleDefinition: the particle texture.

class VIDictionary;
class VIRaster;

class VIMaterial {
public:
    void SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
};

class VIRaster {
public:
    VIMaterial *Material(int index);
};

class VIParticleDefinition {
public:
    void SetTexture(int newTexture, VIRaster &newRaster, VIDictionary &dictionary);

    char pad0[0x304];
    VIRaster *raster;               // 0x304
    int material;                   // 0x308
    int texture;                    // 0x30C
};

void VIParticleDefinition::SetTexture(int newTexture, VIRaster &newRaster, VIDictionary &dictionary)
{
    texture = newTexture;
    raster->Material(material)->SetLayerTexture(0, texture, newRaster, dictionary);
}
