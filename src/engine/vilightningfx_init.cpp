// srs/VILightning: the material of the bolts, and their shapes. The classes are partial.
#include "vimath.h"

extern "C" {
int rand(void);
unsigned int VIHashResourceID(const char *name);
}

class VIDictionary;
class VIRaster;
enum VIResourceType {};
enum VIMaterialFillType {};
enum VIAlphaBlendMode {};

class VIDictionary {
public:
    int Find(unsigned int name, VIResourceType &type, int &index);
};

class VIMaterial {
public:
    int Init(int layers);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerModulate(int layer, int modulate);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetZWrite(int on);
    int SetZTest(int on);
};

class VIRaster {
public:
    int CreateMaterial(int count);
    VIMaterial *Material(int index);
};

extern int sMaterialHandle_0118F2B4;

int VILightningFxInit(VIRaster &raster, VIDictionary &dictionary)
{
    int texture;
    VIResourceType type;
    if (!dictionary.Find(VIHashResourceID("lightning.tga"), type, texture))
        return -1;
    sMaterialHandle_0118F2B4 = raster.CreateMaterial(0);
    if (sMaterialHandle_0118F2B4 == -1)
        return -1;
    VIMaterial *material = raster.Material(sMaterialHandle_0118F2B4);
    material->Init(1);
    material->SetLayerFillType(0, (VIMaterialFillType)0);
    material->SetLayerModulate(0, 1);
    material->SetLayerBlendMode(0, (VIAlphaBlendMode)1);
    material->SetZWrite(0);
    material->SetZTest(1);
    material->SetLayerTexture(0, texture, raster, dictionary);
    return 0;
}

class VIBoltHarmonic {
public:
    void GenerateSamples(int set);
    VIVect3 Sample(int index);
    void Update(int time);

    int f0;
    VIVect3 samples[2][17];     // 0x004
    int f19C;
    float phase;                // 0x1A0: between the two sets
    float speed;                // 0x1A4
    float size;                 // 0x1A8
};

VIVect3 VIBoltHarmonic::Sample(int index)
{
    VIVect3 result;
    float weight = sinf(phase * 3.1415927f + 1.5707963f) * 0.5f + 0.5f;
    result = samples[1][index];
    result.ScaleAbout(samples[0][index], 1.0f - weight);
    return VIVect3(result.x, result.y, result.z);
}

void VIBoltHarmonic::GenerateSamples(int set)
{
    int i;
    VIVect3 *sample;
    for (i = 0, sample = samples[set]; i < 17; i++) {
        sample->x = (((rand() / 131) & 0xFF) - 127) * (1.0f / 128.0f) * size;
        sample->y = (((rand() / 131) & 0xFF) - 127) * (1.0f / 128.0f) * size;
        sample->z = 0.0f;
        sample++;
    }
}

#ifdef NONMATCHING
// 84/85: two instructions before the expanded GenerateSamples() are the other way round.
void VIBoltHarmonic::Update(int time)
{
    float seconds = time * 0.001f;
    if (phase >= 1.0f) {
        phase = 0.0f;
        for (int i = 0; i < 17; i++)
            samples[0][i] = samples[1][i];
        GenerateSamples(1);
    } else {
        phase += seconds * speed;
        phase = phase <? 1.0f;
    }
}
#endif
