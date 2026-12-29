// VIEffectVolume: leaves, light, fog or dust in a box, and its pictures. The classes are partial.
#include "vimath.h"

class VIRaster;
class VIDictionary;

class VIMaterial {
public:
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
};

class VIRaster {
public:
    VIMaterial &Material(int index);
    int ReleaseMaterial(int index, VIDictionary &dictionary);
};

class VIScene {
public:
    VIRaster &Raster() const { return *raster; }
    VIDictionary &Dictionary() const { return *dictionary; }

    int unknown0[4838];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
};

class VITimer {
public:
    static long GetTime();
};

class VIEffectVolume {
public:
    enum Type { EFFECT_NONE, EFFECT_1, EFFECT_2, EFFECT_3, EFFECT_4 };

    VIEffectVolume();
    int DetachSurface(int layer);
    int Process(float seconds);
    int AllocParticles();
    void ProcessFallingLeaves(float seconds);
    void ProcessLightShafts(float seconds);
    void ProcessGroundFog(float seconds);
    void ProcessDustStorm(float seconds);

    static VIScene *mScene;

    long lastTime;              // 0x00
    VIVect3 min;                // 0x08
    VIVect3 max;                // 0x14
    int f20;                    // 0x20
    Type type;                  // 0x24
    float f28;                  // 0x28
    float f2C;                  // 0x2C
    float f30;                  // 0x30
    float f34;                  // 0x34
    float f38;                  // 0x38
    int f3C;                    // 0x3C
    int surfaces[2];            // 0x40
    int changed;                // 0x48
    int materials[2];           // 0x4C
    int unknown54;
    int f58;                    // 0x58
};

VIEffectVolume::VIEffectVolume()
{
    lastTime = 0;
    min.Set(0.0f, 0.0f, 0.0f);
    max.Set(0.0f, 0.0f, 0.0f);
    type = EFFECT_NONE;
    f28 = 1.0f;
    f2C = 1.0f;
    f30 = 20.0f;
    f34 = 0.0f;
    f38 = 0.0f;
    f3C = 0;
    surfaces[0] = -1;
    surfaces[1] = -1;
    materials[0] = -1;
    f58 = 0;
    f20 = 1;
    changed = 1;
    materials[1] = -1;
}

int VIEffectVolume::DetachSurface(int layer)
{
    VIRaster &raster = mScene->Raster();
    if (materials[layer] != -1) {
        raster.Material(materials[layer]).SetLayerTexture(0, -1, raster, mScene->Dictionary());
        raster.ReleaseMaterial(materials[layer], mScene->Dictionary());
        materials[layer] = -1;
    }
    surfaces[layer] = -1;
    return 0;
}

int VIEffectVolume::Process(float seconds)
{
    long now = VITimer::GetTime();
    float passed = (int)(now - lastTime) * 0.001f;
    if (changed) {
        AllocParticles();
        changed = 0;
    }
    if (passed >= 1.0f / 60.0f) {
        lastTime = now;
        if (passed > 0.1f)
            passed = 0.1f;
        switch (type) {
        case EFFECT_NONE:
            return 0;
        case EFFECT_1:
            ProcessFallingLeaves(passed);
            return 0;
        case EFFECT_2:
            ProcessLightShafts(passed);
            return 0;
        case EFFECT_3:
            ProcessGroundFog(passed);
            return 0;
        case EFFECT_4:
            ProcessDustStorm(passed);
            return 0;
        }
    }
    return 0;
}
