// VIParticleDefinition: its material. The classes are partial.

class VIDictionary;
class VIRaster;
class VIParticleMotif;
enum VIMaterialFillType {};
enum VIAlphaBlendMode {};

class VIMaterial {
public:
    int Init(int layers);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerModulate(int layer, int modulate);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetDither(int dither);
};

class VIRaster {
public:
    int CreateMaterial(int count);
    VIMaterial *Material(int index);
    int ReleaseMaterial(int index, VIDictionary &dictionary);
};

class VIParticleDefinitionEx {
public:
    enum BLENDMODE { BLEND_0, BLEND_1, BLEND_2, BLEND_3, BLEND_4 };

    VIParticleMotif *FirstMotif() const;
    void DestroyMotif(VIParticleMotif *motif);

    char pad0[748];
};

class VIParticleDefinition : public VIParticleDefinitionEx {
public:
    int Create(VIRaster &newRaster);
    void Destroy(VIRaster &fromRaster, VIDictionary &dictionary);
    void SetBlendMode(BLENDMODE mode);
    void SetZWrite(bool on);
    void SetZTest(bool on);

    BLENDMODE blendMode;        // 0x2EC
    bool zWrite;                // 0x2F0
    bool zTest;                 // 0x2F4
    int f2F8;
    int f2FC;
    int f300;
    VIRaster *raster;           // 0x304
    int material;               // 0x308: -1 for none
    int f30C;
};

int VIParticleDefinition::Create(VIRaster &newRaster)
{
    material = newRaster.CreateMaterial(0);
    if (material == -1)
        return -1;
    VIMaterial *m = newRaster.Material(material);
    m->Init(1);
    m->SetLayerFillType(0, (VIMaterialFillType)0);
    m->SetLayerModulate(0, 1);
    m->SetDither(0);
    raster = &newRaster;
    SetBlendMode(blendMode);
    SetZWrite(zWrite);
    SetZTest(zTest);
    return 0;
}

#ifdef NONMATCHING
// 39/40: retail copies the motif once more.
void VIParticleDefinition::Destroy(VIRaster &fromRaster, VIDictionary &dictionary)
{
    if (material != -1) {
        fromRaster.Material(material)->SetLayerTexture(0, -1, fromRaster, dictionary);
        fromRaster.ReleaseMaterial(material, dictionary);
    }
    while (VIParticleMotif *motif = FirstMotif())
        DestroyMotif(motif);
}
#endif

void VIParticleDefinition::SetBlendMode(BLENDMODE mode)
{
    blendMode = mode;
    VIMaterial *m = raster->Material(material);
    switch (blendMode) {
    case BLEND_0:
        m->SetLayerBlendMode(0, (VIAlphaBlendMode)0);
        break;
    case BLEND_1:
        m->SetLayerBlendMode(0, (VIAlphaBlendMode)1);
        break;
    case BLEND_2:
        m->SetLayerBlendMode(0, (VIAlphaBlendMode)2);
        break;
    case BLEND_3:
        m->SetLayerBlendMode(0, (VIAlphaBlendMode)3);
        break;
    case BLEND_4:
        m->SetLayerBlendMode(0, (VIAlphaBlendMode)4);
    }
}
