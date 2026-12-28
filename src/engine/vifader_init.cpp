// VIFader: Init. The classes are partial.

class VIDictionary;
enum VIAlphaBlendMode {};

class VITimer {
public:
    static unsigned long GetTime();
};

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

class VIFader {
public:
    int Init(VIRaster *newRaster, VIDictionary *dictionary, float newTime);

    VIRaster *raster;           // 0x00
    int f04;
    float time;                 // 0x08
    int f0C;                    // 0x0C
    int f10;                    // 0x10
    int material;               // 0x14
    unsigned long start;        // 0x18
};

int VIFader::Init(VIRaster *newRaster, VIDictionary *dictionary, float newTime)
{
    raster = newRaster;
    time = newTime;
    f0C = 0;
    f10 = 0;
    material = newRaster->CreateMaterial(1);
    if (material < 0)
        return -1;
    VIMaterial *fill = raster->Material(material);
    fill->InitSolidFill();
    fill->SetLayerBlendMode(0, (VIAlphaBlendMode)3);
    start = VITimer::GetTime();
    return 0;
}
