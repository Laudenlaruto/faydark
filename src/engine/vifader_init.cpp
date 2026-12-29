// VIFader: Init. The classes are partial.
#include "vitimer.h"
#include "vifader.h"

class VIDictionary;
enum VIAlphaBlendMode {};

class VIMaterial {
public:
    int InitSolidFill();
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
};

class VIRaster {
public:
    int CreateMaterial(int share);
    VIMaterial *Material(int index);
};

int VIFader::Init(VIRaster *newRaster, VIDictionary *dictionary, float newTime)
{
    raster = newRaster;
    value = newTime;
    target = 0;
    rate = 0;
    material = newRaster->CreateMaterial(1);
    if (material < 0)
        return -1;
    VIMaterial *fill = raster->Material(material);
    fill->InitSolidFill();
    fill->SetLayerBlendMode(0, (VIAlphaBlendMode)3);
    time = VITimer::GetTime();
    return 0;
}
