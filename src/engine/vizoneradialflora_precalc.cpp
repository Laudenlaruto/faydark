// VIZoneRadialFlora::Precalc: its plants are shared, and the chances of a kind of ground become ranges from 0 to 1. The classes are partial.
#include "vimath.h"

template <class T> class VIArray {
public:
    int Size() const { return size; }
    T &operator[](int i) const { return data[i]; }

    int size;                   // 0x00
    T *data;                    // 0x04
};

class VIRaster;

class VIFloraSprite {
public:
    int SetMaterialPalDither(int on, VIRaster &raster);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;

    int unknown0[8];
    VISphere sphere;            // 0x20
};

class VIScene {
public:
    int ShareSprite(int index);
    VIFloraSprite *Sprite(int index);

    int unknown0[4839];
    VIRaster *raster;           // 0x4B9C
};

struct VIFloraModel {
    int sprite;                 // 0x00
    int buffer;                 // 0x04
    int palette;                // 0x08
    VISphere sphere;            // 0x0C
};

struct VIFloraChance {
    int model;                  // 0x00
    float from;                 // 0x04
    float to;                   // 0x08
    int unknownC;
    float weight;               // 0x10
    int unknown14[2];
};

struct VIFloraGround {
    int first;                  // 0x00: of its chances
    int count;                  // 0x04
    float total;                // 0x08
};

class VIZoneRadialFlora {
public:
    int Precalc(VIScene &scene);

    VIArray<VIFloraModel> models;       // 0x00
    VIArray<VIFloraChance> chances;     // 0x08
    VIArray<VIFloraGround> grounds;     // 0x10
};

int VIZoneRadialFlora::Precalc(VIScene &scene)
{
    int i;
    int j;
    for (i = 0; i < models.Size(); i++)
        scene.ShareSprite(models[i].sprite);
    if (scene.raster) {
        for (i = 0; i < models.Size(); i++) {
            VIFloraSprite *sprite = scene.Sprite(models[i].sprite);
            sprite->SetMaterialPalDither(0, *scene.raster);
            models[i].buffer = sprite->GetPrimBuffer();
            models[i].palette = sprite->GetMaterialPal();
            models[i].sphere = sprite->sphere;
        }
    }
    for (i = 0; i < grounds.Size(); i++) {
        grounds[i].total = 0.0f;
        for (j = grounds[i].first; j < grounds[i].first + grounds[i].count; j++)
            grounds[i].total += chances[j].weight;
    }
    for (i = 0; i < grounds.Size(); i++) {
        float sum = 0.0f;
        float scale = 1.0f / grounds[i].total;
        for (j = grounds[i].first; j < grounds[i].first + grounds[i].count; j++) {
            chances[j].from = sum * scale;
            sum += chances[j].weight;
            chances[j].to = sum * scale;
        }
    }
    return 0;
}
