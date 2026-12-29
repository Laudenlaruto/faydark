// VIRaster: its surfaces, materials, buffers and fonts, all together. The class is partial.
#include "vicontainers.h"

extern "C" int printf(const char *format, ...);

class VISurface {
public:
    ~VISurface();

    int unknown0[77];
    int size;                   // 0x134
    int unknown138;
};

class VIMaterial {
public:
    int unknown0[120];
};

class VIPrimBuffer {
public:
    ~VIPrimBuffer();

    int unknown0[25];
    int size;                   // 0x64
    int unknown68[2];
};

class VIColorBuffer {
public:
    ~VIColorBuffer();

    int unknown0[12];
    int size;                   // 0x30
    int unknown34;
};

class VIMaterialPal {
public:
    int unknown0[2];
    VIArray<int> entries;       // 0x08
};

class VIRFont {
public:
    ~VIRFont();

    int unknown0[20];
    int size;                   // 0x50
    int unknown54;
};

struct VIRasterMaterialLRU {
    int unknown0[4];
};

class VIEESurfCache {
public:
    int Clear();
};
extern VIEESurfCache SurfCache;

class VIRaster {
public:
    int Clear();
    int DebugResources();
    int ClearDMADoubleBuffer();
    int ClearMaterialLRU();

    char pad0[0x45A4];
    int defaultMaterials[6];    // 0x45A4
    int f45BC;                  // 0x45BC
    int f45C0;                  // 0x45C0
    char pad45C4[0x4B78 - 0x45C4];
    VIPool<VIPrimBuffer *> primBuffers;     // 0x4B78
    VIList<VIPrimBuffer *> releasedPrimBuffers; // 0x4B90
    VIPool<VIColorBuffer *> colorBuffers;   // 0x4B9C
    VIPool<VISurface *> surfaces;           // 0x4BB4
    VIList<VISurface *> releasedSurfaces;   // 0x4BCC
    VIList<VIMaterial> materials;           // 0x4BD8
    VIPool<VIMaterialPal *> materialPals;   // 0x4BE4
    VIPool<VIRasterMaterialLRU> usedMaterials;  // 0x4BFC
    char pad4C14[0x4C34 - 0x4C14];
    VIPool<VIRFont *> fonts;                // 0x4C34
};

int VIRaster::Clear()
{
    int i;
    defaultMaterials[0] = -1;
    defaultMaterials[1] = -1;
    defaultMaterials[2] = -1;
    defaultMaterials[3] = -1;
    defaultMaterials[4] = -1;
    defaultMaterials[5] = -1;
    f45BC = -1;
    f45C0 = 0;
    if (ClearDMADoubleBuffer() < 0)
        return -1;
    if (ClearMaterialLRU() < 0)
        return -1;
    for (i = colorBuffers.Begin(); i != colorBuffers.End(); i = colorBuffers.Next(i))
        delete colorBuffers[i];
    if (colorBuffers.Clear() < 0)
        return -1;
    for (i = primBuffers.Begin(); i != primBuffers.End(); i = primBuffers.Next(i))
        delete primBuffers[i];
    if (primBuffers.Clear() < 0)
        return -1;
    for (i = releasedPrimBuffers.Begin(); i != releasedPrimBuffers.End(); i = releasedPrimBuffers.Next(i))
        delete *(VIPrimBuffer **)i;
    if (releasedPrimBuffers.Clear() < 0)
        return -1;
    for (i = surfaces.Begin(); i != surfaces.End(); i = surfaces.Next(i))
        delete surfaces[i];
    if (surfaces.Clear() < 0)
        return -1;
    for (i = releasedSurfaces.Begin(); i != releasedSurfaces.End(); i = releasedSurfaces.Next(i))
        delete *(VISurface **)i;
    if (releasedSurfaces.Clear() < 0)
        return -1;
    if (materials.Clear() < 0)
        return -1;
    for (i = materialPals.Begin(); i != materialPals.End(); i = materialPals.Next(i))
        delete materialPals[i];
    if (materialPals.Clear() < 0)
        return -1;
    for (i = fonts.Begin(); i != fonts.End(); i = fonts.Next(i))
        delete fonts[i];
    if (fonts.Clear() < 0)
        return -1;
    return SurfCache.Clear() < 0 ? -1 : 0;
}

int VIRaster::DebugResources()
{
    int i;
    int size;
    int total;
    printf("Surfaces: %d\n", surfaces.Size());
    size = 0;
    for (i = surfaces.Begin(); i != surfaces.End(); i = surfaces.Next(i))
        size += surfaces[i]->size;
    size += surfaces.Size() * sizeof(VISurface);
    printf("Surfaces Allocations: %d\n", size);
    total = size;
    printf("Materials: %d\n", materials.Size());
    size = materials.Size() * sizeof(VIMaterial);
    printf("Material Allocations: %d\n", size);
    total += size;
    printf("Prim Buffers: %d\n", primBuffers.Size());
    size = 0;
    for (i = primBuffers.Begin(); i != primBuffers.End(); i = primBuffers.Next(i))
        size += primBuffers[i]->size;
    size += primBuffers.Size() * sizeof(VIPrimBuffer);
    printf("Prim Buffer Allocations: %d\n", size);
    total += size;
    printf("Color Buffers: %d\n", colorBuffers.Size());
    size = 0;
    for (i = colorBuffers.Begin(); i != colorBuffers.End(); i = colorBuffers.Next(i))
        size += colorBuffers[i]->size;
    size += colorBuffers.Size() * sizeof(VIColorBuffer);
    printf("Color Buffer Allocations: %d\n", size);
    total += size;
    printf("Material Palettes: %d\n", materialPals.Size());
    size = 0;
    for (i = materialPals.Begin(); i != materialPals.End(); i = materialPals.Next(i))
        size += materialPals[i]->entries.size * sizeof(int);
    size += materialPals.Size() * sizeof(VIMaterialPal);
    printf("Material Palette Allocations: %d\n", size);
    total += size;
    printf("Fonts: %d\n", fonts.Size());
    i = fonts.Begin();
    size = fonts.Size() * sizeof(VIRFont);
    for (; i != fonts.End(); i = fonts.Next(i))
        size += fonts[i]->size;
    printf("Font Allocations: %d\n", size);
    total += size;
    printf("Material LRU Entries: %d\n", usedMaterials.Size());
    size = usedMaterials.Size() * sizeof(VIPool<VIRasterMaterialLRU>::Slot);
    size += usedMaterials.Size() * 848;
    printf("Material LRU Allocations: %d\n", size);
    total += size;
    total += 0x12C000;
    printf("DMA Double Buffer Allocations: %d\n", 0x12C000);
    printf("Total Raster Allocations: %d\n", total);
    return total;
}
