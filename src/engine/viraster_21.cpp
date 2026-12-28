// VIRaster: new materials and lists of materials. The classes are partial.
#include "vicontainers.h"
#include "vimath.h"

struct VIColor32 {
    unsigned char r, g, b, a;
};

class VIResource {
public:
    VIResource() { users = 0; id = 0; }

    int id;                     // 0x00
    int users;                  // 0x04
};

struct VIQWord {
    long low, high;
} __attribute__((aligned(16)));

struct VIMaterialLayer {
    int texture;                // 0x00: -1 for none
    int flags;                  // 0x04
    VIColor32 color;            // 0x08
    int blendMode;              // 0x0C
    VIMatrix33 matrix;          // 0x10
    float lodBias;              // 0x34
    VIVect2 uvRate;             // 0x38
    VIVect2 uvOffset;           // 0x40
    int f48;
    VIQWord packet[4];          // 0x50
};

class VIMaterial : public VIResource {
public:
    int layerCount;             // 0x08
    int flags;                  // 0x0C
    VIColor32 emissive;         // 0x10
    long lastTime;              // 0x18
    int dirty;                  // 0x20
    int recent;                 // 0x24
    int unknown28[2];
    VIMaterialLayer layers[3];  // 0x30
};

class VIMaterialPal : public VIResource {
public:
    VIArray<int> materials;     // 0x08
};

class VISurface : public VIResource {
};

class VIRaster {
public:
    int CreateMaterial(int hold);
    int CopyMaterial(int from, int hold);
    int CreateMaterialPal(int count, int hold);
    int CopyMaterialPal(int from, int hold);
    int GetMaterialPalSize(int palette);
    int GetMaterialPalEntry(int palette, int index) { return materialPals[palette]->materials[index]; }
    int ShareSurface(int surface)
    {
        ++surfaces[surface]->users;
        return 0;
    }

    char pad0[0x45D0];
    long time;                                  // 0x45D0
    char pad45D8[0x4BB4 - 0x45D8];
    VIPool<VISurface *> surfaces;               // 0x4BB4
    int unknown4BCC[3];
    VIList<VIMaterial> materials;               // 0x4BD8
    VIPool<VIMaterialPal *> materialPals;       // 0x4BE4
};

int VIRaster::CreateMaterial(int hold)
{
    int index = materials.Add();
    if (index < 0)
        return -1;
    VIMaterial *material = (VIMaterial *)index;
    if (hold)
        material->users++;
    material->lastTime = time;
    return index;
}

int VIRaster::CopyMaterial(int from, int hold)
{
    VIMaterial *source = (VIMaterial *)from;
    int index = materials.Add();
    if (index < 0)
        return -1;
    VIMaterial *material = (VIMaterial *)index;
    if (hold)
        material->users++;
    material->layerCount = source->layerCount;
    material->lastTime = source->lastTime;
    material->flags = source->flags;
    material->dirty = source->dirty;
    int i;
    for (i = 0; i < material->layerCount; i++)
        material->layers[i] = source->layers[i];
    for (i = 0; i < material->layerCount; i++) {
        if (material->layers[i].texture != -1)
            ShareSurface(material->layers[i].texture);
    }
    return index;
}

int VIRaster::CreateMaterialPal(int count, int hold)
{
    VIMaterialPal *palette = new (operator new(sizeof(VIMaterialPal))) VIMaterialPal;
    if (!palette)
        return -1;
    if (palette->materials.Init(count) < 0)
        return -1;
    int index = materialPals.Add(palette);
    if (index < 0)
        return -1;
    for (int i = 0; i < count; i++) {
        palette->materials[i] = CreateMaterial(0);
        if (palette->materials[i] < 0)
            return -1;
    }
    if (hold)
        palette->users++;
    return index;
}

int VIRaster::CopyMaterialPal(int from, int hold)
{
    VIMaterialPal *palette = new (operator new(sizeof(VIMaterialPal))) VIMaterialPal;
    if (!palette)
        return -1;
    if (palette->materials.Init(GetMaterialPalSize(from)) < 0)
        return -1;
    int index = materialPals.Add(palette);
    if (index < 0)
        return -1;
    VIArray<int> &source = materialPals[from]->materials;
    for (int i = 0; i < GetMaterialPalSize(from); i++) {
        int material = CopyMaterial(source[i], hold);
        palette->materials[i] = material;
        if (material < 0)
            return -1;
    }
    if (hold)
        palette->users++;
    return index;
}
